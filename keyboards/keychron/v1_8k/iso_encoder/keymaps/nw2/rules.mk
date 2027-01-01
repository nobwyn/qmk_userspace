# Send normal keys and the Globe key (a consumer usage) through the same USB endpoint. Reported to be
# required for macOS to treat Globe as a held modifier (Globe+E, Globe+F, ...).
KEYBOARD_SHARED_EP = yes

# Knob: see encoder_map in keymap.c.
ENCODER_MAP_ENABLE = yes

# Ignore the Mac/Win switch on the back: Fn+W / Fn+M select the mode. Keychron's handler would
# otherwise switch to its stock layers (0 and 2), and 2 is the Fn layer here.
DIP_SWITCH_ENABLE = no
