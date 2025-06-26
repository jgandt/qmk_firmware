// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// Layer definitions
enum layers {
    _COLEMAK = 0,
    _QWERTY,
    _SYMBOLS,
    _MEDIA_SYM,
    _LIGHTING
};

// Custom keycodes for macros
enum custom_keycodes {
    MACRO_QUOTE_PLUS_Y = SAFE_RANGE,
    MACRO_CTRL_A_BRACKET_B,
    MACRO_SPACE_CMD_V,
    MACRO_CMD_TAB,
    MACRO_CTRL_A_N_CMD_V_ENTER
};

// Tap Dance declarations
enum tap_dance_codes {
    TD_LAYER_4,
    TD_LAYER_2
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

// Tap Dance functions
void dance_layer_4_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        layer_on(_LIGHTING);
    } else if (state->count == 2) {
        layer_off(_LIGHTING);
        layer_on(_LIGHTING);
    }
}

void dance_layer_4_reset(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        layer_off(_LIGHTING);
    }
}

void dance_layer_2_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        layer_on(_SYMBOLS);
    } else if (state->count == 2) {
        layer_off(_SYMBOLS);
        layer_on(_SYMBOLS);
    }
}

void dance_layer_2_reset(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        layer_off(_SYMBOLS);
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_LAYER_4] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_layer_4_finished, dance_layer_4_reset),
    [TD_LAYER_2] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, dance_layer_2_finished, dance_layer_2_reset)
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * Layer 0: Colemak (based on Moonlander "Colmak" layer)
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │ =   │ 1 │ 2 │ 3 │ 4 │ 5 │M1 │           │M2 │ 6 │ 7 │ 8 │ 9 │ 0 │  -  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ TAB │ Q │ W │ F │ P │ B │BSP│           │TL2│ J │ L │ U │ Y │ ; │  \  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ BSP │ A │ R │ S │ T │ G │DEL│           │ M │ N │ E │ I │ O │ ' │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │LSFT │Z/C│X/3│C/2│ D │ V │GRV│           │ K │ H │,/2│./3│ / │RSFT│
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     *           │ESC│LFT│RGT│ENT│CMD│           │TL4│SPC│ ↑ │ ↓ │ALT│
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │TAB│CW │           │TAB│SPC│
     *                       └───┴───┘           └───┴───┘
     *
     * Key: M1=Macro1, M2=Macro2, TL2=Toggle Layer 2, TL4=Toggle Layer 4
     *      C=Ctrl, 2=Layer2, 3=Layer3, CW=CapsWord
     */
    [_COLEMAK] = LAYOUT_split(
        KC_EQL,         KC_1,                      KC_2,    KC_3,    KC_4,    KC_5,    MACRO_QUOTE_PLUS_Y,          MACRO_CTRL_A_BRACKET_B, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_TAB,         KC_Q,                      KC_W,    KC_F,    KC_P,    KC_B,    KC_BSPC,                     TD(TD_LAYER_2),         KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN, KC_BSLS,
        KC_BSPC,        KC_A,                      KC_R,    KC_S,    KC_T,    KC_G,    KC_DEL,                      KC_M,                   KC_N,    KC_E,    KC_I,    KC_O,    KC_QUOT,
        KC_LSFT,        MT(MOD_LCTL, KC_Z),        LT(_MEDIA_SYM, KC_X), LT(_SYMBOLS, KC_C), KC_D, KC_V, MT(MOD_LALT|MOD_LCTL, KC_GRV), KC_K, KC_H, LT(_SYMBOLS, KC_COMM), LT(_MEDIA_SYM, KC_DOT), KC_SLSH, KC_RSFT,
                                                   KC_ESC,  KC_LEFT, KC_RGHT, MT(MOD_LCTL, KC_A), KC_LCMD,     TD(TD_LAYER_4), KC_SPC,  KC_UP,   KC_DOWN, KC_LALT,
                                                                     KC_TAB,  CW_TOGG,                      KC_TAB,         KC_SPC
    ),

    /*
     * Layer 1: QWERTY (similar to Moonlander "Default" layer)
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │ =   │ 1 │ 2 │ 3 │ 4 │ 5 │LFT│           │   │ 6 │ 7 │ 8 │ 9 │ 0 │  -  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ DEL │ Q │ W │ E │ R │ T │   │           │   │ Y │ U │ I │ O │ P │  \  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ BSP │ A │ S │ D │ F │ G │   │           │   │ H │ J │ K │ L │ ; │  '  │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │LSFT │Z/C│   │C/2│ V │ B │   │           │   │ N │ M │   │   │ / │RSFT │
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     *           │CW │A+S│LFT│RGT│   │           │   │   │ ↑ │ ↓ │ [ │
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │   │   │           │   │   │
     *                       └───┴───┘           └───┴───┘
     */
    [_QWERTY] = LAYOUT_split(
        KC_EQL,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_LEFT,         KC_TRNS, KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS,
        KC_DEL,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_TRNS,         KC_TRNS, KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        KC_BSPC, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_TRNS,         KC_TRNS, KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT, MT(MOD_LCTL, KC_Z), KC_TRNS, LT(_SYMBOLS, KC_C), KC_V, KC_B, KC_TRNS, KC_TRNS, KC_N,    KC_M,    KC_TRNS, KC_TRNS, KC_SLSH, KC_RSFT,
                          CW_TOGG, MT(MOD_LALT|MOD_LSFT, KC_TRNS), KC_LEFT, KC_RGHT, KC_TRNS, KC_TRNS, KC_TRNS, KC_UP,   KC_DOWN, KC_LBRC,
                                            KC_TRNS, KC_TRNS,                  KC_TRNS, KC_TRNS
    ),

    /*
     * Layer 2: Symbols (based on Moonlander "Symbols" layer)
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │ ESC │F1 │F2 │F3 │F4 │F5 │TRN│           │TRN│F6 │F7 │F8 │F9 │F10│ F11 │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │   │   │   │   │   │TRN│           │TRN│ [ │ ] │   │ = │ ~ │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │ ALT │   │   │   │   │   │   │           │SV │C+E│C+T│   │   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │   │   │   │   │   │   │           │   │ - │ 5 │ 6 │ 7 │ 8 │     │
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     *           │   │   │   │SV │   │           │TRN│ _ │ 9 │   │ . │
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │   │TRN│           │   │ 0 │
     *                       └───┴───┘           └───┴───┘
     *
     * Key: TRN=Transparent, SV=Space+Cmd+V macro, C+E=Cmd+Enter, C+T=Cmd+Tab
     */
    [_SYMBOLS] = LAYOUT_split(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_TRNS,         KC_TRNS, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_LBRC, KC_RBRC, KC_TRNS, KC_EQL,  KC_TILD, KC_TRNS,
        KC_LALT, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         MACRO_SPACE_CMD_V, LCMD(KC_ENT), MACRO_CMD_TAB, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_MINS, KC_5,    KC_6,    KC_7,    KC_8,    KC_TRNS,
                          KC_TRNS, KC_TRNS, KC_TRNS, MACRO_SPACE_CMD_V, KC_TRNS, KC_TRNS, KC_UNDS, KC_9,    KC_TRNS, KC_DOT,
                                            KC_TRNS, KC_TRNS,                  KC_TRNS, KC_0
    ),

    /*
     * Layer 3: Media/Symbols (based on Moonlander "med/sym" layer)
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │     │TRN│   │TRN│TRN│TRN│TRN│           │TRN│ ^ │ & │ * │ ( │ ) │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │ ~ │ ! │ @ │ # │ $ │ % │           │   │   │   │   │   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │TRN│   │   │   │   │TRN│           │MUT│PRV│NXT│PLY│   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │TRN│TRN│TRN│TRN│TRN│TRN│           │TRN│TRN│VDN│VUP│MUT│   │     │
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     * │RST│TRN│   │   │   │   │MAC│           │   │TRN│TRN│TRN│TRN│
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │   │TRN│           │   │BAK│
     *                       └───┴───┘           └───┴───┘
     *
     * Key: RST=Reset, MAC=Macro (Ctrl+A,N,Cmd+V,Enter), MUT=Mute, PRV=Previous
     *      NXT=Next, PLY=Play/Pause, VDN=Vol Down, VUP=Vol Up, BAK=Browser Back
     */
    [_MEDIA_SYM] = LAYOUT_split(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_TRNS,
        KC_TRNS, KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_MUTE, KC_MPRV, KC_MNXT, KC_MPLY, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_TRNS, KC_VOLD, KC_VOLU, KC_MUTE, KC_TRNS, KC_TRNS,
                          QK_BOOT, KC_TRNS, KC_TRNS, KC_TRNS, MACRO_CTRL_A_N_CMD_V_ENTER, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                            KC_TRNS, KC_TRNS,                  KC_TRNS, KC_WBAK
    ),

    /*
     * Layer 4: Lighting/Mouse (based on Moonlander "lit/mous" layer)
     * ┌─────┬───┬───┬───┬───┬───┬───┐           ┌───┬───┬───┬───┬───┬───┬─────┐
     * │AUTG │   │   │   │   │   │   │           │   │   │   │   │   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │MUTG │   │   │M↑ │   │   │   │           │   │   │   │   │   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │MUMD │   │M← │M↓ │M→ │   │   │           │RGM│RVD│RVI│TLC│   │   │     │
     * ├─────┼───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┼─────┤
     * │     │   │   │   │   │   │   │           │   │   │   │   │   │   │     │
     * └─────┴───┼───┼───┼───┼───┼───┤           ├───┼───┼───┼───┼───┼───┴─────┘
     *           │   │   │   │MB1│MB2│           │RTG│RSL│RHD│RHI│   │
     *           └───┴───┴───┼───┼───┤           ├───┼───┴───┴───┴───┘
     *                       │   │   │           │   │   │
     *                       └───┴───┘           └───┴───┘
     *
     * Key: AUTG=Audio Toggle, MUTG=Music Toggle, MUMD=Music Mode
     *      M↑/↓/←/→=Mouse movement, MB1/2=Mouse buttons
     *      RGM=RGB Mode, RVD/RVI=RGB Value Down/Up, TLC=Toggle Layer Color
     *      RTG=RGB Toggle, RSL=RGB Solid, RHD/RHI=RGB Hue Down/Up
     */
    [_LIGHTING] = LAYOUT_split(
        AU_TOGG, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        MU_TOGG, KC_TRNS, KC_TRNS, KC_MS_U, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        MU_NEXT, KC_TRNS, KC_MS_L, KC_MS_D, KC_MS_R, KC_TRNS, KC_TRNS,         RGB_MOD, RGB_VAD, RGB_VAI, RGB_TOG, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                          KC_TRNS, KC_TRNS, KC_TRNS, KC_BTN1, KC_BTN2,          RGB_TOG, RGB_M_P, RGB_HUD, RGB_HUI, KC_TRNS,
                                            KC_TRNS, KC_TRNS,                  KC_TRNS, KC_TRNS
    )
};
