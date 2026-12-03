#include "app.hpp"
#include <string.h>

void App::init() {
  state = LockState::WAITING_FOR_PIN;
  state_time = timer->get_millis();
  close_lock();
  lcd->clear();
  lcd->set_cursor(0, 0);
  lcd->lcd_print("Enter pin:");
}

void App::handle_state(LockState new_state) {
  if (state == new_state)
    return;
  state = new_state;
  state_time = timer->get_millis();

  switch (state) {
  case LockState::WAITING_FOR_PIN:
    close_lock();
    break;
  case LockState::ACCESS_GRANTED:
    open_lock();

    break;
  case LockState::ACCESS_DENIED:
    lcd->clear();
    lcd->lcd_print("Access denied");
    break;
  default:
    break;
  }
}

void App::update() {
  switch (state) {
  case LockState::WAITING_FOR_PIN:
    break;

  case LockState::ACCESS_GRANTED:
    if (timer->get_millis() - state_time >= unlock_duration) {
      handle_state(LockState::WAITING_FOR_PIN);
    }
    break;

  case LockState::ACCESS_DENIED:
    if (timer->get_millis() - state_time >= denied_duration) {
      handle_state(LockState::WAITING_FOR_PIN);
    }
    break;
  }
}

void App::open_lock() {
  servo->set_angle(180);
  lcd->clear();
  lcd->lcd_print("ACCESS GRANTED");
}

void App::close_lock() {
  servo->set_angle(0);
  lcd->clear();
  lcd->lcd_print("Enter pin:");
}

void App::handle_key(char key) {
  if (state != LockState::WAITING_FOR_PIN) {
    return;
  }
  PinEntry::Result result = pin_entry.handle_key(key);

  switch (result) {
  case PinEntry::Result::Submitted: {
    if (pin_entry.matches(password_)) {
      handle_state(LockState::ACCESS_GRANTED);
    } else {
      handle_state(LockState::ACCESS_DENIED);
    }

    pin_entry.clear();
    break;
  }
  case PinEntry::Result::Changed: {
    uint8_t length = pin_entry.get_legnth();

    lcd->set_cursor(0, 10 + length);
    lcd->lcd_print(&pin_entry.data()[length - 1]);
    break;
  }
  case PinEntry::Result::Cancelled: {
    lcd->clear();
    lcd->lcd_print("Enter pin:");
    break;
  }
  default:
    break;
  }
}
