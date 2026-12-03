#include "../drivers/lcd.hpp"
#include "../drivers/pin_entry.hpp"
#include "../drivers/servo.hpp"
#include "../drivers/timer.hpp"

enum class LockState { WAITING_FOR_PIN, ACCESS_GRANTED, ACCESS_DENIED };

class App {
public:
  App(Timer &timer, Servo &servo, LCD &lcd)
      : timer(&timer), servo(&servo), lcd(&lcd) {}

  void init();
  void handle_state(LockState new_state);
  void update();
  void open_lock();
  void close_lock();
  bool checkPassword();
  void handle_key(char key);

private:
  Timer *timer;
  Servo *servo;
  LCD *lcd;
  LockState state;
  PinEntry pin_entry;
  const char *password_ = "1234";
  uint32_t unlock_time = 0;
  uint32_t state_time = 0;
  uint32_t unlock_duration = 5000;
  uint32_t denied_duration = 5000;
};