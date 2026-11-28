// Megalodon triple-knob macropad (DOIO KB16), for a Hyprland desktop + osu!
// SPDX-License-Identifier: GPL-2.0-or-later
//
// HYPR is the layer the pad powers up on, every time: nothing is saved to EEPROM,
// so a replug or reconnect always lands on the desktop layer.
// OSU is a dedicated layer you switch to and stay on (press the right small knob);
// leaving it takes a half-second hold of the same knob, so a bump mid-map does nothing.
//
// Rows are filled from the bottom up: the row nearest the hand holds what is pressed
// most, the far row what is pressed least.

#include QMK_KEYBOARD_H

enum layers { HYPR, OSU, FN };

enum custom_keycodes {
    OSU_ON = SAFE_RANGE, // HYPR: switch to the osu! layer
    OSU_OFF,             // OSU: hold to go back to HYPR
};

// Hyprland chords (modules/home-manager/hyprland/config/hyprland.lua in nixos-config)
#define WS(n)    G(KC_##n)        // Super+n: workspace n on this screen
#define H_TERM   G(KC_ENT)        // kitty
#define H_WEB    G(KC_B)          // Zen: focus, or start
#define H_FILES  G(KC_E)          // Dolphin
#define H_MIXER  S(G(KC_M))       // pavucontrol
#define H_CLOSE  G(KC_Q)          // close window
#define H_MAX    G(KC_F)          // maximize
#define H_FULL   S(G(KC_F))       // fullscreen
#define H_FLOAT  G(KC_V)          // float
#define H_OVERV  G(KC_W)          // overview
#define H_SHOT   S(G(KC_S))       // screenshot a region
#define H_HELIX  G(KC_U)          // Helix scratchpad
#define H_TOOLS  G(KC_T)          // tools scratchpad
#define H_NOTIF  G(KC_N)          // notifications
#define H_CLIP   S(G(KC_V))       // clipboard history
#define H_ZEN    G(KC_S)          // zen (empty workspace)
#define H_CHEAT  G(KC_SLSH)       // cheatsheet
#define H_WNEXT  G(KC_TAB)        // next window on this workspace
#define H_NARROW C(G(KC_H))       // resize the focused window: split to the left
#define H_WIDEN  C(G(KC_L))       // resize the focused window: split to the right
#define H_WSPRV  C(A(KC_LEFT))    // previous workspace
#define H_WSNXT  C(A(KC_RGHT))    // next workspace
#define H_MVPRV  C(A(S(KC_LEFT))) // window to the previous workspace
#define H_MVNXT  C(A(S(KC_RGHT))) // window to the next workspace
#define H_VOLD1  A(KC_VOLD)       // volume down by 1%
#define H_VOLU1  A(KC_VOLU)       // volume up by 1%
// QMK has no mic-mute keycode; XKB maps F20 to XF86AudioMicMute, which Hyprland binds
#define H_MIC    KC_F20
// Left knob press: tap = next window, hold = FN. LT() only carries basic keycodes,
// so KC_0 is a placeholder that process_record_user swaps for Super+Tab.
#define WIN_FN   LT(FN, KC_0)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/*
       ┌────┬────┬────┬────┐   ┌────┐ ┌────┐
       │prev│play│next│mic │   │next│ │osu!│      knobs:  resize ← →   workspace ← →
       ├────┼────┼────┼────┤   │win │ │    │
       │clos│max │over│shot│   └────┘ └────┘
       ├────┼────┼────┼────┤    hold: FN
       │term│web │file│mixr│       ┌────┐
       ├────┼────┼────┼────┤       │mute│                 volume
       │ws 1│ws 2│ws 3│ws 4│       └────┘
       └────┴────┴────┴────┘
*/
    [HYPR] = LAYOUT(
        KC_MPRV, KC_MPLY, KC_MNXT, H_MIC,   WIN_FN,
        H_CLOSE, H_MAX,   H_OVERV, H_SHOT,  OSU_ON,
        H_TERM,  H_WEB,   H_FILES, H_MIXER, KC_MUTE,
        WS(1),   WS(2),   WS(3),   WS(4)
    ),
