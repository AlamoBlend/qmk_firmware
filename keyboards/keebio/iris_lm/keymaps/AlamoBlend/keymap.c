#include QMK_KEYBOARD_H

enum custom_layers {
     _QWERTY,
     _LOWER,
     _RAISE,
     _GAMING
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_QWERTY] = LAYOUT(
KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5,               KC_6, KC_7, KC_8, KC_9, KC_0, KC_BSPC,
KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T,               KC_Y, KC_U, KC_I, KC_O, KC_P, KC_DEL,
KC_CAPS, KC_A, KC_S, KC_D, KC_F, KC_G,              KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT,
KC_LCTL, KC_Z, KC_X, KC_C, KC_V, KC_B, TG(_GAMING), KC_ENT, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
KC_LGUI, MO(_LOWER), KC_LSFT,                       KC_SPC, MO(_RAISE), KC_RALT
    ),

    [_LOWER] = LAYOUT(
KC_ESC, KC_EXLM, KC_AT, KC_HASH, KC_DLR, KC_PERC,               KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PGUP,
KC_GRV, _______, _______, KC_UP, _______, _______,              _______, KC_P7, KC_P8, KC_P9, KC_P0, KC_PGDN,
KC_DEL, _______, KC_LEFT, KC_DOWN, KC_RGHT, KC_LBRC,            KC_RBRC, KC_P4, KC_P5, KC_P6, KC_PLUS, KC_PIPE,
RM_NEXT, EE_CLR, _______, _______, _______, KC_LCBR, KC_LPRN,   KC_RPRN, KC_RCBR, KC_P1, KC_P2, KC_P3, KC_MINS, _______,
_______, _______, _______,                                      KC_ENT, _______, KC_P0
    ),

    [_RAISE] = LAYOUT(
KC_F12, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5,                      KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11,
RM_TOGG, KC_EXLM, KC_AT, KC_HASH, KC_DLR, KC_PERC,              KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, QK_BOOT,
RM_NEXT, KC_MPRV, KC_MNXT, KC_VOLU, KC_PGUP, KC_UNDS,           KC_EQL, KC_HOME, RM_HUEU, RM_SATU, RM_VALU, KC_BSLS,
KC_MUTE, KC_MSTP, KC_MPLY, KC_VOLD, KC_PGDN, KC_MINS, _______,  _______, KC_PLUS, KC_END, RM_HUED, RM_SATD, RM_VALD, EE_CLR,
_______, _______, _______,                                      _______, _______, _______
    ),

    [_GAMING] = LAYOUT(
_______, _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,
_______, _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,
KC_LCTL, _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,
KC_LSFT, _______, _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______, _______, _______,
_______, _______, KC_SPC,                                       _______, _______, _______
    )
};

void keyboard_post_init_user(void) {
    rgb_matrix_mode(RGB_MATRIX_SOLID_REACTIVE);
    rgb_matrix_sethsv(HSV_WHITE);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    if (layer_state_cmp(state, _GAMING)) {
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        rgb_matrix_sethsv_noeeprom(HSV_RED);
    } else if (layer_state_cmp(state, _RAISE)) {
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        rgb_matrix_sethsv_noeeprom(HSV_YELLOW);
    } else if (layer_state_cmp(state, _LOWER)) {
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        rgb_matrix_sethsv_noeeprom(HSV_GREEN);
    } else {
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_REACTIVE);
        rgb_matrix_sethsv_noeeprom(HSV_WHITE);
    }
    return state;
}

// On Lower and Raise, turn off the keys that have no mapping on that layer.
// Mapped keys and the underglow keep the layer color set above.
bool rgb_matrix_indicators_user(void) {
    uint8_t layer = get_highest_layer(layer_state);
    if (layer != _LOWER && layer != _RAISE) {
        return false;
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            // KC_NO (XXXXXXX) and KC_TRNS (_______) are the two lowest keycodes.
            if (led != NO_LED && keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col}) <= KC_TRNS) {
                rgb_matrix_set_color(led, 0, 0, 0);
            }
        }
    }
    return false;
}
