// Copyright 2027 Nobwyn
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// Space in Mac mode is LT(_GLB, KC_SPC): tap = space, hold = Globe.
// Default tap-hold mode (no PERMISSIVE_HOLD): a key tapped while Space is down counts as Globe+key
// only once Space has been held past TAPPING_TERM, so fast typing never fires Globe shortcuts.
#define TAPPING_TERM 200
// Flow Tap: Space pressed within this time after a letter is always a plain space (no Globe).
#define FLOW_TAP_TERM 150