/*
       ┌────┬────┬────┬────┐   ┌────┐ ┌────┐
       │tab │spc │ F1 │ F2 │   │    │ │hold│      knobs:  offset − +   scroll
       ├────┼────┼────┼────┤   │    │ │exit│
       │esc │ `  │ ↑  │ent │   └────┘ └────┘
       ├────┼────┼────┼────┤
       │    │ ←  │ ↓  │ →  │       ┌────┐
       ├────┼────┼────┼────┤       │mute│                 volume
       │ Z  │ X  │    │    │       └────┘
       └────┴────┴────┴────┘
       ` = quick retry (hold), F1 = mods, F2 = random, tab = scoreboard,
       spc = skip intro. The keys around Z X are dead on purpose.
*/
    [OSU] = LAYOUT(
        KC_TAB,  KC_SPC,  KC_F1,   KC_F2,   XXXXXXX,
        KC_ESC,  KC_GRV,  KC_UP,   KC_ENT,  OSU_OFF,
        XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, KC_MUTE,
        KC_Z,    KC_X,    XXXXXXX, XXXXXXX
    ),
/*
       ┌────┬────┬────┬────┐   ┌────┐ ┌────┐
       │boot│    │    │    │   │(FN)│ │    │      knobs:  volume 1%    move window ← →
       ├────┼────┼────┼────┤   │    │ │    │
       │full│flt │zen │ ?  │   └────┘ └────┘
       ├────┼────┼────┼────┤
       │hx  │tool│noti│clip│       ┌────┐
       ├────┼────┼────┼────┤       │leds│                 led brightness
       │ws 5│ws 6│ws 7│ws 8│       └────┘
       └────┴────┴────┴────┘
*/
    [FN] = LAYOUT(
        QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, _______,
        H_FULL,  H_FLOAT, H_ZEN,   H_CHEAT, XXXXXXX,
        H_HELIX, H_TOOLS, H_NOTIF, H_CLIP,  RM_TOGG,
        WS(5),   WS(6),   WS(7),   WS(8)
    ),
};

// Knobs: top left, top right, big one
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [HYPR] = { ENCODER_CCW_CW(H_NARROW, H_WIDEN), ENCODER_CCW_CW(H_WSPRV, H_WSNXT), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [OSU]  = { ENCODER_CCW_CW(KC_MINS, KC_EQL),   ENCODER_CCW_CW(MS_WHLU, MS_WHLD), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [FN]   = { ENCODER_CCW_CW(H_VOLD1, H_VOLU1),  ENCODER_CCW_CW(H_MVPRV, H_MVNXT), ENCODER_CCW_CW(RM_VALD, RM_VALU) },
};

// ---- key handling --------------------------------------------------------------------

#define GRID 4 // the 4x4 block of lit keys; column 4 of the matrix is the knob presses

static uint16_t osu_exit_timer;
static bool     osu_exit_held;

// osu! lights: which keys are down, and when each was let go
static bool     key_held[GRID][GRID];
static bool     key_fading[GRID][GRID];
static uint16_t key_released[GRID][GRID];

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    uint8_t row = record->event.key.row, col = record->event.key.col;
    if (record->event.type == KEY_EVENT && row < GRID && col < GRID) {
        key_held[row][col] = record->event.pressed;
        if (!record->event.pressed) {
            key_fading[row][col]   = true;
            key_released[row][col] = timer_read();
        }
    }

    switch (keycode) {
        case WIN_FN:
            if (record->tap.count) { // a tap; the hold is LT's own FN
                if (record->event.pressed) {
                    tap_code16(H_WNEXT);
                }
                return false;
            }
            return true;
        case OSU_ON:
            if (record->event.pressed) {
                layer_move(OSU);
            }
            return false;
        case OSU_OFF:
            osu_exit_held  = record->event.pressed;
            osu_exit_timer = timer_read();
            return false;
    }
    return true;
}

void housekeeping_task_user(void) {
    if (osu_exit_held && timer_elapsed(osu_exit_timer) >= OSU_EXIT_HOLD_MS) {
        osu_exit_held = false;
        clear_keyboard();
        layer_move(HYPR);
    }
}

// ---- lights --------------------------------------------------------------------------

#ifdef RGB_MATRIX_ENABLE
typedef struct { uint8_t r, g, b; } color_t;

// Gruber Darker (kitty palette in nixos-config, plus the theme's brown), pushed towards
// full saturation: the pastel originals wash out to near-white on bare LEDs.
static const color_t gruber[] = {
    {255, 200,  20}, // yellow   #ffdd33
    {204, 110,  20}, // brown    #cc8c3c
    {244,  30,  40}, // red      #f43841
    {120,  90, 220}, // wisteria #9e95c7
    { 70, 110, 220}, // niagara  #96a6c8
    { 70, 170, 120}, // quartz   #95a99f
    { 90, 201,  20}, // green    #73c936
};
#define GRUBER_N   ARRAY_SIZE(gruber)
#define HYPR_STEP_MS 8000 // time from one palette colour to the next
#define OSU_FADE_MS  350  // afterglow of a released key

