// Copyright 2026 URX Core75 custom effects
//
// Curated custom RGB Matrix effects for the URX Core75 (82 LEDs, ES32 FS026).
//
// This file is intentionally written WITHOUT an include guard, exactly like
// palettefx.inc: rgb_matrix.c includes rgb_matrix_user.inc several times in the
// same translation unit, each time with a different meaning for
// RGB_MATRIX_EFFECT(), so it must be re-evaluated every time.
//
// It is included from rgb_matrix_user.inc BEFORE RGB_MATRIX_EFFECT(DIRECT) so
// that DIRECT stays the last entry in the enum. VIA selects "Per Key RGB" with
// mode 255, which rgb_matrix_mode_eeprom_helper() clamps to
// RGB_MATRIX_EFFECT_MAX - 1 -- i.e. the last declared effect. Keeping DIRECT
// last preserves that behaviour.
//
// Mode-ID map (must stay in sync with URX_Core75_VIA.json):
//   47..52  PaletteFX (Gradient/Flow/Ripple/Sparkle/Vortex/Reactive)
//   53      CORE75_AURORA
//   54      CORE75_PLASMA
//   55      CORE75_OCEAN
//   56      CORE75_LAVA
//   57      CORE75_COMET
//   58      CORE75_SCANNER
//   59      CORE75_NEON_PULSE
//   60      CORE75_SPECTRUM
//   61      CORE75_RAINBOW_SWEEP
//   62      CORE75_TWINKLE
//   63      CORE75_CYBERPUNK
//   64      CORE75_VORTEX_SPIN
//   65      CORE75_KEYRIPPLE
//   66      CORE75_METEOR_SHOWER
//   67      CORE75_DUAL_BREATHE
//   68      DIRECT (Per Key RGB, last -- do not move)

// ---------------------------------------------------------------- declarations
RGB_MATRIX_EFFECT(CORE75_AURORA)
RGB_MATRIX_EFFECT(CORE75_PLASMA)
RGB_MATRIX_EFFECT(CORE75_OCEAN)
RGB_MATRIX_EFFECT(CORE75_LAVA)
RGB_MATRIX_EFFECT(CORE75_COMET)
RGB_MATRIX_EFFECT(CORE75_SCANNER)
RGB_MATRIX_EFFECT(CORE75_NEON_PULSE)
RGB_MATRIX_EFFECT(CORE75_SPECTRUM)
RGB_MATRIX_EFFECT(CORE75_RAINBOW_SWEEP)
RGB_MATRIX_EFFECT(CORE75_TWINKLE)
RGB_MATRIX_EFFECT(CORE75_CYBERPUNK)
RGB_MATRIX_EFFECT(CORE75_VORTEX_SPIN)
RGB_MATRIX_EFFECT(CORE75_KEYRIPPLE)
RGB_MATRIX_EFFECT(CORE75_METEOR_SHOWER)
RGB_MATRIX_EFFECT(CORE75_DUAL_BREATHE)

// -------------------------------------------------------------- implementations
#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// Shared helper: animation time scaled by the user's effect-speed setting.
static inline uint8_t core75_time(void) {
    return scale16by8(g_rgb_timer, qadd8(rgb_matrix_config.speed / 4, 1));
}

