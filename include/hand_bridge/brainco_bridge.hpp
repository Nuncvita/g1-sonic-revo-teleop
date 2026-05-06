#pragma once

#include <array>
#include <memory>
#include <mutex>
#include <string>

#include <unitree/idl/go2/MotorCmds_.hpp>
#include <unitree/idl/go2/MotorStates_.hpp>
#include <unitree/robot/channel/channel_factory.hpp>
#include <unitree/robot/channel/channel_publisher.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>

#include "hand_bridge/hand_intent.hpp"

namespace hand_bridge {

class BraincoBridge {
 public:
  BraincoBridge(std::string network_interface,
                int domain_id,
                int repeat_count,
                int repeat_gap_ms,
                float default_speed);

  void Init();
  void PublishIntent(const HandIntent& intent);
  void SetDefaultSpeed(float speed);
  float default_speed() const { return default_speed_; }
  std::array<float, kFingerCount> LatestStateOrLastCommand(HandSide side) const;
  bool HasFreshState(HandSide side) const;
  bool WaitForState(HandSide side, int timeout_ms) const;
  std::string StateSourceLabel(HandSide side) const;
  std::string SummaryLine(HandSide side) const;

 private:
  using CmdMsg = unitree_go::msg::dds_::MotorCmds_;
  using StateMsg = unitree_go::msg::dds_::MotorStates_;

  static constexpr const char* kTopicLeftCmd = "rt/brainco/left/cmd";
  static constexpr const char* kTopicRightCmd = "rt/brainco/right/cmd";
  static constexpr const char* kTopicLeftState = "rt/brainco/left/state";
  static constexpr const char* kTopicRightState = "rt/brainco/right/state";

  void PublishOne(HandSide side, const std::array<float, kFingerCount>& finger_cmd);
  static void FillMessage(CmdMsg& msg,
                          const std::array<float, kFingerCount>& finger_cmd,
                          float speed);
  void HandleLeftState(const void* message);
  void HandleRightState(const void* message);

  std::string network_interface_;
  int domain_id_{0};
  int repeat_count_{3};
  int repeat_gap_ms_{20};
  float default_speed_{1.0f};
  bool initialized_{false};

  unitree::robot::ChannelPublisherPtr<CmdMsg> left_cmd_publisher_;
  unitree::robot::ChannelPublisherPtr<CmdMsg> right_cmd_publisher_;
  unitree::robot::ChannelSubscriberPtr<StateMsg> left_state_subscriber_;
  unitree::robot::ChannelSubscriberPtr<StateMsg> right_state_subscriber_;

  mutable std::mutex state_mutex_;
  std::array<float, kFingerCount> last_left_command_{};
  std::array<float, kFingerCount> last_right_command_{};
  std::array<float, kFingerCount> last_left_state_{};
  std::array<float, kFingerCount> last_right_state_{};
  bool left_state_ready_{false};
  bool right_state_ready_{false};
};

}  // namespace hand_bridge
