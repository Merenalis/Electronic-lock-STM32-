#include "app/app.hpp"
#include "drivers/door_sensor.hpp"
#include "drivers/gpio.hpp"
#include "drivers/i2c.hpp"
#include "drivers/keypad.hpp"
#include "drivers/lcd.hpp"
#include "drivers/pin_entry.hpp"
#include "drivers/servo.hpp"
#include "drivers/timer.hpp"
#include "stm32f1xx.h"
#include "system/system.hpp"

void delay(volatile uint32_t count) {
  while (count--) {
    __asm volatile("nop");
  }
}
Timer timer;

int main() {
  System system;
  system.system_init();

  timer.init(7199, 9);
  timer.enable_interrupt();
  timer.start();

  GPIO gpio;
  I2C i2c;
  i2c.init();

  LCD lcd(i2c, timer);
  lcd.init();
  Servo servo;
  servo.init();

  Keypad keypad(timer, gpio);
  keypad.init();

  App app(timer, servo, lcd);
  app.init();

  while (true) {
    keypad.update();

    char key = keypad.get_key();

    if (key != '\0') {
      app.handle_key(key);
    }
    app.update();
  }
}