// ===========================================================================
// CORE75_AURORA -- soft vertical aurora curtains, slowly drifting in hue.
// ===========================================================================
static bool CORE75_AURORA(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x = g_led_config.point[i].x;
        uint8_t y = g_led_config.point[i].y;
        uint8_t wave = sin8(y * 3 + t);
        hsv_t   hsv  = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(x / 4) + (uint8_t)(t / 6);
        hsv.s = scale8(hsv.s, qadd8(wave, 48));
        hsv.v = scale8(hsv.v, qadd8(scale8(wave, 160), 48));
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_PLASMA -- classic 3-wave plasma field.
// ===========================================================================
static bool CORE75_PLASMA(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x = g_led_config.point[i].x;
        uint8_t y = g_led_config.point[i].y;
        uint8_t v = sin8(x * 4 + t);
        v         = qadd8(v, sin8(y * 4 - t));
        v         = qadd8(v, sin8((x + y) * 2 + t));
        hsv_t hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(v / 3);
        hsv.v = scale8(hsv.v, v);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_OCEAN -- layered cyan/blue swell.
// ===========================================================================
static bool CORE75_OCEAN(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x    = g_led_config.point[i].x;
        uint8_t y    = g_led_config.point[i].y;
        uint8_t wave = sin8(x * 3 + t * 2);
        uint8_t rip  = sin8(y * 6 - t);
        uint8_t v    = scale8(qadd8(wave / 2, 96), qadd8(rip / 2, 96));
        hsv_t   hsv  = rgb_matrix_config.hsv;
        hsv.h        = 132 + (uint8_t)(wave / 16); // teal -> blue
        hsv.s        = qadd8(hsv.s, 40);
        hsv.v        = scale8(rgb_matrix_config.hsv.v, v);
        rgb_t rgb    = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_LAVA -- warm rising embers, bottom brightest.
// ===========================================================================
static bool CORE75_LAVA(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x    = g_led_config.point[i].x;
        uint8_t y    = g_led_config.point[i].y;
        uint8_t heat = (y < 85) ? (uint8_t)(255 - y * 3) : 0; // brighter near bottom
        uint8_t flick = qadd8(192, (uint8_t)(sin8(x * 5 + t * 3) / 4));
        uint8_t v     = scale8(heat, flick);
        hsv_t   hsv   = rgb_matrix_config.hsv;
        hsv.h         = 8 + (uint8_t)(sin8(x * 2 + t) / 8); // red -> orange
        hsv.s         = qadd8(hsv.s, 60);
        hsv.v         = scale8(rgb_matrix_config.hsv.v, v);
        rgb_t rgb     = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_COMET -- a comet sweeps across with a fading tail.
// ===========================================================================
static bool CORE75_COMET(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t   = core75_time();
    uint8_t pos = t; // 0..255 wraps across the board
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x  = g_led_config.point[i].x;
        int16_t d  = (int16_t)x - (int16_t)pos;
        if (d < 0) d = -d;
        uint8_t v  = (d < 40) ? (uint8_t)(255 - d * 6) : 0;
        hsv_t   hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(x / 8);
        hsv.v  = scale8(rgb_matrix_config.hsv.v, v);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_SCANNER -- Knight-Rider style bouncing bar.
// ===========================================================================
static bool CORE75_SCANNER(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t   = core75_time();
    uint8_t pos = triwave8(t);
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x = g_led_config.point[i].x;
        int16_t d = (int16_t)x - (int16_t)pos;
        if (d < 0) d = -d;
        uint8_t v = (d < 24) ? (uint8_t)(255 - d * 10) : 0;
        hsv_t   hsv = rgb_matrix_config.hsv;
        hsv.v  = scale8(rgb_matrix_config.hsv.v, v);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_NEON_PULSE -- breathing glow with a horizontal hue gradient.
// ===========================================================================
static bool CORE75_NEON_PULSE(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t      = core75_time();
    uint8_t breath = scale8(abs8(sin8(t) - 128) * 2, 255);
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        hsv_t hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(g_led_config.point[i].x / 8);
        hsv.v  = scale8(rgb_matrix_config.hsv.v, breath);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_SPECTRUM -- animated equaliser bars that rise and fall.
// ===========================================================================
static bool CORE75_SPECTRUM(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x     = g_led_config.point[i].x;
        uint8_t y     = g_led_config.point[i].y;
        uint8_t bar   = sin8(x * 5 + t) / 4;       // 0..63 bar height
        uint8_t level = (y < bar) ? 255 : 0;
        if (y + 1 == bar) level = 255;             // bright cap
        hsv_t hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(bar);
        hsv.v  = scale8(rgb_matrix_config.hsv.v, level);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_RAINBOW_SWEEP -- diagonal rainbow washing across.
// ===========================================================================
static bool CORE75_RAINBOW_SWEEP(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        hsv_t hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)((g_led_config.point[i].x + g_led_config.point[i].y) * 2) + t;
        hsv.s  = 255;
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_TWINKLE -- sparse stars that fade in and out.
// ===========================================================================
static bool CORE75_TWINKLE(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    static uint8_t tw[RGB_MATRIX_LED_COUNT];

    if (params->init) {
        for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) tw[i] = 0;
    }
    if (led_min == 0) {
        for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
            tw[i] = scale8(tw[i], 224);                     // fade out
            if (tw[i] == 0 && random8() < 5) tw[i] = 255;   // spawn a star
        }
    }
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        hsv_t hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(i * 3);
        hsv.v  = scale8(rgb_matrix_config.hsv.v, tw[i]);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_CYBERPUNK -- magenta/cyan dual-tone chase.
// ===========================================================================
static bool CORE75_CYBERPUNK(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x   = g_led_config.point[i].x;
        uint8_t y   = g_led_config.point[i].y;
        uint8_t pos = (uint8_t)((x + y) * 2) + t;
        uint8_t w   = sin8(pos);
        hsv_t   hsv = rgb_matrix_config.hsv;
        hsv.h       = (w < 128) ? 138 : 191; // cyan : magenta
        hsv.s       = qadd8(hsv.s, 80);
        hsv.v       = scale8(rgb_matrix_config.hsv.v, qadd8(w / 2, 96));
        rgb_t rgb   = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_VORTEX_SPIN -- rotating spiral of hue.
// ===========================================================================
static bool CORE75_VORTEX_SPIN(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        int16_t dx  = (int16_t)g_led_config.point[i].x - k_rgb_matrix_center.x;
        int16_t dy  = (int16_t)g_led_config.point[i].y - k_rgb_matrix_center.y;
        hsv_t   hsv = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(sin8((uint8_t)(dx * 2 + t)) + cos8((uint8_t)(dy * 2 - t)));
        hsv.v  = scale8(rgb_matrix_config.hsv.v, qadd8(sin8((uint8_t)(dx + dy + t)), 64));
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_KEYRIPPLE -- keys light up and fade out after a press.
// ===========================================================================
static hsv_t CORE75_KEYRIPPLE_math(hsv_t hsv, uint16_t offset) {
    uint8_t fade = (offset > 1020) ? 0 : (uint8_t)(255 - offset / 4);
    hsv.v        = scale8(hsv.v, fade);
    return hsv;
}

static bool CORE75_KEYRIPPLE(effect_params_t* params) {
    return effect_runner_reactive(params, &CORE75_KEYRIPPLE_math);
}

// ===========================================================================
// CORE75_METEOR_SHOWER -- meteors falling down each column.
// ===========================================================================
static bool CORE75_METEOR_SHOWER(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t = core75_time();
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x     = g_led_config.point[i].x;
        uint8_t y     = g_led_config.point[i].y;
        uint8_t headY = scale8(sin8(t + (uint8_t)(x * 3)), 64); // 0..64 falling head
        int16_t d     = (int16_t)y - (int16_t)headY;
        if (d < 0) d = -d;
        uint8_t v     = (d < 12) ? (uint8_t)(255 - d * 20) : 0;
        hsv_t   hsv   = rgb_matrix_config.hsv;
        hsv.h += (uint8_t)(x / 16);
        hsv.v  = scale8(rgb_matrix_config.hsv.v, v);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// ===========================================================================
// CORE75_DUAL_BREATHE -- two colours breathing on opposite halves.
// ===========================================================================
static bool CORE75_DUAL_BREATHE(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    uint8_t t      = core75_time();
    uint8_t breath = scale8(abs8(sin8(t) - 128) * 2, 255);
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint8_t x   = g_led_config.point[i].x;
        hsv_t   hsv = rgb_matrix_config.hsv;
        hsv.h += (x < 112) ? 0 : 128;
        hsv.v  = scale8(rgb_matrix_config.hsv.v, breath);
        rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
