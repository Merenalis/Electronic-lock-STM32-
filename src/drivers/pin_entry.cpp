#include "pin_entry.hpp"
#include <string.h>

PinEntry::Result PinEntry::handle_key(char key) {
  if (key >= '0' && key <= '9') {
    if (length < MAX_LEN) {
      buffer[length++] = key;
      buffer[length] = '\0';
      return PinEntry::Result::Changed;
    }
    return PinEntry::Result::None;
  }

  if (key == '*') {
    clear();
    return PinEntry::Result::Cancelled;
  }
  if (key == '#') {
    if (length < MAX_LEN) {
      return PinEntry::Result::None;
    }

    return PinEntry::Result::Submitted;
  }

  return PinEntry::Result::None;
}

void PinEntry::clear() {
  length = 0;
  buffer[0] = '\0';
}

const char *PinEntry::data() const { return buffer; }
const uint8_t PinEntry::get_legnth() const { return length; }

bool PinEntry::matches(const char *code) const {
  return strncmp(buffer, code, MAX_LEN) == 0;
}