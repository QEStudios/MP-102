// Copyright 2023 QMK
// Copyright 2026 SKM GEEK
// SPDX-License-Identifier: GPL-2.0-or-later

// alternative MP-102 keymap for osu!mania

#include QMK_KEYBOARD_H

#define ENCODER_A_ROUTING_PIN GP22 // encoder A pins are also routed through this MCU pin

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     *     Scroll     Volume
     *     (F23)      (MUTE)
     * ┌─────┬─────┬─────┬─────┐
     * │ F13 │GRAVE│ ESC │ENTER│
     * ├─────┼─────┼─────┼─────┤
     * │  D  │ DN  │ UP  │  K  │
     * └─────┼─────┼─────┼─────┘
     *       │  F  │  J  │
     *       └─────┴─────┘
     */
    [0] = LAYOUT_ortho_4x3(
        KC_F13,   KC_GRV,   KC_ESC,   KC_ENT,
        KC_D,     KC_DOWN,  KC_UP,    KC_K,
        KC_F23,   KC_F,     KC_J,     KC_MUTE
    )
};

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = { ENCODER_CCW_CW(MS_WHLU, MS_WHLD),  ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  },
};
#endif

void keyboard_pre_init_user(void) {
    gpio_set_pin_input(ENCODER_A_ROUTING_PIN);
}
