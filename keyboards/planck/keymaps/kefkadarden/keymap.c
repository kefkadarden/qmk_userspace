#include QMK_KEYBOARD_H

extern keymap_config_t keymap_config;

#define _QWERTY 0
#define _SYMNUM 1
#define _NAVFUN 2
#define _ADJUST 3

#define _______ KC_TRNS
#define XXXXXXX KC_NO

// Mod-Tap definitions
#define CTL_TAB  CTL_T(KC_TAB)   // Tap for Tab, hold for Ctrl
#define CTL_ENT  CTL_T(KC_ENT)   // Tap for Enter, hold for Ctrl
#define SFT_SCLN SFT_T(KC_SCLN)  // Tap for ;:, hold for Shift
#define SFT_MINS SFT_T(KC_MINS)  // Tap for -_, hold for Shift
#define GUI_LBRC GUI_T(KC_LBRC)  // Tap for [, hold for GUI
#define GUI_RBRC GUI_T(KC_RBRC)  // Tap for ], hold for GUI

// Layer-Tap definitions
#define NAV_ESC  LT(_NAVFUN, KC_ESC)
#define NAV_BSPC LT(_NAVFUN, KC_BSPC)
#define SYM_GRV  LT(_SYMNUM, KC_GRV)
#define SYM_EQL  LT(_SYMNUM, KC_EQL)

// Linux Compose key note:
// KC_MENU generates `SunProps` (138). Map it in X11 with:
// xmodmap -e 'keycode 138 = Multi_key'

typedef enum {
  TD_NONE,
  TD_SINGLE_TAP,
  TD_SINGLE_HOLD,
  TD_DOUBLE_TAP
} td_state_t;

static td_state_t td_state;

td_state_t cur_dance(tap_dance_state_t *state) {
  if (state->count == 1) {
    if (!state->pressed) return TD_SINGLE_TAP;
    else return TD_SINGLE_HOLD;
  } else if (state->count == 2) {
    return TD_DOUBLE_TAP;
  }

  return TD_NONE;
}

//Left Bracket: Tap = {, Double-Tap = [, Hold = Left GUI
void lbrc_finished(tap_dance_state_t *state, void *user_data) {
  td_state = cur_dance(state);
  switch (td_state) {
    case TD_SINGLE_TAP: register_code16(KC_LCBR); break;
    case TD_SINGLE_HOLD: register_code(KC_LGUI); break;
    case TD_DOUBLE_TAP: register_code(KC_LBRC); break;
    default: break;
  }
}

void lbrc_reset(tap_dance_state_t *state, void *user_data) {
  switch (td_state) {
    case TD_SINGLE_TAP: unregister_code16(KC_LCBR); break;
    case TD_SINGLE_HOLD: unregister_code(KC_LGUI); break;
    case TD_DOUBLE_TAP: unregister_code(KC_LBRC); break;
    default: break;
  }

  td_state = TD_NONE;
}

//Right Bracket: Tap = }, Double-Tap = ], Hold = Right GUI
void rbrc_finished(tap_dance_state_t *state, void *user_data) {
  td_state = cur_dance(state);
  switch (td_state) {
    case TD_SINGLE_TAP: register_code16(KC_RCBR); break;
    case TD_SINGLE_HOLD: register_code(KC_RGUI); break;
    case TD_DOUBLE_TAP: register_code(KC_RBRC); break;
    default: break;
  }
}

void rbrc_reset(tap_dance_state_t *state, void *user_data) {
  switch(td_state) {
    case TD_SINGLE_TAP: unregister_code16(KC_RCBR); break;
    case TD_SINGLE_HOLD: unregister_code(KC_RGUI); break;
    case TD_DOUBLE_TAP: unregister_code(KC_RBRC); break;
    default: break;
  }

  td_state = TD_NONE;
}

enum {
  TD_LBRC,
  TD_RBRC
};

tap_dance_action_t tap_dance_actions[] = {
  [TD_LBRC] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, lbrc_finished, lbrc_reset),
  [TD_RBRC] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, rbrc_finished, rbrc_reset),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Qwerty (_QWERTY)
 * ,---------------------------------------------------------------------------------------------.
 * | Nav Esc|   Q  |   W   |   E   |   R   |   T  |   Y  |   U   |   I   |   O   |   P  | Nav Bsp|
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * | Ctl Tab|   A  |   S   |   D   |   F   |   G  |   H  |   J   |   K   |   L   |  '"  | Ctl Ent|
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * | Sft ;: |   Z  |   X   |   C   |   V   |   B  |   N  |   M   |  ,<   |  .>   |  /?  | Sft -_ |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * | Sym `  | Menu |   :   |GUI [{ |Alt (  |    Space    |Alt )  |GUI ]} |   +   |TG Sym| Sym =  |
 * `---------------------------------------------------------------------------------------------'
 */
