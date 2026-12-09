// stage1_demo.c - Stage 1 test program: press the button to step through
// every light pattern. Use it INSTEAD of src/main.c.
#include <stdio.h>
#include "pico/stdlib.h"
#include "config.h"
#include "core/feedback.h"
#include "board/buttons.h"

static const fb_pattern_t k_list[] = {
    FB_IDLE, FB_KEY, FB_SCAN, FB_SCAN_FAST, FB_GUEST_OK, FB_MASTER_OK, FB_WRONG,
    FB_DENIED, FB_REVOKED, FB_LOCKOUT, FB_DOOR_OPEN, FB_ADMIN
};
#define N (int)(sizeof k_list / sizeof k_list[0])

int main(void) {
    stdio_init_all();
    buttons_init();
    feedback_init();

    int i = 0;
    uint32_t last_shot = 0;
    feedback_set_base(k_list[0]);

    while (true) {
        uint32_t now = to_ms_since_boot(get_absolute_time());
        buttons_poll(now);

        if (button_pressed(BTN_EXIT)) {
            i = (i + 1) % (N + 1);              // the extra step shows the purple time warning
            bool warn = (i == N);
            fb_pattern_t p = warn ? FB_IDLE : k_list[i];
            feedback_set_time_warning(warn);
            feedback_set_latch(i % 2);          // bulb 2 flips red/green on every press
            if (p >= FB_KEY) { feedback_set_base(FB_OFF); feedback_flash(p); last_shot = now; }
            else feedback_set_base(p);
            printf("pattern %d: %s%s\n", i, feedback_name(p), warn ? " + time warning" : "");
        }

        // one-shot patterns end by themselves; replay them every 1.5 s so you can watch
        if (i < N && k_list[i] >= FB_KEY && now - last_shot > 1500) {
            feedback_flash(k_list[i]);
            last_shot = now;
        }

        feedback_task(now);   // updates the bulbs, must run every loop
    }
}