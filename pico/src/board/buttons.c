#include "buttons.h"
#include "config.h"
#include "pico/stdlib.h"

#define DEBOUNCE_MS (30)

static const uint k_pins[BTN_COUNT] = {PIN_EXIT_BTN, PIN_DOOR, PIN_ENC_SW};
static bool s_raw[BTN_COUNT], s_down[BTN_COUNT], s_event[BTN_COUNT];
static uint32_t s_changed[BTN_COUNT];

void buttons_init(void) {
    for (int i = 0; i < BTN_COUNT; i++) {
        gpio_init(k_pins[i]);
        gpio_set_dir(k_pins[i], GPIO_IN);
        gpio_pull_up(k_pins[i]);
    }
    sleep_ms(2);
    for (int i = 0; i < BTN_COUNT; i++) {
        s_raw[i] = s_down[i] = !gpio_get(k_pins[i]);
    }
}

void buttons_poll(uint32_t now) {
    for (int i = 0; i < BTN_COUNT; i++) {
        bool raw = !gpio_get(k_pins[i]);
        if (raw != s_raw[i]) { s_raw[i] = raw; s_changed[i] = now; }
        if (raw != s_down[i] && now - s_changed[i] >= DEBOUNCE_MS) {
            s_down[i] = raw;
            if (raw) s_event[i] = true;   // new press
        }
    }
}

bool button_pressed(button_id_t id) {
    bool e = s_event[id];
    s_event[id] = false;
    return e;
}

bool button_is_down(button_id_t id) {
    return s_down[id];
}

