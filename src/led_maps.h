/*
 * LED index maps for the Eyelash Sofle (29 keys per half).
 *
 * Run a diagnostic build (CONFIG_ZMK_SOFLE_RGB_DIAGNOSE=y) first to
 * determine the actual chain order. The module cycles LED 0-28 one per
 * second so you can note which physical key each index corresponds to.
 *
 * Indices below assume a simple row-major left-to-right order:
 *   Row 0: 0-5   (ESC / N1-N5)
 *   Row 1: 6-11  (TAB / Q-T)
 *   Row 2: 12-17 (CAPS / A-G)
 *   Row 3: 18-23 (LSHFT / Z-B)
 *   Row 4: 24-28 (thumb cluster, outer-to-inner)
 *
 * Update these defines after running the diagnostic.
 */

#pragma once

/* ── Left half key positions ─────────────────────────────────────── */

/* Row 0 */
#define LED_L_ESC    0
#define LED_L_N1     1
#define LED_L_N2     2
#define LED_L_N3     3
#define LED_L_N4     4
#define LED_L_N5     5

/* Row 1 — arrow cluster on Nav layer */
#define LED_L_TAB    6
#define LED_L_Q      7   /* Home on Nav */
#define LED_L_W      8   /* UP on Nav   */
#define LED_L_E      9   /* End on Nav  */
#define LED_L_R      10  /* PgUp on Nav */
#define LED_L_T      11

/* Row 2 — arrow cluster on Nav layer */
#define LED_L_CAPS   12
#define LED_L_A      13  /* LEFT on Nav  */
#define LED_L_S      14  /* DOWN on Nav  */
#define LED_L_D      15  /* RIGHT on Nav */
#define LED_L_F      16  /* PgDn on Nav  */
#define LED_L_G      17

/* Row 3 */
#define LED_L_LSHFT  18
#define LED_L_Z      19
#define LED_L_X      20
#define LED_L_C      21
#define LED_L_V      22
#define LED_L_B      23

/* Row 4 — thumb */
#define LED_L_T0     24  /* trans */
#define LED_L_LALT   25
#define LED_L_LGUI   26
#define LED_L_LCTRL  27
#define LED_L_MO1    28  /* layer 1 key */

/* ── Right half key positions ────────────────────────────────────── */

/* Row 0 — / * above numpad; [ ] at 9/0 positions */
#define LED_R_CROSS  0   /* col7 center cross key */
#define LED_R_N6     1
#define LED_R_SLASH  2   /* KP / on Nav */
#define LED_R_STAR   3   /* KP * on Nav */
#define LED_R_LBKT   4   /* [ ({) on Nav — 9 position */
#define LED_R_RBKT   5   /* ] (}) on Nav — 0 position */
#define LED_R_BSPC   6

/* Row 1 — numpad 7/8/9 */
#define LED_R_N7_KEY 7   /* numpad 7 on Nav (Y position) */
#define LED_R_N8_KEY 8   /* numpad 8 on Nav (U position) */
#define LED_R_N9_KEY 9   /* numpad 9 on Nav (I position) */
#define LED_R_MINUS  10  /* KP - on Nav (O position) */
#define LED_R_P      11
#define LED_R_BSPC2  12

/* Row 2 — numpad 4/5/6 */
#define LED_R_H      13
#define LED_R_N4_KEY 14  /* numpad 4 on Nav (J position) */  /* PLACEHOLDER — confirm with diagnostic */
#define LED_R_N5_KEY 15  /* numpad 5 on Nav (K position) */
#define LED_R_N6_KEY 16  /* numpad 6 on Nav (L position) */
#define LED_R_PLUS   17  /* KP + on Nav (;) position */
#define LED_R_SQT    18

/* Row 3 — numpad 1/2/3 */
#define LED_R_N19    19
#define LED_R_N1_KEY 20  /* numpad 1 on Nav (N position) */
#define LED_R_N2_KEY 21  /* numpad 2 on Nav (M position) */
#define LED_R_N3_KEY 22  /* numpad 3 on Nav (, position) */
#define LED_R_ENTER  23  /* KP Enter on Nav (. position) */
#define LED_R_FSLH   24
#define LED_R_RET    25

/* Row 4 — thumb */
#define LED_R_DOWN   26  /* cross down key */
#define LED_R_MO2    27  /* layer 2 key */
#define LED_R_DEL    28
