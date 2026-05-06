#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

namespace hand_bridge {

constexpr std::size_t kFingerCount = 6;

enum class HandSide {
  kLeft,
  kRight,
  kBoth,
};

struct HandIntent {
  int64_t timestamp_ns{0};
  std::string source;
  HandSide side{HandSide::kLeft};
  std::string gesture_name;
  std::array<float, kFingerCount> finger_cmd{};
  bool hold{false};
  float confidence{1.0f};
};

inline int64_t NowNs() {
  using namespace std::chrono;
  return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
}

inline std::string ToString(HandSide side) {
  switch (side) {
    case HandSide::kLeft:
      return "left";
    case HandSide::kRight:
      return "right";
    case HandSide::kBoth:
      return "both";
  }
  return "unknown";
}

inline HandSide ParseSideOrThrow(const std::string& side) {
  if (side == "left") {
    return HandSide::kLeft;
  }
  if (side == "right") {
    return HandSide::kRight;
  }
  if (side == "both") {
    return HandSide::kBoth;
  }
  throw std::invalid_argument("invalid side: " + side);
}

inline std::string FormatFingerArray(const std::array<float, kFingerCount>& finger_cmd) {
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(2);
  for (std::size_t i = 0; i < finger_cmd.size(); ++i) {
    if (i != 0) {
      oss << ",";
    }
    oss << finger_cmd[i];
  }
  return oss.str();
}

}  // namespace hand_bridge
