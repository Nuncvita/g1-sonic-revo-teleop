#include "hand_bridge/intent_logger.hpp"

#include <filesystem>
#include <stdexcept>

namespace hand_bridge {

IntentCsvLogger::IntentCsvLogger(const std::string& csv_path) : csv_path_(csv_path) {
  const std::filesystem::path path(csv_path_);
  if (!path.parent_path().empty()) {
    std::filesystem::create_directories(path.parent_path());
  }

  const bool exists = std::filesystem::exists(path);
  out_.open(csv_path_, std::ios::app);
  if (!out_.is_open()) {
    throw std::runtime_error("failed to open log file: " + csv_path_);
  }

  if (!exists) {
    out_ << "timestamp_ns,source,side,gesture_name,hold,confidence,"
            "finger_0,finger_1,finger_2,finger_3,finger_4,finger_5\n";
    out_.flush();
  }
}

void IntentCsvLogger::Log(const HandIntent& intent) {
  std::lock_guard<std::mutex> lock(mutex_);
  out_ << intent.timestamp_ns << ','
       << intent.source << ','
       << ToString(intent.side) << ','
       << intent.gesture_name << ','
       << (intent.hold ? 1 : 0) << ','
       << intent.confidence;

  for (float value : intent.finger_cmd) {
    out_ << ',' << value;
  }
  out_ << '\n';
  out_.flush();
}

}  // namespace hand_bridge
