#include "palettefx.inc"

#ifndef CORE75_DISABLE_CUSTOM_DIRECT_RGB
RGB_MATRIX_EFFECT(DIRECT)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
extern uint8_t color_buffer[RGB_MATRIX_LED_COUNT * 2];
extern uint8_t brightness_buffer[RGB_MATRIX_LED_COUNT];

static bool DIRECT(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    for (uint8_t i = led_min; i < led_max; i++) {
        uint8_t hue = color_buffer[i * 2];
        uint8_t sat = color_buffer[i * 2 + 1];
        // Black/Off convention: H=0, S=0 means LED off
        if (hue == 0 && sat == 0) {
            rgb_matrix_set_color(i, 0, 0, 0);
        } else {
            RGB rgb = hsv_to_rgb((HSV){hue, sat, scale8(rgb_matrix_config.hsv.v, brightness_buffer[i])});
            rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
        }
    }

    return led_max < RGB_MATRIX_LED_COUNT;
}

#endif
#endif

RGB_MATRIX_EFFECT(RED_REACTIVE)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
#define REACTIVE_FADE_MS 500

extern uint8_t reactive_level[RGB_MATRIX_LED_COUNT];
extern bool reactive_pressed[RGB_MATRIX_LED_COUNT];
extern uint32_t reactive_last_update;

static bool RED_REACTIVE(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    uint32_t now = timer_read32();
    uint32_t elapsed = now - reactive_last_update;

    if (elapsed >= 10) {
        reactive_last_update = now;

        for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
            if (!reactive_pressed[i] && reactive_level[i] > 0) {
                uint16_t decrease =
                    ((uint32_t)elapsed * 255) / REACTIVE_FADE_MS;

                if (decrease >= reactive_level[i]) {
                    reactive_level[i] = 0;
                } else {
                    reactive_level[i] -= decrease;
                }
            }
        }
    }

    for (uint8_t i = led_min; i < led_max; i++) {
        uint8_t green = reactive_level[i];
        uint8_t red = 255 - green;

        rgb_matrix_set_color(i, red, green, 0);
    }

    return led_max < RGB_MATRIX_LED_COUNT;
}
#endif
