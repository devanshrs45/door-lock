#ifndef FEEDBACK_H
#define FEEDBACK_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    FB_OFF,
    FB_IDLE,
    FB_SCAN,
    FB_SCAN_FAST,
    FB_LOCKOUT,
    FB_ADMIN,
    FB_DOOR_OPEN,
    FB_KEY,
    FB_GUEST_OK,
    FB_MASTER_OK,
    FB_WRONG,
    FB_DENIED,
    FB_REVOKED,
    FB_PATTERN_COUNT
} fb_pattern_t;

void feedback_init(void);
void feedback_set_base(fb_pattern_t p);
void feedback_flash(fb_pattern_t p);
void feedback_set_latch(bool unlocked);
void feedback_set_time_warning(bool on);
void feedback_set_dim(bool dim);
void feedback_boost(void);
bool feedback_busy(void);
void feedback_task(uint32_t now_ms);
const char *feedback_name(fb_pattern_t p);

#endif