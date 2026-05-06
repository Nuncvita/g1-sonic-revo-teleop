#include "hand_bridge/brainco_bridge.hpp"

#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <utility>

namespace hand_bridge {

BraincoBridge::BraincoBridge(std::string network_interface,
                             int domain_id,
                             int repeat_count,
                             int repeat_gap_ms,
                             float default_speed)
    : network_interface_(std::move(network_interface)),
      domain_id_(domain_id),
      repeat_count_(repeat_count),
      repeat_gap_ms_(repeat_gap_ms),
      default_speed_(default_speed) {}

void BraincoBridge::Init() {
  if (initialized_) {
    return;
  }

  unitree::robot::ChannelFactory::Instance()->Init(domain_id_, network_interface_);

  left_cmd_publisher_.reset(new unitree::robot::ChannelPublisher<CmdMsg>(kTopicLeftCmd));
  right_cmd_publisher_.reset(new unitree::robot::ChannelPublisher<CmdMsg>(kTopicRightCmd));
  left_cmd_publisher_->InitChannel();
  right_cmd_publisher_->InitChannel();

  left_state_subscriber_.reset(new unitree::robot::ChannelSubscriber<StateMsg>(kTopicLeftState));
  right_state_subscriber_.reset(new unitree::robot::ChannelSubscriber<StateMsg>(kTopicRightState));
  left_state_subscriber_->InitChannel(
      std::bind(&BraincoBridge::HandleLeftState, this, std::placeholders::_1), 1);
  right_state_subscriber_->InitChannel(
      std::bind(&BraincoBridge::HandleRightState, this, std::placeholders::_1), 1);

  std::this_thread::sleep_for(std::chrono::milliseconds(300));
  initialized_ = true;
}

void BraincoBridge::PublishIntent(const HandIntent& intent) {
  if (!initialized_) {
    throw std::runtime_error("bridge not initialized");
  }

  if (intent.side == HandSide::kBoth) {
    PublishOne(HandSide::kLeft,
               intent.hold ? LatestStateOrLastCommand(HandSide::kLeft) : intent.finger_cmd);
    PublishOne(HandSide::kRight,
               intent.hold ? LatestStateOrLastCommand(HandSide::kRight) : intent.finger_cmd);
    return;
  }

  PublishOne(intent.side, intent.hold ? LatestStateOrLastCommand(intent.side) : intent.finger_cmd);
}

void BraincoBridge::PublishOne(HandSide side, const std::array<float, kFingerCount>& finger_cmd) {
  CmdMsg msg;
  FillMessage(msg, finger_cmd, default_speed_);

  for (int i = 0; i < repeat_count_; ++i) {
    if (side == HandSide::kLeft) {
      left_cmd_publisher_->Write(msg);
    } else if (side == HandSide::kRight) {
      right_cmd_publisher_->Write(msg);
    } else {
      throw std::invalid_argument("PublishOne only accepts left or right");
    }
    if (i + 1 < repeat_count_) {
      std::this_thread::sleep_for(std::chrono::milliseconds(repeat_gap_ms_));
    }
  }

  std::lock_guard<std::mutex> lock(state_mutex_);
  if (side == HandSide::kLeft) {
    last_left_command_ = finger_cmd;
  } else {
    last_right_command_ = finger_cmd;
  }
}

void BraincoBridge::FillMessage(CmdMsg& msg,
                                const std::array<float, kFingerCount>& finger_cmd,
                                float speed) {
  msg.cmds().clear();
  msg.cmds().resize(kFingerCount);
  const float clamped_speed = std::clamp(speed, 0.0f, 1.0f);
  for (std::size_t i = 0; i < kFingerCount; ++i) {
    msg.cmds()[i].mode() = 0x01;
    msg.cmds()[i].q() = std::clamp(finger_cmd[i], 0.0f, 1.0f);
    msg.cmds()[i].dq() = clamped_speed;
    msg.cmds()[i].kp() = 0.0f;
    msg.cmds()[i].kd() = 0.0f;
    msg.cmds()[i].tau() = 0.0f;
  }
}

void BraincoBridge::SetDefaultSpeed(float speed) {
  default_speed_ = std::clamp(speed, 0.0f, 1.0f);
}

void BraincoBridge::HandleLeftState(const void* message) {
  const auto& state = *static_cast<const StateMsg*>(message);
  std::lock_guard<std::mutex> lock(state_mutex_);
  for (std::size_t i = 0; i < kFingerCount && i < state.states().size(); ++i) {
    last_left_state_[i] = state.states()[i].q();
  }
  left_state_ready_ = (state.states().size() >= kFingerCount);
}

void BraincoBridge::HandleRightState(const void* message) {
  const auto& state = *static_cast<const StateMsg*>(message);
  std::lock_guard<std::mutex> lock(state_mutex_);
  for (std::size_t i = 0; i < kFingerCount && i < state.states().size(); ++i) {
    last_right_state_[i] = state.states()[i].q();
  }
  right_state_ready_ = (state.states().size() >= kFingerCount);
}

std::array<float, kFingerCount> BraincoBridge::LatestStateOrLastCommand(HandSide side) const {
  std::lock_guard<std::mutex> lock(state_mutex_);
  if (side == HandSide::kLeft) {
    return left_state_ready_ ? last_left_state_ : last_left_command_;
  }
  if (side == HandSide::kRight) {
    return right_state_ready_ ? last_right_state_ : last_right_command_;
  }
  throw std::invalid_argument("LatestStateOrLastCommand only accepts left or right");
}

bool BraincoBridge::HasFreshState(HandSide side) const {
  std::lock_guard<std::mutex> lock(state_mutex_);
  if (side == HandSide::kLeft) {
    return left_state_ready_;
  }
  if (side == HandSide::kRight) {
    return right_state_ready_;
  }
  return left_state_ready_ && right_state_ready_;
}

bool BraincoBridge::WaitForState(HandSide side, int timeout_ms) const {
  if (timeout_ms <= 0) {
    return HasFreshState(side);
  }

  const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeout_ms);
  while (std::chrono::steady_clock::now() < deadline) {
    if (HasFreshState(side)) {
      return true;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  return HasFreshState(side);
}

std::string BraincoBridge::StateSourceLabel(HandSide side) const {
  return HasFreshState(side) ? "remote_state" : "fallback_last_command";
}

std::string BraincoBridge::SummaryLine(HandSide side) const {
  const auto values = LatestStateOrLastCommand(side);
  std::ostringstream oss;
  oss << ToString(side) << " [";
  oss << std::fixed << std::setprecision(2);
  for (std::size_t i = 0; i < values.size(); ++i) {
    if (i != 0) {
      oss << ", ";
    }
    oss << values[i];
  }
  oss << "]";
  return oss.str();
}

}  // namespace hand_bridge