[_QWERTY] = LAYOUT_planck_grid(
    NAV_ESC,  KC_Q,    KC_W,    KC_E,     KC_R,    KC_T,   KC_Y,   KC_U,    KC_I,     KC_O,       KC_P,        NAV_BSPC,
    CTL_TAB,  KC_A,    KC_S,    KC_D,     KC_F,    KC_G,   KC_H,   KC_J,    KC_K,     KC_L,       KC_QUOT,     CTL_ENT,
    SFT_SCLN, KC_Z,    KC_X,    KC_C,     KC_V,    KC_B,   KC_N,   KC_M,    KC_COMM,  KC_DOT,     KC_SLSH,     SFT_MINS,
    SYM_GRV,  KC_MENU, KC_COLN, TD(TD_LBRC), SC_LAPO, KC_SPC, KC_SPC, SC_RAPC, TD(TD_RBRC), KC_KP_PLUS, TG(_SYMNUM), SYM_EQL
),

/* SymNum (_SYMNUM): Symbols & Numpad
 * ,---------------------------------------------------------------------------------------------.
 * |   ~    |  !   |   @   |   #   |   $   |  %   |  ^   |   7   |   8   |   9   |   0  |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        |  &   |   \   |       |   |   |  {   |  }   |   4   |   5   |   6   |   *  |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        |  (   |   )   |       |   |   |  <   |  >   |   1   |   2   |   3   |   /  |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        |      |       |       |  Adj  |             |       |   .   |   +   |      |        |
 * `---------------------------------------------------------------------------------------------'
 */
[_SYMNUM] = LAYOUT_planck_grid(
    KC_TILD, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,      KC_PERC, KC_CIRC, KC_7,    KC_8,    KC_9,    KC_0,    _______,
    _______, KC_AMPR, KC_BSLS, _______, KC_PIPE,     KC_LCBR, KC_RCBR, KC_4,    KC_5,    KC_6,    KC_ASTR, _______,
    _______, KC_LPRN, KC_RPRN, _______, KC_PIPE,     KC_LT,   KC_GT,   KC_1,    KC_2,    KC_3,    KC_SLSH, _______,
    _______, _______, _______, _______, MO(_ADJUST), _______, _______, _______, KC_DOT,  KC_PLUS, _______, _______
),

/* NavFun (_NAVFUN): Navigation, Media & Function Keys
 * ,---------------------------------------------------------------------------------------------.
 * |        | PgUp | Home  |   ↑   |  End  |      | Ins  |  F7   |  F8   |  F9   | Home |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        | PgDn |   ←   |   ↓   |   →   |      | Del  |  F4   |  F5   |  F6   | PgUp |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        | Vol+ | Mute  |       |       |      |      |  F1   |  F2   |  F3   | PgDn |   ↑    |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        | Vol- |       |       |       |             |  F10  |  F11  |  F12  | End  |   ↓    |
 * `---------------------------------------------------------------------------------------------'
 */
[_NAVFUN] = LAYOUT_planck_grid(
    _______, KC_PGUP, KC_HOME, KC_UP,   KC_END,  _______, KC_INS,  KC_F7,   KC_F8,   KC_F9,   KC_HOME, _______,
    _______, KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, _______, KC_DEL,  KC_F4,   KC_F5,   KC_F6,   KC_PGUP, _______,
    _______, KC_VOLU, KC_MUTE, _______, _______, _______, _______, KC_F1,   KC_F2,   KC_F3,   KC_PGDN, KC_UP,
    _______, KC_VOLD, _______, _______, _______, _______, _______, KC_F10,  KC_F11,  KC_F12,  KC_END,  KC_DOWN
),

/* Adjust (_ADJUST): RGB, Audio, MIDI & Bootloader
 * ,---------------------------------------------------------------------------------------------.
 * |        | Boot |       |       |       |      |      |       |       |       |      |  Del   |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        |RGBTog|RGBMod |Aud On |AudOff |AGNorm|AGSwap|Qwerty |       |       |      |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        |RGBBr+|RGBBr- |Mus On |MusOff |MIDOn |MIDOff|       |       |       |      |        |
 * |--------+------+-------+-------+-------+------+------+-------+-------+-------+------+--------|
 * |        |      |       |       |       |             |       |       |       |      |        |
 * `---------------------------------------------------------------------------------------------'
 */
[_ADJUST] = LAYOUT_planck_grid(
    _______, QK_BOOT, _______, _______, _______, _______, _______, _______,     _______, _______, _______, KC_DEL,
    _______, RM_TOGG, RM_NEXT, AU_ON,   AU_OFF,  AG_NORM, AG_SWAP, DF(_QWERTY), _______, _______, _______, _______,
    _______, RM_VALU, RM_VALD, MU_ON,   MU_OFF,  MI_ON,   MI_OFF,  _______,     _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______
),

};

