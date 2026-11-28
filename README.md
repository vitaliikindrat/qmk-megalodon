# Megalodon triple-knob macropad (DOIO KB16) — QMK

A QMK userspace: only the keymap lives here, built against a stock `~/qmk_firmware`.

![keymap](keymap-drawer/megalodon.svg)

- **HYPR** — the power-on layer, always (nothing is stored in EEPROM). Chords for the
  Hyprland setup in `nixos-config`.
- **OSU** — press the top-right knob. Stays on until that knob is held for half a second.
- **FN** — while the top-left knob is held down (a tap is "next window").

Keymap: `keyboards/doio/kb16/keymaps/vitalii/keymap.c`.
The drawing is hand-written in `keymap-drawer/megalodon.yaml`; change both together.

## Build, flash, draw

    export QMK_USERSPACE=$PWD
    cd ~/qmk_firmware
    # rev2 = APM32/STM32 board (USB device version 0.0.2), rev1 = ATmega32U4 (0.0.1)
    nix shell nixpkgs#qmk -c qmk compile -kb doio/kb16/rev2 -km vitalii
    nix shell nixpkgs#qmk -c qmk flash   -kb doio/kb16/rev2 -km vitalii

    nix shell nixpkgs#keymap-drawer -c keymap draw keymap-drawer/megalodon.yaml > keymap-drawer/megalodon.svg

No reset button is needed: the pad sits in its bootloader (1eaf:0003) for a moment on every
plug-in, so start `qmk flash` (it waits) and replug.

`stock-backup/stock.bin` (local only, not in git) is the factory VIA firmware, read out
before the first flash. To restore it:

    nix shell nixpkgs#dfu-util -c dfu-util -w -d 1eaf:0003 -a 2 -D stock-backup/stock.bin -R

Other ways in: FN + top-left key, or hold the top-left key while plugging in.
