#pragma once

#include <termios.h>

#include <string>

namespace hand_bridge {

class RawTerminal {
 public:
  RawTerminal();
  ~RawTerminal();

  bool Enable(std::string* error_message);
  void Disable();
  bool enabled() const { return enabled_; }

 private:
  bool enabled_{false};
  bool has_original_{false};
  termios original_{};
};

bool TryReadChar(char* c, int timeout_ms);

}  // namespace hand_bridge
