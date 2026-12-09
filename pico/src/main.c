#include "pico/stdlib.h"
#include "board/neopixel.h"

int main(void) {
    stdio_init_all();
    neopixel_init();
    neopixel_set(0, 60, 0, 0);   // bulb 1 red
    neopixel_set(1, 0, 60, 0);   // bulb 2 green
    neopixel_show();
    while (true) tight_loop_contents();
}