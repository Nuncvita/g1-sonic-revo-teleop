#include <getopt.h>

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

#include "hand_bridge/brainco_bridge.hpp"

namespace {

using hand_bridge::BraincoBridge;
using hand_bridge::HandSide;
using hand_bridge::ParseSideOrThrow;
using hand_bridge::ToString;

struct Options {
  std::string network_interface;
  std::string side = "both";
  int domain_id = 0;
  int timeout_ms = 5000;
};

void PrintUsage() {
  std::cout
      << "Usage: hand_bridge_state_probe [--network NIC] [--side left|right|both] "
         "[--timeout-ms 5000] [--domain 0]\n"
      << "\n"
      << "Examples:\n"
      << "  ./hand_bridge_state_probe --side both\n"
      << "  ./hand_bridge_state_probe --network eno1 --side both --timeout-ms 5000\n";
}

Options ParseArgs(int argc, char** argv) {
  Options options;
  static option long_options[] = {
      {"network", required_argument, nullptr, 'n'},
      {"side", required_argument, nullptr, 's'},
      {"timeout-ms", required_argument, nullptr, 't'},
      {"domain", required_argument, nullptr, 'd'},
      {"help", no_argument, nullptr, 'h'},
      {nullptr, 0, nullptr, 0},
  };

  while (true) {
    const int c = getopt_long(argc, argv, "n:s:t:d:h", long_options, nullptr);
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
      case 't':
        options.timeout_ms = std::stoi(optarg);
        break;
      case 'd':
        options.domain_id = std::stoi(optarg);
        break;
      case 'h':
        PrintUsage();
        std::exit(0);
      default:
        PrintUsage();
        throw std::invalid_argument("invalid arguments");
    }
  }

  ParseSideOrThrow(options.side);
  return options;
}

void PrintStateLines(const BraincoBridge& bridge) {
  std::cout << "left_state: " << (bridge.HasFreshState(HandSide::kLeft) ? "seen" : "not_seen")
            << "\n";
  std::cout << "right_state: " << (bridge.HasFreshState(HandSide::kRight) ? "seen" : "not_seen")
            << "\n";
}

}  // namespace

int main(int argc, char** argv) {
  try {
    const Options options = ParseArgs(argc, argv);
    const HandSide requested_side = ParseSideOrThrow(options.side);

    BraincoBridge bridge(options.network_interface, options.domain_id, 1, 20, 1.0f);
    bridge.Init();

    std::cout << "network interface: "
              << (options.network_interface.empty() ? "<default>" : options.network_interface)
              << "\n";
    std::cout << "probe side: " << ToString(requested_side) << "\n";
    std::cout << "timeout: " << options.timeout_ms << " ms" << "\n";

    const bool ready = bridge.WaitForState(requested_side, options.timeout_ms);
    PrintStateLines(bridge);

    if (!ready) {
      std::cerr << "DDS link not established: requested remote state was not seen within "
                << options.timeout_ms << " ms." << "\n";
      return 1;
    }

    std::cout << "DDS link established." << "\n";
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "hand_bridge_state_probe error: " << e.what() << "\n";
    return 1;
  }
}
