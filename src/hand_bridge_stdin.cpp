#include <getopt.h>

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <chrono>

#include "hand_bridge/brainco_bridge.hpp"
#include "hand_bridge/gesture_library.hpp"
#include "hand_bridge/gesture_sequence.hpp"
#include "hand_bridge/intent_logger.hpp"

namespace {

using hand_bridge::BraincoBridge;
using hand_bridge::GestureFrame;
using hand_bridge::GestureLibrary;
using hand_bridge::GestureSequenceLibrary;
using hand_bridge::HandIntent;
using hand_bridge::HandSide;
using hand_bridge::IntentCsvLogger;
using hand_bridge::NowNs;
using hand_bridge::ToString;

struct Options {
  std::string network_interface;
  std::string csv_path = "logs/hand_bridge_commands.csv";
  int domain_id = 0;
  int probe_timeout_ms = 5000;
  int repeat_count = 3;
  int repeat_gap_ms = 20;
  int startup_wait_ms = 1500;
  float speed = 1.0f;
  bool allow_blind_send = false;
};

void PrintHelp() {
  std::cerr
      << "\nStdin mode - reads commands from stdin\n"
      << "Command format:\n"
      << "  <side> <gesture_name>\n"
      << "  <side> custom <f0> <f1> <f2> <f3> <f4> <f5>\n"
      << "\n"
      << "Examples:\n"
      << "  left open\n"
      << "  right fist\n"
      << "  both grasp_power\n"
      << "  left custom 0.5 0.5 0.5 0.5 0.5 0.5\n"
      << "\n"
      << "Sides: left, right, both\n"
      << "Gestures include static gestures plus sequences such as open_release, power_wrap,\n"
      << "  precision_tip_pinch, tripod_pick, key_lateral_pinch, hook_pull,\n"
      << "  point_press, thumbs_up, peace, heart_single, heart_pair,\n"
      << "  middle_finger, pinky_up, hold\n"
      << std::endl;
}

Options ParseArgs(int argc, char** argv) {
  Options options;
  static option long_options[] = {
      {"network", required_argument, nullptr, 'n'},
      {"speed", required_argument, nullptr, 'v'},
      {"probe-timeout-ms", required_argument, nullptr, 'o'},
      {"repeat", required_argument, nullptr, 'r'},
      {"repeat-gap-ms", required_argument, nullptr, 'p'},
      {"startup-wait-ms", required_argument, nullptr, 'w'},
      {"allow-blind-send", no_argument, nullptr, 'a'},
      {"domain", required_argument, nullptr, 'd'},
      {"csv", required_argument, nullptr, 'c'},
      {"help", no_argument, nullptr, 'h'},
      {nullptr, 0, nullptr, 0},
  };

  while (true) {
    const int c = getopt_long(argc, argv, "n:v:o:r:p:w:ad:c:h", long_options, nullptr);
    if (c == -1) {
      break;
    }
    switch (c) {
      case 'n':
        options.network_interface = optarg;
        break;
      case 'v':
        options.speed = std::stof(optarg);
        break;
      case 'o':
        options.probe_timeout_ms = std::stoi(optarg);
        break;
      case 'r':
        options.repeat_count = std::stoi(optarg);
        break;
      case 'p':
        options.repeat_gap_ms = std::stoi(optarg);
        break;
      case 'w':
        options.startup_wait_ms = std::stoi(optarg);
        break;
      case 'a':
        options.allow_blind_send = true;
        break;
      case 'd':
        options.domain_id = std::stoi(optarg);
        break;
      case 'c':
        options.csv_path = optarg;
        break;
      case 'h':
        PrintHelp();
        std::exit(0);
      default:
        throw std::invalid_argument("invalid arguments");
    }
  }

  return options;
}

bool ParseSide(const std::string& side_str, HandSide* side) {
  if (side == nullptr) {
    return false;
  }
  if (side_str == "left") {
    *side = HandSide::kLeft;
    return true;
  }
  if (side_str == "right") {
    *side = HandSide::kRight;
    return true;
  }
  if (side_str == "both") {
    *side = HandSide::kBoth;
    return true;
  }
  return false;
}

}  // namespace

