#pragma once

#include <fstream>
#include <mutex>
#include <string>

#include "hand_bridge/hand_intent.hpp"

namespace hand_bridge {

class IntentCsvLogger {
 public:
  explicit IntentCsvLogger(const std::string& csv_path);

  void Log(const HandIntent& intent);
  const std::string& path() const { return csv_path_; }

 private:
  std::string csv_path_;
  std::ofstream out_;
  std::mutex mutex_;
};

}  // namespace hand_bridge
