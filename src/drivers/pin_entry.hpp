#pragma once
#include "stm32f1xx.h"

class PinEntry {
public:
  enum class Result { None, Changed, Submitted, Cancelled };

private:
  static constexpr uint8_t MAX_LEN = 4;
  uint8_t length = 0;
  char buffer[MAX_LEN + 1] = {};

public:
  Result handle_key(char key);
  void clear();
  const char *data() const;
  bool matches(const char *code) const;
  const uint8_t get_legnth() const;
};