int main(int argc, char** argv) {
  try {
    Options options = ParseArgs(argc, argv);
    GestureLibrary gestures;
    GestureSequenceLibrary sequences;
    BraincoBridge bridge(options.network_interface,
                         options.domain_id,
                         options.repeat_count,
                         options.repeat_gap_ms,
                         options.speed);
    bridge.Init();

    if (options.startup_wait_ms > 0) {
      std::cerr << "waiting " << options.startup_wait_ms
                << " ms for DDS discovery..." << std::endl;
      std::this_thread::sleep_for(std::chrono::milliseconds(options.startup_wait_ms));
    }

    if (!options.allow_blind_send) {
      std::cerr << "probing remote state (timeout " << options.probe_timeout_ms
                << " ms)..." << std::endl;
      const bool ready = bridge.WaitForState(HandSide::kBoth, options.probe_timeout_ms);
      std::cerr << "left_state: "
                << (bridge.HasFreshState(HandSide::kLeft) ? "seen" : "not_seen") << std::endl;
      std::cerr << "right_state: "
                << (bridge.HasFreshState(HandSide::kRight) ? "seen" : "not_seen") << std::endl;
      if (!ready) {
        throw std::runtime_error("no remote state received; use --allow-blind-send to override");
      }
      std::cerr << "DDS link established." << std::endl;
    }

    IntentCsvLogger logger(options.csv_path);
    std::cerr << "stdin mode ready. waiting for commands..." << std::endl;

    std::string line;
    while (std::getline(std::cin, line)) {
      if (line.empty()) {
        continue;
      }

      std::istringstream iss(line);
      std::string side_str, gesture_name;
      iss >> side_str >> gesture_name;

      HandSide side;
      if (!ParseSide(side_str, &side)) {
        std::cerr << "error: invalid side '" << side_str << "'" << std::endl;
        continue;
      }

      HandIntent intent;
      intent.timestamp_ns = NowNs();
      intent.source = "pico";
      intent.side = side;
      intent.confidence = 1.0f;

      if (gesture_name == "custom") {
        float f0, f1, f2, f3, f4, f5;
        if (!(iss >> f0 >> f1 >> f2 >> f3 >> f4 >> f5)) {
          std::cerr << "error: custom requires 6 float values" << std::endl;
          continue;
        }
        intent.gesture_name = "custom";
        intent.finger_cmd = {f0, f1, f2, f3, f4, f5};
        intent.hold = false;
      } else if (gesture_name == "hold") {
        intent.gesture_name = "hold";
        intent.hold = true;
        intent.finger_cmd = bridge.LatestStateOrLastCommand(side);
      } else if (sequences.Has(gesture_name)) {
        const auto frames = sequences.Get(gesture_name);
        for (std::size_t frame_index = 0; frame_index < frames.size(); ++frame_index) {
          const GestureFrame& frame = frames[frame_index];
          bridge.SetDefaultSpeed(frame.speed);
          intent.timestamp_ns = NowNs();
          intent.gesture_name = gesture_name + "#" + std::to_string(frame_index + 1);
          intent.finger_cmd = frame.finger_cmd;
          intent.hold = false;
          bridge.PublishIntent(intent);
          logger.Log(intent);
          std::cerr << "sent: " << ToString(side) << " " << gesture_name
                    << " frame " << (frame_index + 1) << "/" << frames.size() << std::endl;
          if (frame.duration_ms > 0 && frame_index + 1 < frames.size()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(frame.duration_ms));
          }
        }
        bridge.SetDefaultSpeed(options.speed);
        continue;
      } else {
        if (!gestures.Has(gesture_name)) {
          std::cerr << "error: unknown gesture '" << gesture_name << "'" << std::endl;
          continue;
        }
        intent.gesture_name = gesture_name;
        intent.finger_cmd = gestures.Get(gesture_name);
        intent.hold = false;
      }

      bridge.PublishIntent(intent);
      logger.Log(intent);
      std::cerr << "sent: " << ToString(side) << " " << gesture_name << std::endl;
    }

    std::cerr << "stdin closed, exiting." << std::endl;
    return 0;

  } catch (const std::exception& e) {
    std::cerr << "error: " << e.what() << std::endl;
    return 1;
  }
}
