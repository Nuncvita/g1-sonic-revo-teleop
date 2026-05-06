#pragma once

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

#include "hand_bridge/hand_intent.hpp"

namespace hand_bridge {

class GestureLibrary {
 public:
  GestureLibrary();

  bool Has(const std::string& gesture_name) const;
  std::array<float, kFingerCount> Get(const std::string& gesture_name) const;
  std::vector<std::string> Names() const;

 private:
  std::unordered_map<std::string, std::array<float, kFingerCount>> gestures_;
};

}  // namespace hand_bridge
