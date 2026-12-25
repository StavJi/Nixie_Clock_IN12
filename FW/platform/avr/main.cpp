#include <avr/interrupt.h>

#include "app/clock_app.hpp"
#include "drivers/ds3231.hpp"
#include "gpio_buttons.hpp"
#include "nixie_display.hpp"
#include "system_timer.hpp"
#include "twi_bus.hpp"

// The only place where the application meets the real hardware.
namespace {

avr::NixieDisplay display;
avr::GpioButtons buttons;
avr::SystemTimer timer;
avr::TwiBus i2c;
drivers::Ds3231 rtc(i2c);
app::ClockApp clockApp(display, rtc, buttons, timer);

}  // namespace

int main() {
    display.init();
    buttons.init();
    timer.init();
    i2c.init();
    sei();

    for (;;) clockApp.update();
}
