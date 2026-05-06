#pragma once

#include <array>
#include <string>
#include <vector>

#include "hand_bridge/hand_intent.hpp"

namespace hand_bridge {

struct GestureFrame {
  std::array<float, kFingerCount> finger_cmd{};
  int duration_ms{120};
  float speed{1.0f};
};

class GestureSequenceLibrary {
 public:
  GestureSequenceLibrary();

  bool Has(const std::string& gesture_name) const;
  std::vector<GestureFrame> Get(const std::string& gesture_name) const;
  std::vector<std::string> Names() const;

 private:
  std::vector<std::pair<std::string, std::vector<GestureFrame>>> sequences_;
};

}  // namespace hand_bridge
