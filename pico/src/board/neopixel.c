/*
neopixel.c: use pio1, state machine 0 (pio0 stays free for the camera). Keep colours in an array. In
show, first wait until at least 300 µs have passed since the last show (the bulbs only latch new colours
after the line stays low that long). Build a 24-bit word in R,G,B order (or G,R,B if NEO_RGB_ORDER is 0)
and put word << 8 into the FIFO, because the top 24 bits are sent. Then wait for the FIFO to empty plus
about 40 µs.
*/

#include "neopixel.h"
#include "config.h"
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "ws2812.pio.h"

static PIO s_pio = pio1;
static uint s_sm = 0;
static uint8_t s_rgb[NEO_COUNT][3] = {0};
static absolute_time_t s_last_show;

void neopixel_init(void) {
    uint offset = pio_add_program(s_pio, &ws2812_program);
    ws2812_program_init(s_pio, s_sm, offset, NEO_PIN, 800000.0f);
    s_last_show = get_absolute_time();
    neopixel_set(0, 0, 0, 0);
    neopixel_set(1, 0, 0, 0);
    neopixel_show();
}

void neopixel_set(int index, uint8_t r, uint8_t g, uint8_t b) {
    if ((index >= 0) && (index < NEO_COUNT)) {
        s_rgb[index][0] = r;
        s_rgb[index][1] = g;
        s_rgb[index][2] = b;
    }
}

void neopixel_show(void) {
    while (absolute_time_diff_us(s_last_show, get_absolute_time()) < 300) {
        tight_loop_contents();
    }

    for (int i = 0; i < NEO_COUNT; i++) {
#if NEO_RGB_ORDER == 1
        uint32_t word = (s_rgb[i][0] << 16) | (s_rgb[i][1] << 8) | s_rgb[i][2];
#else
        uint32_t word = (s_rgb[i][1] << 16) | (s_rgb[i][0] << 8) | s_rgb[i][2];
#endif
        pio_sm_put_blocking(s_pio, s_sm, word << 8);
    }

    while (!pio_sm_is_tx_fifo_empty(s_pio, s_sm)) {
        tight_loop_contents();
    }
    sleep_us(40);
    s_last_show = get_absolute_time();
}


