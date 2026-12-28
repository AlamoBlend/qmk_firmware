#include QMK_KEYBOARD_H

// Order is priority: Lower and Raise win over Gaming.
enum custom_layers {
     _QWERTY,
     _GAMING,
     _LOWER,
     _RAISE
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_QWERTY] = LAYOUT(
KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5,               KC_6, KC_7, KC_8, KC_9, KC_0, KC_BSPC,
KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T,               KC_Y, KC_U, KC_I, KC_O, KC_P, KC_DEL,
KC_CAPS, KC_A, KC_S, KC_D, KC_F, KC_G,              KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT,
KC_LCTL, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_LALT,     KC_ENT, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
KC_LGUI, MO(_LOWER), KC_LSFT,                       KC_SPC, MO(_RAISE), KC_RALT
    ),

    [_GAMING] = LAYOUT(
KC_ESC, _______, _______, _______, _______, _______,            _______, _______, _______, _______, _______, _______,
_______, _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,
KC_LCTL, _______, _______, _______, _______, _______,           _______, _______, _______, _______, _______, _______,
KC_LSFT, _______, _______, _______, _______, _______, MO(_RAISE),  _______, _______, _______, _______, _______, _______, _______,
KC_LALT, _______, KC_SPC,                                       KC_RCTL, _______, _______
    ),

    [_LOWER] = LAYOUT(
KC_ESC, KC_EXLM, KC_AT, KC_HASH, KC_DLR, KC_PERC,               KC_CIRC, KC_NUM, KC_PSLS, KC_PAST, KC_RPRN, KC_PGUP,
KC_GRV, _______, _______, KC_UP, _______, _______,              _______, KC_P7, KC_P8, KC_P9, KC_PDOT, KC_PGDN,
_______, _______, KC_LEFT, KC_DOWN, KC_RGHT, KC_LBRC,           KC_RBRC, KC_P4, KC_P5, KC_P6, KC_PPLS, KC_PIPE,
_______, _______, _______, _______, _______, KC_LCBR, KC_LPRN,  KC_RPRN, KC_RCBR, KC_P1, KC_P2, KC_P3, KC_PMNS, _______,
_______, _______, _______,                                      KC_PENT, _______, KC_P0
    ),

    [_RAISE] = LAYOUT(
KC_F12, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5,                      KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11,
RM_TOGG, KC_CAPS, KC_LGUI, KC_MUTE, _______, _______,           KC_APP, KC_INS, KC_PSCR, KC_SCRL, KC_PAUS, _______,
_______, KC_MPRV, KC_MNXT, KC_VOLU, KC_PGUP, KC_UNDS,           KC_EQL, KC_HOME, KC_RCTL, KC_RALT, KC_RGUI, KC_BSLS,
_______, KC_MSTP, KC_MPLY, KC_VOLD, KC_PGDN, KC_MINS, _______,  TG(_GAMING), KC_PLUS, KC_END, _______, _______, _______, _______,
_______, _______, _______,                                      _______, _______, _______
    )
};

void keyboard_post_init_user(void) {
    rgb_matrix_mode(RGB_MATRIX_SOLID_REACTIVE);
    rgb_matrix_sethsv(HSV_WHITE);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    switch (get_highest_layer(state)) {
        case _RAISE:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_YELLOW);
            break;
        case _LOWER:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_GREEN);
            break;
        case _GAMING:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_RED);
            break;
        default:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_REACTIVE);
            rgb_matrix_sethsv_noeeprom(HSV_WHITE);
            break;
    }
    return state;
}

// ---- Per-key lighting ----
// Lower and Raise: color each key by what it does; unmapped keys are off.
// Gaming: dim red, with WASD and the keys Gaming changes at full brightness.
// The underglow keeps the layer color set above.

enum key_hues {
    HUE_SYSTEM   = 0,   // red
    HUE_MODIFIER = 16,  // orange
    HUE_MEDIA    = 43,  // yellow
    HUE_NUMPAD   = 85,  // green
    HUE_NAV      = 170, // blue
    HUE_LAYER    = 191, // purple
    HUE_DANGER   = 220, // pink: bootloader and erase settings
};

// What a key does right now: follow transparent keys down the active layers.
static uint16_t active_keycode(uint8_t layer, keypos_t pos) {
    for (int8_t l = layer; l >= 0; l--) {
        if (l == 0 || layer_state_cmp(layer_state, l)) {
            uint16_t keycode = keymap_key_to_keycode(l, pos);
            if (keycode != KC_TRNS) return keycode;
        }
    }
    return KC_NO;
}

static hsv_t color_by_type(uint16_t keycode, uint8_t val) {
    switch (keycode) {
        case QK_BOOTLOADER:
        case QK_CLEAR_EEPROM:
            return (hsv_t){HUE_DANGER, 255, val};
        case KC_NUM_LOCK: // bright when on, dim when off
            return (hsv_t){HUE_NUMPAD, 255, host_keyboard_led_state().num_lock ? val : val / 6};
        case KC_ESCAPE:
        case KC_CAPS_LOCK:
        case KC_APPLICATION:
        case KC_F1 ... KC_PAUSE: // F1-F12, Print Screen, Scroll Lock, Pause
            return (hsv_t){HUE_SYSTEM, 255, val};
        case KC_INSERT ... KC_UP: // Insert, Home, End, Page keys, Delete, arrows
            return (hsv_t){HUE_NAV, 255, val};
        case KC_KP_SLASH ... KC_KP_DOT:
            return (hsv_t){HUE_NUMPAD, 255, val};
    }
    if (IS_MODIFIER_KEYCODE(keycode)) return (hsv_t){HUE_MODIFIER, 255, val};
    if (IS_CONSUMER_KEYCODE(keycode) || IS_QK_LIGHTING(keycode)) return (hsv_t){HUE_MEDIA, 255, val};
    if (IS_QK_MOMENTARY(keycode) || IS_QK_TOGGLE_LAYER(keycode)) return (hsv_t){HUE_LAYER, 255, val};
    return (hsv_t){0, 0, val}; // symbols and everything else: white
}

static hsv_t key_color(uint8_t layer, keypos_t pos, uint8_t val) {
    uint16_t mapped = keymap_key_to_keycode(layer, pos);
    uint16_t active = active_keycode(layer, pos);

    if (layer == _GAMING) {
        bool bright = mapped != KC_TRNS || active == KC_W || active == KC_A || active == KC_S || active == KC_D;
        return (hsv_t){HUE_SYSTEM, 255, bright ? val : val / 4};
    }
    // Unmapped here: off, unless a modifier shows through, since that is still useful.
    if (mapped <= KC_TRNS && !(mapped == KC_TRNS && IS_MODIFIER_KEYCODE(active))) return (hsv_t){0, 0, 0};
    return color_by_type(active, val);
}

bool rgb_matrix_indicators_user(void) {
    uint8_t layer = get_highest_layer(layer_state);
    if (layer == _QWERTY) return false;

    // rgb_matrix_set_color() skips the board's brightness limit; this value respects it.
    uint8_t val = rgb_matrix_get_val();
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED) continue;
            rgb_t rgb = hsv_to_rgb(key_color(layer, (keypos_t){.row = row, .col = col}, val));
            rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
        }
    }
    return false;
}
