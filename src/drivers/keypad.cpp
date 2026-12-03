#include "keypad.hpp"
#include "gpio.hpp"

constexpr uint8_t Keypad::ROW_PINS[Keypad::ROWS];
constexpr uint8_t Keypad::COL_PINS[Keypad::COLS];
constexpr char Keypad::KEYS[Keypad::ROWS][Keypad::COLS];

void Keypad::init() {
  if (gpio_ == nullptr || timer_ == nullptr) {
    return;
  }

  for (uint8_t pin : ROW_PINS) {
    gpio_->init(PORT, pin, GPIO::GPIO_Mode::Output,
                GPIO::GPIO_Config::OpenDrain, GPIO::GPIO_Speed::MHz_2);
    gpio_->set(PORT, pin);
  }

  for (uint8_t pin : COL_PINS) {
    gpio_->init(PORT, pin, GPIO::GPIO_Mode::Input, GPIO::GPIO_Config::Pull_Up,
                GPIO::GPIO_Speed::MHz_2);
  }
}

char Keypad::scan() {
  char key = '\0';

  for (uint8_t i = 0; i < ROWS; i++) {
    gpio_->reset(PORT, ROW_PINS[i]);
    uint8_t count = 20;

    while (count--) {
      __asm volatile("nop");
    }

    for (uint8_t j = 0; j < COLS; j++) {
      GPIO::GPIO_State state = gpio_->read(PORT, COL_PINS[j]);

      if (state == GPIO::GPIO_State::Low) {
        key = KEYS[i][j];
      }
    }
    gpio_->set(PORT, ROW_PINS[i]);
  }

  return key;
}

void Keypad::update() {
  uint32_t now = timer_->get_millis();

  if (now - last_scan_time < SCAN_INTERVAL) {
    return;
  }
  last_scan_time = now;

  char raw_key = scan();

  if (raw_key != last_raw_key) {
    last_raw_key = raw_key;
    last_change_time = now;
    return;
  }

  if (now - last_change_time < DEBOUNCE_TIME_MS) {
    return;
  }

  if (raw_key == confirmed_key) {
    return;
  }

  confirmed_key = raw_key;

  if (confirmed_key != '\0') {
    changed = true;
  }
}

char Keypad::get_key() {
  if (!changed) {
    return '\0';
  }

  char current = confirmed_key;
  changed = false;
  return current;
}
