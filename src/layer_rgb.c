/*
 * Sofle per-key cluster RGB lighting module.
 *
 * Runs on each peripheral (left/right half). Subscribes to layer state
 * changes broadcast from the central dongle and updates the WS2812 strip
 * directly, bypassing ZMK's underglow effect system.
 *
 * Build with CONFIG_ZMK_RGB_UNDERGLOW=n in the peripheral conf so ZMK
 * does not fight this module for ownership of the LED strip.
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/logging/log.h>
#include <string.h>

#include <zmk/event_manager.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/events/activity_state_changed.h>
#include <zmk/keymap.h>

#include "led_maps.h"

LOG_MODULE_REGISTER(sofle_rgb, CONFIG_ZMK_LOG_LEVEL);

#define NUM_LEDS 29

static const struct device *strip = DEVICE_DT_GET(DT_CHOSEN(zmk_underglow));
static struct led_rgb pixels[NUM_LEDS];
static bool leds_on = true;

/* ── Colour palette ──────────────────────────────────────────────── */

#define C_OFF         ((struct led_rgb){.r = 0,   .g = 0,   .b = 0})
#define C_WARM_DIM    ((struct led_rgb){.r = 20,  .g = 13,  .b = 5})   /* base layer */
#define C_WARM_MED    ((struct led_rgb){.r = 35,  .g = 22,  .b = 8})   /* base active */

/* Nav/Num — left half */
#define C_BLUE_HI     ((struct led_rgb){.r = 0,   .g = 50,  .b = 180}) /* arrow keys */
#define C_BLUE_MED    ((struct led_rgb){.r = 0,   .g = 25,  .b = 90})  /* home/end/pgup/pgdn */
#define C_BLUE_DIM    ((struct led_rgb){.r = 0,   .g = 8,   .b = 35})  /* F-keys row */

/* Nav/Num — right half */
#define C_TEAL_HI     ((struct led_rgb){.r = 0,   .g = 120, .b = 90})  /* numpad digits */
#define C_CYAN_HI     ((struct led_rgb){.r = 0,   .g = 160, .b = 140}) /* operators */
#define C_AMBER       ((struct led_rgb){.r = 120, .g = 55,  .b = 0})   /* [ ] brackets */
#define C_RED_DIM     ((struct led_rgb){.r = 60,  .g = 0,   .b = 0})   /* BSPC */

/* Fn/Sys */
#define C_PURPLE_HI   ((struct led_rgb){.r = 70,  .g = 0,   .b = 140}) /* active fn keys */
#define C_PURPLE_DIM  ((struct led_rgb){.r = 25,  .g = 0,   .b = 50})  /* secondary fn */

/* ── Layer fill functions ─────────────────────────────────────────── */

static void fill_all(struct led_rgb color) {
    for (int i = 0; i < NUM_LEDS; i++) {
        pixels[i] = color;
    }
}

#if IS_ENABLED(CONFIG_SOFLE_RGB_LEFT)

