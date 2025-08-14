// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// Layer definitions
enum layers {
    _COLEMAK = 0,
    _ONE = 1
};

// Custom keycodes for macros
enum custom_keycodes {
    MACRO_QUOTE_PLUS_Y = SAFE_RANGE,
    MACRO_CTRL_A_BRACKET_B,
    MACRO_SPACE_CMD_V,
    MACRO_CMD_TAB,
    MACRO_CTRL_A_N_CMD_V_ENTER
};

void keyboard_post_init_user(void) {
    // Customise these values to desired behaviour
    debug_enable=true;
    debug_matrix=true;
    //debug_keyboard=true;
    //debug_mouse=true;
}

// Macro processing
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MACRO_QUOTE_PLUS_Y:
            if (record->event.pressed) {
                SEND_STRING(SS_LSFT("'") SS_DELAY(100) "+" SS_DELAY(100) "y");
            }
            break;
        case MACRO_CTRL_A_BRACKET_B:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("a") SS_DELAY(100) "[" SS_DELAY(100) SS_LCTL("b"));
            }
            break;
        case MACRO_SPACE_CMD_V:
            if (record->event.pressed) {
                SEND_STRING(" " SS_DELAY(100) SS_LCMD("v"));
            }
            break;
        case MACRO_CMD_TAB:
            if (record->event.pressed) {
                SEND_STRING(SS_LCMD("\t"));
            }
            break;
        case MACRO_CTRL_A_N_CMD_V_ENTER:
            if (record->event.pressed) {
                SEND_STRING(SS_LCTL("a") SS_DELAY(100) "n" SS_DELAY(100) SS_LCMD("v") SS_DELAY(100) "\n");
            }
            break;
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * Layer 0: Colemak (based on Moonlander "Colmak" layer)
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │ =   │ 1 │ 2 │ 3 │ 4 │ 5 │M1 │           │M2 │ 6 │ 7 │ 8 │ 9 │ 0 │  -  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ TAB │ Q │ W │ F │ P │ B │TAB│           │BSP│ J │ L │ U │ Y │ ; │  \  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ BSP │ A │ R │ S │ T │ G │DEL│           │ M │ N │ E │ I │ O │ ' │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │LSFT │Z/C│ X │ C │ D │ V │GRV│           │ K │ H │ , │ . │ / │RSFT│
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     *           │ESC│LFT│RGT│C+A│CMD│           │MED│SPC│ ↑ │ ↓ │ALT│
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │TAB│CW │           │TAB│SPC│
     *                       └───┴───┘           └───┴───┘
     *
     * Key: M1=Macro1, M2=Macro2, Z/C=Z tap/Ctrl hold, C+A=Ctrl+A
     *      CW=CapsWord, MED=Media layer toggle, BSP=Backspace
     *      GRV=Grave with Ctrl+Alt hold, CMD=Left Cmd
     */
    [_COLEMAK] = LAYOUT_split(
        KC_EQL,         KC_1,                      KC_2,           KC_3,    KC_4,    KC_5,     MACRO_QUOTE_PLUS_Y,               MACRO_CTRL_A_BRACKET_B, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_TAB,         KC_Q,                      KC_W,           KC_F,    KC_P,    KC_B,     KC_TAB,                           KC_BSPC,                KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, KC_BSLS,
        KC_BSPC,        KC_A,                      KC_R,           KC_S,    KC_T,    KC_G,     KC_DEL,                           KC_LBRC,                KC_M,    KC_N,    KC_E,    KC_I,    KC_O,    KC_QUOT,
        KC_LSFT,        MT(MOD_LCTL, KC_Z),        LT(_ONE, KC_X), KC_C,    KC_D,    KC_V,     MT(MOD_LALT|MOD_LCTL, KC_GRV),    KC_RBRC,                KC_K,    KC_H,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                                                   KC_ESC,         KC_LEFT, KC_ENT,  KC_LCMD,  LCTL(KC_A),                       MO(_ONE),               KC_SPC,  KC_UP,   KC_DOWN, KC_LALT,
                                                                                     KC_RIGHT, SCMD(KC_V),                       KC_TAB,                 KC_DOWN
    ),

    /*
     * Layer 1: Media/Navigation
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │     │   │   │   │   │   │SV │           │RST│   │   │   │   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │   │   │   │   │   │   │           │   │   │   │   │   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │   │   │   │   │   │   │           │MUT│PRV│NXT│PLY│   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │   │   │   │   │   │   │           │   │VDN│VUP│MUT│   │   │     │
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     *           │   │   │   │SV │C+E│           │TRN│   │   │   │   │
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │C+T│   │           │   │   │
     *                       └───┴───┘           └───┴───┘
     *
     * Key: SV=Space+Cmd+V macro, RST=Reset, MUT=Mute, PRV=Previous
     *      NXT=Next, PLY=Play/Pause, VDN=Vol Down, VUP=Vol Up
     *      C+E=Cmd+Enter, C+T=Cmd+Tab, TRN=Transparent (pass through)
     */
    [_ONE] = LAYOUT_split(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       KC_TRNS,           MACRO_SPACE_CMD_V,       KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       KC_TRNS,           KC_TRNS,                 KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       KC_TRNS,           KC_TRNS,                 KC_MUTE, KC_MPRV, KC_MNXT, KC_MPLY, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       KC_TRNS,           KC_TRNS,                 KC_TRNS, KC_VOLD, KC_VOLU, KC_MUTE, KC_TRNS, KC_TRNS, KC_TRNS,
                          KC_TRNS, KC_TRNS, KC_TRNS,       MACRO_SPACE_CMD_V, LCMD(KC_ENT),            KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                                           MACRO_CMD_TAB,     KC_TRNS,                 KC_TRNS, KC_TRNS
    )
};
