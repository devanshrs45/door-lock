#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    BTN_EXIT,
    BTN_DOOR,
    BTN_ENC_SW,
    BTN_COUNT
} button_id_t;

void buttons_init(void);
void buttons_poll(uint32_t now_ms);
bool button_pressed(button_id_t id);
bool button_is_down(button_id_t id);

#define door_is_closed() button_is_down(BTN_DOOR)   // stage 4

#endif