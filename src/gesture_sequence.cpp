#include "hand_bridge/gesture_sequence.hpp"

#include <algorithm>

namespace hand_bridge {
namespace {

GestureFrame F(std::array<float, kFingerCount> cmd, int duration_ms, float speed = 1.0f) {
  GestureFrame frame;
  frame.finger_cmd = cmd;
  frame.duration_ms = duration_ms;
  frame.speed = speed;
  return frame;
}

}  // namespace

GestureSequenceLibrary::GestureSequenceLibrary() {
  sequences_.push_back({"open_release", {
      F({0.02f, 0.02f, 0.02f, 0.02f, 0.02f, 0.02f}, 80, 0.9f),
      F({0.00f, 0.00f, 0.00f, 0.00f, 0.00f, 0.00f}, 120, 0.9f),
  }});

  // Human-like power wrap: pre-shape, thumb opposition, finger closure, thumb wrap.
  sequences_.push_back({"power_wrap", {
      F({0.08f, 0.18f, 0.20f, 0.22f, 0.24f, 0.26f}, 100, 0.7f),
      F({0.30f, 0.56f, 0.28f, 0.32f, 0.34f, 0.36f}, 150, 0.65f),
      F({0.42f, 0.62f, 0.76f, 0.80f, 0.82f, 0.84f}, 170, 0.75f),
      F({0.82f, 0.74f, 0.88f, 0.90f, 0.92f, 0.92f}, 170, 0.75f),
  }});

  sequences_.push_back({"precision_tip_pinch", {
      F({0.06f, 0.18f, 0.08f, 0.08f, 0.10f, 0.12f}, 90, 0.65f),
      F({0.42f, 0.62f, 0.38f, 0.10f, 0.12f, 0.14f}, 120, 0.6f),
      F({0.76f, 0.72f, 0.78f, 0.12f, 0.12f, 0.12f}, 140, 0.6f),
  }});

  sequences_.push_back({"tripod_pick", {
      F({0.05f, 0.18f, 0.10f, 0.10f, 0.10f, 0.10f}, 90, 0.65f),
      F({0.45f, 0.62f, 0.48f, 0.44f, 0.12f, 0.12f}, 130, 0.6f),
      F({0.78f, 0.72f, 0.82f, 0.74f, 0.16f, 0.14f}, 150, 0.6f),
  }});

  sequences_.push_back({"key_lateral_pinch", {
      F({0.10f, 0.22f, 0.34f, 0.20f, 0.18f, 0.18f}, 90, 0.65f),
      F({0.66f, 0.72f, 0.54f, 0.22f, 0.20f, 0.20f}, 130, 0.6f),
      F({0.84f, 0.82f, 0.62f, 0.24f, 0.22f, 0.22f}, 150, 0.6f),
  }});

  sequences_.push_back({"hook_pull", {
      F({0.04f, 0.08f, 0.24f, 0.28f, 0.30f, 0.32f}, 80, 0.7f),
      F({0.08f, 0.10f, 0.82f, 0.86f, 0.88f, 0.90f}, 150, 0.75f),
  }});

  sequences_.push_back({"point_press", {
      F({0.18f, 0.34f, 0.04f, 0.30f, 0.32f, 0.34f}, 90, 0.75f),
      F({0.78f, 0.70f, 0.02f, 0.90f, 0.92f, 0.92f}, 150, 0.8f),
  }});

  sequences_.push_back({"thumbs_up", {
      F({0.04f, 0.04f, 0.38f, 0.42f, 0.44f, 0.46f}, 100, 0.7f),
      F({0.02f, 0.02f, 0.94f, 0.96f, 0.96f, 0.96f}, 150, 0.8f),
  }});

  sequences_.push_back({"peace", {
      F({0.18f, 0.34f, 0.06f, 0.06f, 0.42f, 0.46f}, 100, 0.7f),
      F({0.86f, 0.72f, 0.02f, 0.02f, 0.96f, 0.96f}, 160, 0.8f),
  }});

  sequences_.push_back({"middle_finger", {
      F({0.22f, 0.36f, 0.42f, 0.06f, 0.44f, 0.46f}, 100, 0.7f),
      F({0.86f, 0.72f, 0.96f, 0.02f, 0.96f, 0.96f}, 160, 0.8f),
  }});

  sequences_.push_back({"pinky_up", {
      F({0.22f, 0.36f, 0.44f, 0.46f, 0.48f, 0.06f}, 100, 0.7f),
      F({0.86f, 0.72f, 0.96f, 0.96f, 0.96f, 0.02f}, 160, 0.8f),
  }});

  // Hand-only heart poses. Body/arm placement is left to the operator.
  sequences_.push_back({"heart_single", {
      F({0.04f, 0.12f, 0.08f, 0.62f, 0.78f, 0.82f}, 120, 0.65f),
      F({0.58f, 0.70f, 0.38f, 0.76f, 0.88f, 0.92f}, 180, 0.6f),
  }});

  sequences_.push_back({"heart_pair", {
      F({0.04f, 0.12f, 0.08f, 0.62f, 0.78f, 0.82f}, 120, 0.65f),
      F({0.58f, 0.70f, 0.38f, 0.76f, 0.88f, 0.92f}, 180, 0.6f),
  }});
}

bool GestureSequenceLibrary::Has(const std::string& gesture_name) const {
  return std::any_of(sequences_.begin(), sequences_.end(), [&](const auto& item) {
    return item.first == gesture_name;
  });
}

std::vector<GestureFrame> GestureSequenceLibrary::Get(const std::string& gesture_name) const {
  const auto it = std::find_if(sequences_.begin(), sequences_.end(), [&](const auto& item) {
    return item.first == gesture_name;
  });
  if (it == sequences_.end()) {
    return {};
  }
  return it->second;
}

std::vector<std::string> GestureSequenceLibrary::Names() const {
  std::vector<std::string> names;
  names.reserve(sequences_.size());
  for (const auto& item : sequences_) {
    names.push_back(item.first);
  }
  std::sort(names.begin(), names.end());
  return names;
}

}  // namespace hand_bridge
