#include "hand_bridge/raw_terminal.hpp"

#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

#include <cstring>

namespace hand_bridge {

RawTerminal::RawTerminal() = default;

RawTerminal::~RawTerminal() {
  Disable();
}

bool RawTerminal::Enable(std::string* error_message) {
  if (enabled_) {
    return true;
  }

  if (tcgetattr(STDIN_FILENO, &original_) != 0) {
    if (error_message) {
      *error_message = "tcgetattr failed";
    }
    return false;
  }

  termios raw = original_;
  raw.c_lflag &= static_cast<unsigned long>(~(ICANON | ECHO));
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;

  if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0) {
    if (error_message) {
      *error_message = "tcsetattr failed";
    }
    return false;
  }

  has_original_ = true;
  enabled_ = true;
  return true;
}

void RawTerminal::Disable() {
  if (!enabled_ || !has_original_) {
    return;
  }
  tcsetattr(STDIN_FILENO, TCSANOW, &original_);
  has_original_ = false;
  enabled_ = false;
}

bool TryReadChar(char* c, int timeout_ms) {
  if (c == nullptr) {
    return false;
  }

  fd_set set;
  FD_ZERO(&set);
  FD_SET(STDIN_FILENO, &set);

  timeval timeout{};
  timeout.tv_sec = timeout_ms / 1000;
  timeout.tv_usec = (timeout_ms % 1000) * 1000;

  const int ready = select(STDIN_FILENO + 1, &set, nullptr, nullptr, &timeout);
  if (ready <= 0) {
    return false;
  }

  const ssize_t count = read(STDIN_FILENO, c, 1);
  return count == 1;
}

}  // namespace hand_bridge
