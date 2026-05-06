#include <getopt.h>

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <chrono>

#include "hand_bridge/brainco_bridge.hpp"
#include "hand_bridge/gesture_library.hpp"
#include "hand_bridge/intent_logger.hpp"
#include "hand_bridge/raw_terminal.hpp"

namespace {

using hand_bridge::BraincoBridge;
using hand_bridge::GestureLibrary;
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
  std::cout
      << "\nKeyboard mode\n"
      << "  z : select left\n"
      << "  x : select right\n"
      << "  c : select both\n"
      << "  1 : open\n"
      << "  2 : relax\n"
      << "  3 : fist\n"
      << "  4 : pinch_2\n"
      << "  5 : pinch_3\n"
      << "  6 : point\n"
      << "  7 : grasp_power\n"
      << "  8 : hold\n"
      << "  [ : speed - 0.1\n"
      << "  ] : speed + 0.1\n"
      << "  s : show latest state snapshot\n"
      << "  h : show this help again\n"
      << "  q : quit\n"
      << "\n"
      << "Notes:\n"
      << "  --network is optional on G1 same-machine runs.\n"
      << "  Keyboard mode probes remote state before it accepts keys.\n"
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

bool KeyToGesture(char key, std::string* gesture_name, bool* hold) {
  if (gesture_name == nullptr || hold == nullptr) {
    return false;
  }
  *hold = false;
  switch (key) {
    case '1':
      *gesture_name = "open";
      return true;
    case '2':
      *gesture_name = "relax";
      return true;
    case '3':
      *gesture_name = "fist";
      return true;
    case '4':
      *gesture_name = "pinch_2";
      return true;
    case '5':
      *gesture_name = "pinch_3";
      return true;
    case '6':
      *gesture_name = "point";
      return true;
    case '7':
      *gesture_name = "grasp_power";
      return true;
    case '8':
      *gesture_name = "hold";
      *hold = true;
      return true;
    default:
      return false;
  }
}

void PrintSelectedSide(HandSide side, float speed) {
  std::cout << "selected side: " << ToString(side) << " | speed=" << speed << std::endl;
}

}  // namespace

int main(int argc, char** argv) {
  try {
    Options options = ParseArgs(argc, argv);
    GestureLibrary gestures;
    BraincoBridge bridge(options.network_interface,
                         options.domain_id,
                         options.repeat_count,
                         options.repeat_gap_ms,
                         options.speed);
    bridge.Init();

    if (options.startup_wait_ms > 0) {
      std::cout << "waiting " << options.startup_wait_ms
                << " ms for DDS discovery before accepting keys..." << std::endl;
      std::this_thread::sleep_for(std::chrono::milliseconds(options.startup_wait_ms));
    }

    if (!options.allow_blind_send) {
      std::cout << "probing remote state for both hands (timeout " << options.probe_timeout_ms
                << " ms)..." << std::endl;
      const bool ready = bridge.WaitForState(HandSide::kBoth, options.probe_timeout_ms);
      std::cout << "left_state: "
                << (bridge.HasFreshState(HandSide::kLeft) ? "seen" : "not_seen") << std::endl;
      std::cout << "right_state: "
                << (bridge.HasFreshState(HandSide::kRight) ? "seen" : "not_seen") << std::endl;
      if (!ready) {
        throw std::runtime_error(
            "no remote state received from G1; keyboard mode refuses blind send. "
            "Run hand_bridge_state_probe first. Use --allow-blind-send only for special debugging.");
      }
    } else {
      std::cout << "warning: blind send enabled; keyboard mode will start without remote state."
                << std::endl;
    }

    IntentCsvLogger logger(options.csv_path);

    std::string error_message;
    hand_bridge::RawTerminal terminal;
    if (!terminal.Enable(&error_message)) {
      throw std::runtime_error("failed to enable raw terminal: " + error_message);
    }

    HandSide selected_side = HandSide::kLeft;
    PrintHelp();
    PrintSelectedSide(selected_side, options.speed);

    while (true) {
      char key = '\0';
      if (!hand_bridge::TryReadChar(&key, 100)) {
        continue;
      }

      if (key == 'q') {
        std::cout << "quit" << std::endl;
        break;
      }
      if (key == 'h') {
        PrintHelp();
        continue;
      }
      if (key == 'z') {
        selected_side = HandSide::kLeft;
        PrintSelectedSide(selected_side, options.speed);
        continue;
      }
      if (key == 'x') {
        selected_side = HandSide::kRight;
        PrintSelectedSide(selected_side, options.speed);
        continue;
      }
      if (key == 'c') {
        selected_side = HandSide::kBoth;
        PrintSelectedSide(selected_side, options.speed);
        continue;
      }
      if (key == '[') {
        options.speed = std::max(0.1f, options.speed - 0.1f);
        bridge.SetDefaultSpeed(options.speed);
        PrintSelectedSide(selected_side, options.speed);
        continue;
      }
      if (key == ']') {
        options.speed = std::min(1.0f, options.speed + 0.1f);
        bridge.SetDefaultSpeed(options.speed);
        PrintSelectedSide(selected_side, options.speed);
        continue;
      }
      if (key == 's') {
        std::cout << "left state source: " << bridge.StateSourceLabel(HandSide::kLeft)
                  << std::endl;
        std::cout << bridge.SummaryLine(HandSide::kLeft) << std::endl;
        std::cout << "right state source: " << bridge.StateSourceLabel(HandSide::kRight)
                  << std::endl;
        std::cout << bridge.SummaryLine(HandSide::kRight) << std::endl;
        continue;
      }

      std::string gesture_name;
      bool hold = false;
      if (!KeyToGesture(key, &gesture_name, &hold)) {
        continue;
      }

      HandIntent intent;
      intent.timestamp_ns = NowNs();
      intent.source = "keyboard";
      intent.side = selected_side;
      intent.gesture_name = gesture_name;
      intent.hold = hold;
      intent.confidence = 1.0f;
      if (!hold) {
        intent.finger_cmd = gestures.Get(gesture_name);
      } else if (selected_side != HandSide::kBoth) {
        intent.finger_cmd = bridge.LatestStateOrLastCommand(selected_side);
      }

      bridge.PublishIntent(intent);
      logger.Log(intent);

      std::cout << "sent " << gesture_name << " to " << ToString(selected_side);
      if (!hold) {
        std::cout << " | finger_cmd=[" << hand_bridge::FormatFingerArray(intent.finger_cmd) << "]";
      }
      if (selected_side == HandSide::kBoth) {
        std::cout << " | left_state_source=" << bridge.StateSourceLabel(HandSide::kLeft);
        std::cout << " | right_state_source=" << bridge.StateSourceLabel(HandSide::kRight);
      } else {
        std::cout << " | state_source=" << bridge.StateSourceLabel(selected_side);
      }
      std::cout << std::endl;
    }

    return 0;
  } catch (const std::exception& e) {
    std::cerr << "hand_bridge_keyboard error: " << e.what() << std::endl;
    return 1;
  }
}
