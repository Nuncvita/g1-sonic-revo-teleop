#include "hand_bridge/gesture_library.hpp"

#include <algorithm>
#include <stdexcept>

namespace hand_bridge {

GestureLibrary::GestureLibrary() {
  gestures_["open"] = {0.00f, 0.00f, 0.00f, 0.00f, 0.00f, 0.00f};
  gestures_["open_release"] = {0.00f, 0.00f, 0.00f, 0.00f, 0.00f, 0.00f};
  gestures_["relax"] = {0.15f, 0.10f, 0.18f, 0.18f, 0.18f, 0.18f};
  gestures_["fist"] = {1.00f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f};
  gestures_["pinch_2"] = {0.85f, 0.70f, 0.88f, 0.15f, 0.15f, 0.15f};
  gestures_["pinch_3"] = {0.88f, 0.72f, 0.88f, 0.78f, 0.15f, 0.15f};
  gestures_["precision_tip_pinch"] = {0.76f, 0.72f, 0.78f, 0.12f, 0.12f, 0.12f};
  gestures_["tripod_pick"] = {0.78f, 0.72f, 0.82f, 0.74f, 0.16f, 0.14f};
  gestures_["key_lateral_pinch"] = {0.84f, 0.82f, 0.62f, 0.24f, 0.22f, 0.22f};
  gestures_["point"] = {0.92f, 0.76f, 0.05f, 0.95f, 0.95f, 0.95f};
  gestures_["point_press"] = {0.78f, 0.70f, 0.02f, 0.90f, 0.92f, 0.92f};
  gestures_["grasp_power"] = {0.78f, 0.70f, 0.82f, 0.82f, 0.82f, 0.82f};
  gestures_["power_wrap"] = {0.82f, 0.74f, 0.88f, 0.90f, 0.92f, 0.92f};
  gestures_["hook_pull"] = {0.08f, 0.10f, 0.82f, 0.86f, 0.88f, 0.90f};
  gestures_["middle_finger"] = {0.92f, 0.76f, 0.95f, 0.05f, 0.95f, 0.95f};
  gestures_["thumbs_up"] = {0.05f, 0.05f, 0.95f, 0.95f, 0.95f, 0.95f};
  gestures_["ok_sign"] = {0.85f, 0.70f, 0.88f, 0.15f, 0.15f, 0.15f};
  gestures_["peace"] = {0.92f, 0.76f, 0.05f, 0.05f, 0.95f, 0.95f};
  gestures_["heart_single"] = {0.58f, 0.70f, 0.38f, 0.76f, 0.88f, 0.92f};
  gestures_["heart_pair"] = {0.58f, 0.70f, 0.38f, 0.76f, 0.88f, 0.92f};
  gestures_["pinky_up"] = {0.86f, 0.72f, 0.96f, 0.96f, 0.96f, 0.02f};
}

bool GestureLibrary::Has(const std::string& gesture_name) const {
  return gestures_.find(gesture_name) != gestures_.end();
}

std::array<float, kFingerCount> GestureLibrary::Get(const std::string& gesture_name) const {
  const auto it = gestures_.find(gesture_name);
  if (it == gestures_.end()) {
    throw std::out_of_range("unknown gesture: " + gesture_name);
  }
  return it->second;
}

std::vector<std::string> GestureLibrary::Names() const {
  std::vector<std::string> names;
  names.reserve(gestures_.size());
  for (const auto& item : gestures_) {
    names.push_back(item.first);
  }
  std::sort(names.begin(), names.end());
  names.push_back("hold");
  return names;
}

}  // namespace hand_bridge
