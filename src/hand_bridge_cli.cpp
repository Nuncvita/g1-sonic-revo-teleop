#include <getopt.h>

#include <array>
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
#include "hand_bridge/intent_logger.hpp"

namespace {

using hand_bridge::BraincoBridge;
using hand_bridge::GestureLibrary;
using hand_bridge::HandIntent;
using hand_bridge::HandSide;
using hand_bridge::IntentCsvLogger;
using hand_bridge::NowNs;
using hand_bridge::ParseSideOrThrow;
using hand_bridge::ToString;
using hand_bridge::kFingerCount;

struct Options {
  std::string network_interface;
  std::string side = "left";
  std::string gesture_name;
  std::string csv_path = "logs/hand_bridge_commands.csv";
  std::string finger_cmd_csv;
  int domain_id = 0;
  int probe_timeout_ms = 5000;
  int repeat_count = 3;
  int repeat_gap_ms = 20;
  int startup_wait_ms = 1500;
  int post_send_wait_ms = 200;
  float speed = 1.0f;
  bool allow_blind_send = false;
};

std::array<float, kFingerCount> ParseFingerCmdOrThrow(const std::string& csv) {
  std::array<float, kFingerCount> result{};
  std::stringstream ss(csv);
  std::string item;
  for (std::size_t i = 0; i < kFingerCount; ++i) {
    if (!std::getline(ss, item, ',')) {
      throw std::invalid_argument("finger-cmd must contain 6 comma-separated values");
    }
    result[i] = std::stof(item);
  }
  if (std::getline(ss, item, ',')) {
    throw std::invalid_argument("finger-cmd must contain exactly 6 values");
  }
  return result;
}

void PrintUsage(const GestureLibrary& gestures) {
  std::cout
      << "Usage: hand_bridge_cli [--network NIC] --side left|right|both "
         "(--gesture NAME | --finger-cmd v0,v1,v2,v3,v4,v5)\n"
      << "\n"
      << "Notes:\n"
      << "  --network is optional on G1 same-machine runs.\n"
      << "  By default the program requires remote state before it will send a command.\n"
      << "\n"
      << "Examples:\n"
      << "  ./hand_bridge_cli --side left --gesture open\n"
      << "  ./hand_bridge_cli --network eno1 --side left --gesture open\n"
      << "  ./hand_bridge_cli --network eno1 --side right --gesture fist\n"
      << "  ./hand_bridge_cli --network eno1 --side both --gesture hold\n"
      << "  ./hand_bridge_cli --network eno1 --side left "
         "--finger-cmd 0.0,0.0,1.0,1.0,1.0,1.0\n"
      << "  ./hand_bridge_cli --network eno1 --side left --gesture open "
         "--startup-wait-ms 1500 --repeat 20 --repeat-gap-ms 50\n"
      << "\n"
      << "Built-in gestures: ";

  const auto names = gestures.Names();
  for (std::size_t i = 0; i < names.size(); ++i) {
    if (i != 0) {
      std::cout << ", ";
    }
    std::cout << names[i];
  }
  std::cout << "\n";
}

Options ParseArgs(int argc, char** argv, const GestureLibrary& gestures) {
  Options options;

  static option long_options[] = {
      {"network", required_argument, nullptr, 'n'},
      {"side", required_argument, nullptr, 's'},
      {"gesture", required_argument, nullptr, 'g'},
      {"finger-cmd", required_argument, nullptr, 'f'},
      {"speed", required_argument, nullptr, 'v'},
      {"probe-timeout-ms", required_argument, nullptr, 'o'},
      {"repeat", required_argument, nullptr, 'r'},
      {"repeat-gap-ms", required_argument, nullptr, 'p'},
      {"startup-wait-ms", required_argument, nullptr, 'w'},
      {"post-send-wait-ms", required_argument, nullptr, 't'},
      {"allow-blind-send", no_argument, nullptr, 'a'},
      {"domain", required_argument, nullptr, 'd'},
      {"csv", required_argument, nullptr, 'c'},
      {"help", no_argument, nullptr, 'h'},
      {nullptr, 0, nullptr, 0},
  };

  while (true) {
    const int c = getopt_long(argc, argv, "n:s:g:f:v:o:r:p:w:t:ad:c:h", long_options, nullptr);
    if (c == -1) {
      break;
    }
    switch (c) {
      case 'n':
        options.network_interface = optarg;
        break;
      case 's':
        options.side = optarg;
        break;
      case 'g':
        options.gesture_name = optarg;
        break;
      case 'f':
        options.finger_cmd_csv = optarg;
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
      case 't':
        options.post_send_wait_ms = std::stoi(optarg);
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
        PrintUsage(gestures);
        std::exit(0);
      default:
        PrintUsage(gestures);
        throw std::invalid_argument("invalid arguments");
    }
  }

  if (options.gesture_name.empty() && options.finger_cmd_csv.empty()) {
    throw std::invalid_argument("either --gesture or --finger-cmd is required");
  }
  if (!options.gesture_name.empty() && !options.finger_cmd_csv.empty()) {
    throw std::invalid_argument("--gesture and --finger-cmd cannot be used together");
  }
  ParseSideOrThrow(options.side);
  if (!options.gesture_name.empty() && options.gesture_name != "hold" &&
      !gestures.Has(options.gesture_name)) {
    throw std::invalid_argument("unknown gesture: " + options.gesture_name);
  }

  return options;
}

}  // namespace

