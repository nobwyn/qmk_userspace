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
    _GLB, // Globe layer: macOS Globe key held (hold Space, Mac mode only)
};

// Space in Mac mode: tap = space, hold = Globe (timing in config.h).
#define SPC_GLB LT(_GLB, KC_SPC)

// Fn+F3..F6 keys that do the MacBook action, translated to the active mode (see process_record_user).
enum custom_keycodes {
    OS_MCTL = SAFE_RANGE, // Mission Control       | Win: Task View (Win+Tab)
    OS_SRCH,              // Spotlight (Cmd+Space) | Win: Search (Win+S)
    OS_DICT,              // Dictation             | Win: Voice typing (Win+H)
    OS_DND,               // Do Not Disturb        | Win: Notification centre (Win+N)
};

// clang-format off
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
   * Space: tap = space, hold = Globe (see _GLB). In Windows mode it is a plain space.
   */
[_MAC] = LAYOUT(
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  KC_LCTL,  KC_LALT,  KC_LGUI,                      SPC_GLB,                                KC_RGUI,  _______,  KC_RALT,  _______,  _______,  _______,  _______,  _______),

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
   *
   * RGB indicators (see rgb_matrix_indicators_advanced_user; only while RGB lighting is on).
   * They use the current RGB color (Fn+S/X, Fn+D/C):
   *   Fn key lit at full brightness = Fn layer active (held, or one-shot armed by tapping Caps).
   *   Caps key blinks slowly = Caps Lock on.
   *   W or M blinks for a second when the OS mode is selected, and at power-up.
   */
[_FL] = LAYOUT(
  _______,  KC_BRID,  KC_BRIU,  OS_MCTL,  OS_SRCH,  OS_DICT,  OS_DND,   KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  _______,  _______,  _______,  _______,  QK_BOOT,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_NUM,   _______,  _______,  _______,
  RM_TOGG,  _______,  PDF(_WIN),_______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  KC_CAPS,  RM_NEXT,  RM_HUEU,  RM_SATU,  RM_VALU,  RM_SPDU,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
  _______,  _______,  RM_PREV,  RM_HUED,  RM_SATD,  RM_VALD,  RM_SPDD,  _______,  PDF(_MAC),_______,  _______,  _______,  _______,  KC_PGUP,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  KC_HOME,  KC_PGDN,  KC_END,   _______,  _______),

  /* _GLB: Globe layer (hold Space in Mac mode).
   * While it is on, the real macOS Globe key is held down (see layer_state_set_user), so transparent
   * keys give the native shortcuts: Globe+E emoji, Globe+F full screen, Globe+H desktop, etc.
   * Backspace = forward Delete, as on an Apple keyboard.
   * Arrows stay plain arrows, for window tiling (Globe+Ctrl+arrows). Home/End/Page Up/Down: use Fn.
   */
[_GLB] = LAYOUT(
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_DEL,   _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,  _______,
  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
  _______,  _______,  _______,                      _______,                                _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______)
};
// clang-format on

static bool is_mac_mode(void) {
    return get_highest_layer(default_layer_state) == _MAC;
}

// Holds the macOS Globe key for as long as the _GLB layer is on. QMK has no keycode for it, so the
// HID usage is sent directly. Needs KEYBOARD_SHARED_EP (rules.mk) to combine with other keys.
layer_state_t layer_state_set_user(layer_state_t state) {
    static bool globe_held = false;
    const bool  globe      = layer_state_cmp(state, _GLB);
    if (globe != globe_held) {
        globe_held = globe;
        host_consumer_send(globe ? AC_NEXT_KEYBOARD_LAYOUT_SELECT : 0);
    }
    return state;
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

// ---------------------------------------------------------------------------------------------
// RGB indicators
// ---------------------------------------------------------------------------------------------

#define INDICATOR_MIN_VAL 96     // indicators stay visible even when the backlight is dimmed
#define MODE_FLASH_MS 1200       // how long W/M blinks after an OS mode change
#define BLINK_FAST_MS 200        // on/off time of one blink: OS mode change
#define BLINK_SLOW_MS 600        // same, for Caps Lock

static uint8_t  caps_led       = NO_LED; // LED indices, found at startup from the _WIN layer
static uint8_t  fn_led         = NO_LED;
static uint8_t  win_led        = NO_LED;
static uint8_t  mac_led        = NO_LED;
static uint8_t  mode_flash_led = NO_LED; // W or M while it is blinking
static uint16_t mode_flash_timer;

// LED under the key that has `keycode` on `layer`, so no LED index is hardcoded.
static uint8_t find_led(uint8_t layer, uint16_t keycode) {
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if (keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col}) == keycode) {
                return g_led_config.matrix_co[row][col];
            }
        }
    }
    return NO_LED;
}

void keyboard_post_init_user(void) {
    caps_led = find_led(_WIN, OSL(_FL));
    fn_led   = find_led(_WIN, MO(_FL));
    win_led  = find_led(_WIN, KC_W);
    mac_led  = find_led(_WIN, KC_M);
    // The default layer was restored from EEPROM before this ran, so start the power-up blink here.
    mode_flash_led   = is_mac_mode() ? mac_led : win_led;
    mode_flash_timer = timer_read();
}

// Called whenever the base layer changes (Fn+W / Fn+M).
layer_state_t default_layer_state_set_user(layer_state_t state) {
    mode_flash_led   = get_highest_layer(state) == _MAC ? mac_led : win_led;
    mode_flash_timer = timer_read();
    return state;
}

// Lights an LED in the current RGB color, at brightness `val`.
static void set_indicator(uint8_t led, uint8_t led_min, uint8_t led_max, uint8_t val) {
    if (led == NO_LED || led < led_min || led >= led_max) {
        return;
    }
    hsv_t hsv = rgb_matrix_get_hsv();
    hsv.v     = MIN(val, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    rgb_t rgb = hsv_to_rgb(hsv);
    rgb_matrix_set_color(led, rgb.r, rgb.g, rgb.b);
}

// Blinks an LED between the current RGB color and off. `elapsed` is the time since the blink started.
static void blink_indicator(uint8_t led, uint8_t led_min, uint8_t led_max, uint32_t elapsed, uint16_t period) {
    const bool on = (elapsed / period) % 2 == 0;
    set_indicator(led, led_min, led_max, on ? MAX(rgb_matrix_get_val(), INDICATOR_MIN_VAL) : 0);
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // Fn key: lit while the Fn layer is active (held, or one-shot armed by tapping Caps).
    if (layer_state_is(_FL)) {
        set_indicator(fn_led, led_min, led_max, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    }

    // Caps key: blinks while Caps Lock is on.
    if (host_keyboard_led_state().caps_lock) {
        blink_indicator(caps_led, led_min, led_max, timer_read32(), BLINK_SLOW_MS);
    }

    // W / M blink after an OS mode change.
    if (mode_flash_led != NO_LED) {
        uint16_t elapsed = timer_elapsed(mode_flash_timer);
        if (elapsed >= MODE_FLASH_MS) {
            mode_flash_led = NO_LED;
        } else {
            blink_indicator(mode_flash_led, led_min, led_max, elapsed, BLINK_FAST_MS);
        }
    }
    return false;
}