static void fill_left(uint8_t layer) {
    switch (layer) {
    case 0: /* Main — dim warm white on all keys */
        fill_all(C_WARM_DIM);
        break;

    case 1: /* Nav/Num — arrow cluster highlighted */
        fill_all(C_OFF);
        /* F-key row */
        pixels[LED_L_N1]  = C_BLUE_DIM;
        pixels[LED_L_N2]  = C_BLUE_DIM;
        pixels[LED_L_N3]  = C_BLUE_DIM;
        pixels[LED_L_N4]  = C_BLUE_DIM;
        pixels[LED_L_N5]  = C_BLUE_DIM;
        /* Nav surround: Home/End/PgUp/PgDn */
        pixels[LED_L_Q]   = C_BLUE_MED;  /* Home */
        pixels[LED_L_E]   = C_BLUE_MED;  /* End  */
        pixels[LED_L_R]   = C_BLUE_MED;  /* PgUp */
        pixels[LED_L_F]   = C_BLUE_MED;  /* PgDn */
        /* Arrow keys — brightest */
        pixels[LED_L_W]   = C_BLUE_HI;   /* Up    */
        pixels[LED_L_A]   = C_BLUE_HI;   /* Left  */
        pixels[LED_L_S]   = C_BLUE_HI;   /* Down  */
        pixels[LED_L_D]   = C_BLUE_HI;   /* Right */
        /* Layer key dim so it's visible */
        pixels[LED_L_MO1] = C_BLUE_DIM;
        break;

    case 2: /* Fn/Sys — BT/USB keys highlighted */
        fill_all(C_OFF);
        /* BT selector row (N1-N5 positions) */
        pixels[LED_L_N1]  = C_PURPLE_HI;
        pixels[LED_L_N2]  = C_PURPLE_HI;
        pixels[LED_L_N3]  = C_PURPLE_HI;
        pixels[LED_L_N4]  = C_PURPLE_HI;
        pixels[LED_L_N5]  = C_PURPLE_HI;
        /* USB/BLE toggle (A/S positions) */
        pixels[LED_L_A]   = C_PURPLE_DIM;
        pixels[LED_L_S]   = C_PURPLE_DIM;
        /* Reset/Boot (Z/C positions) */
        pixels[LED_L_Z]   = C_RED_DIM;
        pixels[LED_L_C]   = C_RED_DIM;
        break;

    default:
        fill_all(C_WARM_DIM);
        break;
    }
}

#endif /* CONFIG_SOFLE_RGB_LEFT */

#if IS_ENABLED(CONFIG_SOFLE_RGB_RIGHT)

static void fill_right(uint8_t layer) {
    switch (layer) {
    case 0: /* Main — dim warm white on all keys */
        fill_all(C_WARM_DIM);
        break;

    case 1: /* Nav/Num — numpad cluster highlighted */
        fill_all(C_OFF);
        /* / and * above numpad */
        pixels[LED_R_SLASH]  = C_CYAN_HI;
        pixels[LED_R_STAR]   = C_CYAN_HI;
        /* [ ] at 9/0 positions */
        pixels[LED_R_LBKT]   = C_AMBER;
        pixels[LED_R_RBKT]   = C_AMBER;
        pixels[LED_R_BSPC]   = C_RED_DIM;
        /* Numpad digits */
        pixels[LED_R_N7_KEY] = C_TEAL_HI;
        pixels[LED_R_N8_KEY] = C_TEAL_HI;
        pixels[LED_R_N9_KEY] = C_TEAL_HI;
        pixels[LED_R_N4_KEY] = C_TEAL_HI;
        pixels[LED_R_N5_KEY] = C_TEAL_HI;
        pixels[LED_R_N6_KEY] = C_TEAL_HI;
        pixels[LED_R_N1_KEY] = C_TEAL_HI;
        pixels[LED_R_N2_KEY] = C_TEAL_HI;
        pixels[LED_R_N3_KEY] = C_TEAL_HI;
        /* 0 and dot (thumb area) */
        pixels[LED_R_DEL]    = C_TEAL_HI;
        /* Operators */
        pixels[LED_R_MINUS]  = C_CYAN_HI;
        pixels[LED_R_PLUS]   = C_CYAN_HI;
        pixels[LED_R_ENTER]  = C_CYAN_HI;
        /* Layer key */
        pixels[LED_R_MO2]    = C_TEAL_HI;
        break;

    case 2: /* Fn/Sys — F-keys highlighted */
        fill_all(C_OFF);
        pixels[LED_R_N6]     = C_PURPLE_HI; /* F6 */
        pixels[LED_R_SLASH]  = C_PURPLE_HI; /* F7 */
        pixels[LED_R_STAR]   = C_PURPLE_HI; /* F8 */
        pixels[LED_R_LBKT]   = C_PURPLE_HI; /* F9 */
        pixels[LED_R_RBKT]   = C_PURPLE_HI; /* F10 */
        pixels[LED_R_MINUS]  = C_PURPLE_DIM; /* F11 */
        pixels[LED_R_P]      = C_PURPLE_DIM; /* F12 */
        /* BT clear keys (thumb area) */
        pixels[LED_R_DEL]    = C_RED_DIM;
        pixels[LED_R_DOWN]   = C_RED_DIM;
        /* Reset/Boot on right side */
        pixels[LED_R_N1_KEY] = C_RED_DIM;
        pixels[LED_R_N2_KEY] = C_RED_DIM;
        pixels[LED_R_N3_KEY] = C_RED_DIM;
        pixels[LED_R_MO2]    = C_PURPLE_DIM;
        break;

    default:
        fill_all(C_WARM_DIM);
        break;
    }
}

