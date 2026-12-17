/* Copyright 2021 Glorious, LLC <salman@pcgamingrace.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

// Layers. _WIN and _MAC are base (default) layers: exactly one is active at a time,
// selected with Fn+W / Fn+M and stored in EEPROM, so the choice survives unplugging.
// _FL sits above both, so it works the same way in either mode.
enum layers {
    _WIN, // Windows / Linux base layer
    _MAC, // macOS base layer: only the keys that differ from _WIN
    _FL,  // Function layer, shared by both
};

// Fn+F3..F6 keys that do the MacBook action, translated to the active mode (see process_record_user).
enum custom_keycodes {
    OS_MCTL = SAFE_RANGE, // Mission Control       | Win: Task View (Win+Tab)
    OS_SRCH,              // Spotlight (Cmd+Space) | Win: Search (Win+S)
    OS_DICT,              // Dictation             | Win: Voice typing (Win+H)
    OS_DND,               // Do Not Disturb        | Win: Notification centre (Win+N)
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  /* _WIN: Windows / Linux base layer
   */
[_WIN] = LAYOUT(
  KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_DEL,   KC_HOME,  KC_END,   KC_PSCR,  KC_NO,
  KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_INS,   KC_PSLS,  KC_PAST,  KC_PMNS,
  KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_ENT,   KC_P7,    KC_P8,    KC_P9,    KC_PPLS,
  OSL(_FL), KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_NUHS,            KC_P4,    KC_P5,    KC_P6,
  KC_LSFT,  KC_NUBS,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,  KC_UP,    KC_P1,    KC_P2,    KC_P3,    KC_PENT,
  KC_LCTL,  KC_LGUI,  KC_LALT,                      KC_SPC,                                 KC_RALT,  MO(_FL),  KC_RCTL,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_P0,    KC_PDOT),

  /* _MAC: macOS base layer
   * Transparent keys (_______) fall back to _WIN, so only the differences are listed.
   * Bottom row follows the Mac order: Control, Option, Command | Command, Fn, Option.
   */
[_MAC] = LAYOUT(
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  KC_LCTL,  KC_LALT,  KC_LGUI,                      _______,                                KC_RGUI,  _______,  KC_RALT,  _______,  _______,  _______,  _______,  _______),

  /* _FL: Function layer (hold Fn). Shared by _WIN and _MAC.
   * Fn+W = Windows/Linux mode, Fn+M = Mac mode (saved in EEPROM).
   * Fn + last key of the top row (right of Print Screen) = QK_BOOT (bootloader, for flashing).
   * Caps Lock key = one-shot Fn: tap it, and the next key uses this layer (e.g. Caps, Up = Page Up).
   * Holding it works like Fn. Real Caps Lock: tap it twice, or Fn+Caps.
   * F-row follows the MacBook Pro: F1/F2 brightness, F3 Mission Control, F4 Spotlight,
   * F5 Dictation, F6 Do Not Disturb, F7-F9 prev/play/next, F10-F12 mute/vol-/vol+.
   * RGB lighting: Fn+Tab on/off; increase on the A row, decrease right below on the Z row:
   *   A/Z effect next/prev, S/X hue, D/C saturation, F/V brightness, G/B speed.
   * Arrows: Fn+Up/Down = Page Up/Down, Fn+Left/Right = Home/End.
   */
[_FL] = LAYOUT(
  _______,  KC_BRID,  KC_BRIU,  OS_MCTL,  OS_SRCH,  OS_DICT,  OS_DND,   KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  _______,  _______,  _______,  QK_BOOT,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_NUM,   _______,  _______,  _______,
  RM_TOGG,  _______,  PDF(_WIN),_______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  KC_CAPS,  RM_NEXT,  RM_HUEU,  RM_SATU,  RM_VALU,  RM_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
  _______,  _______,  RM_PREV,  RM_HUED,  RM_SATD,  RM_VALD,  RM_SPDD,  _______,  PDF(_MAC),_______,  _______,  _______,  _______,  KC_PGUP,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  KC_HOME,  KC_PGDN,  KC_END,   _______,  _______)
};

static bool is_mac_mode(void) {
    return get_highest_layer(default_layer_state) == _MAC;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }
    const bool mac = is_mac_mode();
    switch (keycode) {
        case OS_MCTL:
            tap_code16(mac ? KC_MCTL : LGUI(KC_TAB));
            return false;
        case OS_SRCH:
            tap_code16(mac ? LGUI(KC_SPC) : LGUI(KC_S));
            return false;
        case OS_DICT:
            if (mac) {
                // macOS: System Settings > Keyboard > Dictation > Shortcut = "Press Control Key Twice".
                tap_code_delay(KC_LCTL, 20);
                wait_ms(30);
                tap_code_delay(KC_LCTL, 20);
            } else {
                tap_code16(LGUI(KC_H));
            }
            return false;
        case OS_DND:
            // macOS has no default shortcut for this: bind F18 in System Settings > Keyboard >
            // Keyboard Shortcuts > Mission Control > "Turn Do Not Disturb On/Off".
            tap_code16(mac ? KC_F18 : LGUI(KC_N));
            return false;
    }
    return true;
}
