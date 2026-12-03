#pragma once
#include "gpio.hpp"
#include "stm32f1xx.h"
#include "timer.hpp"

class Keypad {
public:
  static constexpr uint8_t ROWS = 4, COLS = 4;

  Keypad(Timer &timer, GPIO &gpio) : timer_(&timer), gpio_(&gpio) {}
  void init();
  void update();
  char get_key();

private:
  static constexpr GPIO::GPIO_Port PORT = GPIO::GPIO_Port::GPIO_B;
  static constexpr uint8_t ROW_PINS[ROWS] = {8, 9, 10, 11};
  static constexpr uint8_t COL_PINS[COLS] = {12, 13, 14, 15};
  static constexpr char KEYS[4][4] = {{'1', '2', '3', 'A'},
                                      {'4', '5', '6', 'B'},
                                      {'7', '8', '9', 'C'},
                                      {'*', '0', '#', 'D'}};

  Timer *timer_;
  GPIO *gpio_;
  char scan();

  char key;
  char last_raw_key;
  char confirmed_key = '\0';
  uint32_t state_time;
  uint32_t last_change_time;
  static constexpr uint32_t DEBOUNCE_TIME_MS = 30;
  static constexpr uint32_t SCAN_INTERVAL = 100;
  bool changed = false;

  uint32_t last_scan_time;
};