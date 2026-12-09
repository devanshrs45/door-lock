#include "feedback.h"
#include "board/neopixel.h"
#include "config.h"
#include "pico/stdlib.h"

#include <math.h>

static fb_pattern_t s_base = FB_IDLE;
static fb_pattern_t s_shot = FB_OFF;
static uint32_t s_base_start, s_shot_start;
static bool s_latch_unlocked, s_time_warn, s_dim;
static uint32_t s_boost_until, s_last_update;
static bool s_started;
static const char *k_names[FB_PATTERN_COUNT] = { 
    "off", "idle", "scan", "scan fast", "lockout", "admin", "door open", 
    "key", "guest ok", "master ok", "wrong", "denied", "revoked"
};

static uint32_t shot_length(fb_pattern_t p) {
    switch (p) {
        case FB_KEY: return 80;
        case FB_WRONG: return 600;
        case FB_GUEST_OK: case FB_MASTER_OK: case FB_DENIED: case FB_REVOKED: return RESULT_MS;
        default: return 0;
    }
}
 
const char *feedback_name(fb_pattern_t p) {
    return (p < FB_PATTERN_COUNT) ? k_names[p] : "?";
}

void feedback_init(void) {
    neopixel_init();
    s_base_start = to_ms_since_boot(get_absolute_time());
}

void feedback_set_base(fb_pattern_t p) {
    if (p != s_base) { s_base = p; s_base_start = to_ms_since_boot(get_absolute_time()); }
}

void feedback_flash(fb_pattern_t p) {
    s_shot = p;
    s_shot_start = to_ms_since_boot(get_absolute_time());
}

void feedback_set_latch(bool unlocked)   { s_latch_unlocked = unlocked; }
void feedback_set_time_warning(bool on)  { s_time_warn = on; }
void feedback_set_dim(bool dim)          { s_dim = dim; }
void feedback_boost(void)                { s_boost_until = to_ms_since_boot(get_absolute_time()) + 2000; }
bool feedback_busy(void)                 { return s_shot != FB_OFF; }


static float wave(uint32_t t, uint32_t period) {
    float ph = (float)(t % period) / (float)period;
    return 0.5f - 0.5f * cosf(ph * 6.2831853f);
}

static void colour_of(fb_pattern_t p, uint32_t t, uint32_t now, float *r, float *g, float *b) {
    *r = *g = *b = 0;
    switch (p) {
    case FB_IDLE: {
        float top = (now < s_boost_until) ? 0.9f : 0.35f;
        float k = 0.04f + top * wave(t, 4000);
        *b = k; *g = k * 0.25f;
        if (s_time_warn && (now % 5000) < 300) { *r = 0.6f; *g = 0; *b = 0.8f; }   // purple tick
        break;
    }
    case FB_SCAN:      { float k = 0.1f + 0.8f * wave(t, 1200); *g = k; *b = k; break; }
    case FB_SCAN_FAST: { float k = 0.1f + 0.8f * wave(t, 300);  *g = k; *b = k; break; }
    case FB_LOCKOUT:   { if ((t % 2000) < 1000) *r = 1.0f; break; }
    case FB_ADMIN:     { *r = *g = *b = 0.12f; break; }
    case FB_DOOR_OPEN: { if ((t % 1000) < 500) { *r = 0.9f; *b = 0.5f; } break; }
    case FB_KEY:       { *r = *g = *b = 0.8f; break; }
    case FB_GUEST_OK:  { *g = 1.0f; break; }
    case FB_MASTER_OK: { *r = 1.0f; *g = 0.55f; break; }
    case FB_WRONG:     { if (t < 120 || (t >= 240 && t < 360)) *r = 1.0f; break; }
    case FB_DENIED:    { *r = 1.0f; *g = 0.3f; break; }
    case FB_REVOKED:   { *r = 1.0f; break; }
    default: break;
    }
}

static uint8_t to8(float v, float scale) {
    float x = v * scale * 255.0f;
    if (x < 0) x = 0;
    if (x > 255) x = 255;
    return (uint8_t)x;
}

void feedback_task(uint32_t now) {
    if (now - s_last_update < 20) return; 
    s_last_update = now;

    if (s_shot != FB_OFF && now - s_shot_start >= shot_length(s_shot)) s_shot = FB_OFF;

    float r, g, b;
    if (s_shot != FB_OFF) colour_of(s_shot, now - s_shot_start, now, &r, &g, &b);
    else                  colour_of(s_base, now - s_base_start, now, &r, &g, &b);

    float scale = s_dim ? 0.25f : 1.0f;
    neopixel_set(0, to8(r, scale), to8(g, scale), to8(b, scale));

    if (s_latch_unlocked) neopixel_set(1, 0, to8(0.6f, scale), 0);
    else                  neopixel_set(1, to8(0.4f, scale), 0, 0);
    neopixel_show();
}
