#include <stdio.h>
#include "pico/stdlib.h"
#include "board/neopixel.h"
#include "board/buttons.h"


int main() {
    stdio_init_all();
    buttons_init();
    neopixel_init();

    neopixel_set(0, 60, 0, 0);
    neopixel_set(1, 0, 60, 0);
    neopixel_show();

    // gpio_init(PICO_DEFAULT_LED_PIN);
    // gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    // bool on = false;

    while (true) {
        buttons_poll(to_ms_since_boot(get_absolute_time()));
        if (button_pressed(BTN_EXIT)) {
            printf("pressed\n");
        }
    }
}