int main(int argc, char** argv) {
  try {
    const GestureLibrary gestures;
    const Options options = ParseArgs(argc, argv, gestures);

    BraincoBridge bridge(options.network_interface,
                         options.domain_id,
                         options.repeat_count,
                         options.repeat_gap_ms,
                         options.speed);
    bridge.Init();

    if (options.startup_wait_ms > 0) {
      std::cout << "waiting " << options.startup_wait_ms
                << " ms for DDS discovery before first send..." << std::endl;
      std::this_thread::sleep_for(std::chrono::milliseconds(options.startup_wait_ms));
    }

    HandIntent intent;
    intent.timestamp_ns = NowNs();
    intent.source = "cli";
    intent.side = ParseSideOrThrow(options.side);
    intent.confidence = 1.0f;

    if (!options.gesture_name.empty()) {
      intent.gesture_name = options.gesture_name;
      intent.hold = (options.gesture_name == "hold");
      if (!intent.hold) {
        intent.finger_cmd = gestures.Get(options.gesture_name);
      } else if (intent.side != HandSide::kBoth) {
        intent.finger_cmd = bridge.LatestStateOrLastCommand(intent.side);
      }
    } else {
      intent.gesture_name = "custom";
      intent.finger_cmd = ParseFingerCmdOrThrow(options.finger_cmd_csv);
    }

    if (!options.allow_blind_send) {
      std::cout << "probing remote state for " << ToString(intent.side) << " (timeout "
                << options.probe_timeout_ms << " ms)..." << std::endl;
      const bool ready = bridge.WaitForState(intent.side, options.probe_timeout_ms);
      std::cout << "left_state: "
                << (bridge.HasFreshState(HandSide::kLeft) ? "seen" : "not_seen") << "\n";
      std::cout << "right_state: "
                << (bridge.HasFreshState(HandSide::kRight) ? "seen" : "not_seen") << "\n";
      if (!ready) {
        throw std::runtime_error(
            "no remote state received from G1; DDS link not established. "
            "Run hand_bridge_state_probe first. Use --allow-blind-send only for special debugging.");
      }
    } else {
      std::cout << "warning: blind send enabled; remote state is not required before publish."
                << std::endl;
    }

    IntentCsvLogger logger(options.csv_path);
    bridge.PublishIntent(intent);
    if (options.post_send_wait_ms > 0) {
      std::this_thread::sleep_for(std::chrono::milliseconds(options.post_send_wait_ms));
    }
    logger.Log(intent);

    std::cout << "sent intent: side=" << ToString(intent.side)
              << " gesture=" << intent.gesture_name;
    if (!intent.hold) {
      std::cout << " finger_cmd=[" << hand_bridge::FormatFingerArray(intent.finger_cmd) << "]";
    }
    std::cout << "\n";

    if (intent.side == HandSide::kBoth) {
      std::cout << "left state source: " << bridge.StateSourceLabel(HandSide::kLeft) << "\n";
      std::cout << "right state source: " << bridge.StateSourceLabel(HandSide::kRight) << "\n";
      std::cout << bridge.SummaryLine(HandSide::kLeft) << "\n";
      std::cout << bridge.SummaryLine(HandSide::kRight) << "\n";
    } else {
      std::cout << "state source: " << bridge.StateSourceLabel(intent.side) << "\n";
      std::cout << bridge.SummaryLine(intent.side) << "\n";
    }

    if (options.allow_blind_send && intent.side != HandSide::kBoth && !bridge.HasFreshState(intent.side)) {
      std::cout << "warning: no remote state received yet; this output only proves local publish, "
                   "not G1 receipt."
                << "\n";
    }

    return 0;
  } catch (const std::exception& e) {
    std::cerr << "hand_bridge_cli error: " << e.what() << "\n";
    return 1;
  }
}