static const color_t OSU_HIT   = {255, 221,  51}; // a pressed key: gruber yellow
static const color_t OSU_ZX    = {255,  40, 120}; // Z X at rest (dimmed below)
static const color_t OSU_OTHER = {120,  90, 220}; // other bound keys at rest (dimmed below)

static color_t mix(color_t a, color_t b, uint8_t t) { // t = 0 → a, 255 → b
    return (color_t){
        a.r + ((int16_t)b.r - a.r) * t / 255,
        a.g + ((int16_t)b.g - a.g) * t / 255,
        a.b + ((int16_t)b.b - a.b) * t / 255,
    };
}

static void set_led(uint8_t led, color_t c, uint8_t scale) {
    rgb_matrix_set_color(led, (uint16_t)c.r * scale / 255, (uint16_t)c.g * scale / 255, (uint16_t)c.b * scale / 255);
}

bool rgb_matrix_indicators_user(void) {
    uint8_t  val   = rgb_matrix_get_val();
    uint8_t  layer = get_highest_layer(layer_state);
    uint32_t now   = timer_read32();

    for (uint8_t row = 0; row < GRID; row++) {
        for (uint8_t col = 0; col < GRID; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED) {
                continue;
            }
            if (layer == OSU) {
                // dim at rest, a flash of yellow on a press that fades after release
                uint16_t kc   = keymap_key_to_keycode(OSU, (keypos_t){.row = row, .col = col});
                color_t  rest = {0, 0, 0};
                if (kc == KC_Z || kc == KC_X) {
                    rest = mix(rest, OSU_ZX, 70);
                } else if (kc != XXXXXXX) {
                    rest = mix(rest, OSU_OTHER, 22);
                }
                uint8_t hit = 0;
                if (key_held[row][col]) {
                    hit = 255;
                } else if (key_fading[row][col]) {
                    uint16_t since = timer_elapsed(key_released[row][col]);
                    if (since < OSU_FADE_MS) {
                        hit = 255 - (uint32_t)since * 255 / OSU_FADE_MS;
                    } else {
                        key_fading[row][col] = false;
                    }
                }
                set_led(led, mix(rest, OSU_HIT, hit), val);
            } else if (layer == FN) {
                bool boot = keymap_key_to_keycode(FN, (keypos_t){.row = row, .col = col}) == QK_BOOT;
                set_led(led, boot ? gruber[2] : gruber[0], boot ? val : val / 3);
            } else {
                // HYPR: drift through the palette, the far corner a little ahead of the near one
                led_point_t p    = g_led_config.point[led];
                uint32_t    t    = now + (uint32_t)(p.x + 2 * p.y) * 8;
                uint32_t    pos  = t % (GRUBER_N * (uint32_t)HYPR_STEP_MS);
                uint8_t     from = pos / HYPR_STEP_MS;
                uint8_t     frac = (pos % HYPR_STEP_MS) * 255 / HYPR_STEP_MS;
                set_led(led, mix(gruber[from], gruber[(from + 1) % GRUBER_N], frac), val);
            }
        }
    }
    return false;
}
#endif

// ---- screen (128x32, one colour) -----------------------------------------------------

#ifdef OLED_ENABLE
static void title(const char *name) {
    oled_set_cursor(0, 0);
    oled_write_P(PSTR(" "), true);
    oled_write_P(name, true);
    oled_write_P(PSTR(" "), true);
    oled_advance_page(true);
}

bool oled_task_user(void) {
    switch (get_highest_layer(layer_state)) {
        case OSU:
            title(PSTR("osu!"));
            oled_write_ln_P(PSTR(""), false);
            oled_write_ln_P(PSTR("offset  scroll  vol"), false);
            oled_write_ln_P(osu_exit_held ? PSTR("leaving...") : PSTR("hold knob 2 to leave"), false);
            break;
        case FN:
            title(PSTR("FN"));
            oled_write_ln_P(PSTR(""), false);
            oled_write_ln_P(PSTR("vol 1%  move    leds"), false);
            oled_write_ln_P(PSTR("ws 5-8  top left boot"), false);
            break;
        default:
            title(PSTR("HYPR"));
            oled_write_ln_P(PSTR(""), false);
            oled_write_ln_P(PSTR("resize  ws      vol"), false);
            oled_write_ln_P(PSTR("next win  osu!  mute"), false);
            break;
    }
    return false;
}
#endif
