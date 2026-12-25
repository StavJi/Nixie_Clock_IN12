// avr-gcc comes without libstdc++, so the little that virtual methods need is here.

#include <avr/interrupt.h>

extern "C" void __cxa_pure_virtual() {
    cli();
    for (;;) {
    }
}