#endif /* CONFIG_SOFLE_RGB_RIGHT */

/* ── Work item ───────────────────────────────────────────────────── */

static void rgb_work_handler(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(rgb_work, rgb_work_handler);

static void update_strip(void) {
    if (!leds_on) {
        memset(pixels, 0, sizeof(pixels));
    } else {
        uint8_t layer = zmk_keymap_highest_layer_active();
#if IS_ENABLED(CONFIG_SOFLE_RGB_LEFT)
        fill_left(layer);
#elif IS_ENABLED(CONFIG_SOFLE_RGB_RIGHT)
        fill_right(layer);
#else
        fill_all(C_WARM_DIM);
#endif
    }
    led_strip_update_rgb(strip, pixels, NUM_LEDS);
}

static void rgb_work_handler(struct k_work *work) {
    update_strip();
}

/* ── Diagnostic mode ─────────────────────────────────────────────── */

#if IS_ENABLED(CONFIG_ZMK_SOFLE_RGB_DIAGNOSE)
static uint8_t diag_led = 0;
static void diag_work_handler(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(diag_work, diag_work_handler);

static void diag_work_handler(struct k_work *work) {
    memset(pixels, 0, sizeof(pixels));
    pixels[diag_led] = (struct led_rgb){.r = 80, .g = 80, .b = 80};
    led_strip_update_rgb(strip, pixels, NUM_LEDS);
    LOG_INF("Diagnostic: LED %d", diag_led);
    diag_led = (diag_led + 1) % NUM_LEDS;
    k_work_schedule(&diag_work, K_MSEC(1000));
}
#endif

/* ── Event listeners ─────────────────────────────────────────────── */

static int layer_rgb_listener(const zmk_event_t *eh) {
    k_work_reschedule(&rgb_work, K_NO_WAIT);
    return ZMK_EV_EVENT_BUBBLE;
}
ZMK_LISTENER(layer_rgb, layer_rgb_listener);
ZMK_SUBSCRIPTION(layer_rgb, zmk_layer_state_changed);

static int activity_rgb_listener(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }
    leds_on = (ev->state == ZMK_ACTIVITY_ACTIVE);
    k_work_reschedule(&rgb_work, K_NO_WAIT);
    return ZMK_EV_EVENT_BUBBLE;
}
ZMK_LISTENER(activity_rgb, activity_rgb_listener);
ZMK_SUBSCRIPTION(activity_rgb, zmk_activity_state_changed);

/* ── Init ────────────────────────────────────────────────────────── */

static int layer_rgb_init(void) {
    if (!device_is_ready(strip)) {
        LOG_ERR("LED strip device not ready");
        return -ENODEV;
    }

#if IS_ENABLED(CONFIG_ZMK_SOFLE_RGB_DIAGNOSE)
    LOG_INF("Sofle RGB: diagnostic mode — watching LED indices on serial");
    k_work_schedule(&diag_work, K_MSEC(500));
#else
    k_work_schedule(&rgb_work, K_MSEC(200));
#endif

    return 0;
}

SYS_INIT(layer_rgb_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
