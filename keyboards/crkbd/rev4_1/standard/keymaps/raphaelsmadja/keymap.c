/* SPDX-License-Identifier: GPL-2.0-or-later */
#include QMK_KEYBOARD_H

// Home row mods via combo instead of tap-hold: holding the layer-1/layer-2
// thumb key (TLM/TRM) together with a home row letter registers a modifier
// for as long as both stay held, so there is no tap/hold timing to fight.
// Mirrored finger-for-finger across both halves (pinky->index: Alt, Ctrl,
// Cmd, Shift) so either hand can reach any of the 4 mods.
//
// Shift+Cmd and Shift+Opt are added as 3-key combos on the Shift finger (F/J)
// plus the Cmd/Alt finger, needed for e.g. Shift+Cmd+Arrow / Shift+Opt+Arrow:
// arrows only live on the opposite hand's layer 2 (held via TRM), so a
// same-hand Cmd/Alt combo can't be held at the same time as that arrow-layer
// hold - stacking both mods into one combo on the Shift hand is the only way
// to reach them. QMK resolves the overlap with the single-mod combos
// automatically (the longest fully-pressed combo wins), and a combo's output
// keycode can itself carry a mod (e.g. LSFT(KC_LGUI)), which registers both
// mod bits for as long as the combo is held - no extra code needed for that.
//
// Hyper (Ctrl+Shift+Opt+Cmd) sits on the index finger's inner column (G/H),
// next to the Shift finger, the same way on both halves.
enum combos {
    COMBO_ALT_L,
    COMBO_CTL_L,
    COMBO_CMD_L,
    COMBO_SFT_L,
    COMBO_SFT_CMD_L,
    COMBO_SFT_ALT_L,
    COMBO_HYPR_L,
    COMBO_ALT_R,
    COMBO_CTL_R,
    COMBO_CMD_R,
    COMBO_SFT_R,
    COMBO_SFT_CMD_R,
    COMBO_SFT_ALT_R,
    COMBO_HYPR_R,
    COMBO_ENTER,
    COMBO_ESC,
    COMBO_BOOT,
    COMBO_QUOTE,
    COMBO_ENTER_JK,
    COMBO_TAB,
    COMBO_MOUSE,
};

const uint16_t PROGMEM combo_alt_l[]     = {MO(1), KC_A, COMBO_END};
const uint16_t PROGMEM combo_ctl_l[]     = {MO(1), KC_S, COMBO_END};
const uint16_t PROGMEM combo_cmd_l[]     = {MO(1), KC_D, COMBO_END};
const uint16_t PROGMEM combo_sft_l[]     = {MO(1), KC_F, COMBO_END};
const uint16_t PROGMEM combo_sft_cmd_l[] = {MO(1), KC_F, KC_D, COMBO_END};
const uint16_t PROGMEM combo_sft_alt_l[] = {MO(1), KC_F, KC_A, COMBO_END};
const uint16_t PROGMEM combo_hypr_l[]    = {MO(1), KC_G, COMBO_END};
const uint16_t PROGMEM combo_alt_r[]     = {LT(2, KC_SPC), KC_SCLN, COMBO_END};
const uint16_t PROGMEM combo_ctl_r[]     = {LT(2, KC_SPC), KC_L, COMBO_END};
const uint16_t PROGMEM combo_cmd_r[]     = {LT(2, KC_SPC), KC_K, COMBO_END};
const uint16_t PROGMEM combo_sft_r[]     = {LT(2, KC_SPC), KC_J, COMBO_END};
const uint16_t PROGMEM combo_sft_cmd_r[] = {LT(2, KC_SPC), KC_J, KC_K, COMBO_END};
const uint16_t PROGMEM combo_sft_alt_r[] = {LT(2, KC_SPC), KC_J, KC_SCLN, COMBO_END};
const uint16_t PROGMEM combo_hypr_r[]    = {LT(2, KC_SPC), KC_H, COMBO_END};
// Enter and Escape live on combos since PRU is being physically removed.
// Declared after the mod combos so process_combo_event() ignores them.
const uint16_t PROGMEM combo_enter[]     = {MO(1), KC_B, COMBO_END};
const uint16_t PROGMEM combo_esc[]       = {LT(2, KC_SPC), KC_P, COMBO_END};
// Bootloader: TLM (layer 1 held) + Q+W+E, left half only, so it stays
// reachable even when the right half is unresponsive.
const uint16_t PROGMEM combo_boot[]      = {MO(1), KC_Q, KC_W, KC_E, COMBO_END};
// Apostrophe on `,` + `.` (two adjacent fingers, same row) since PRM is being
// physically removed.
const uint16_t PROGMEM combo_quote[]     = {KC_COMM, KC_DOT, COMBO_END};
// Enter also on J+K (two adjacent right-hand fingers on the home row), trial
// replacement for the TLM+B stretch; TLM+B is kept as a fallback. Declared
// after the TRM+J+K mod combos so those win when TRM is held.
const uint16_t PROGMEM combo_enter_jk[]  = {KC_J, KC_K, COMBO_END};
const uint16_t PROGMEM combo_tab[]       = {KC_Q, KC_W, COMBO_END};
const uint16_t PROGMEM combo_mouse[]     = {MO(1), KC_Z, COMBO_END};
combo_t key_combos[] = {
    [COMBO_ALT_L]     = COMBO(combo_alt_l, KC_LALT),
    [COMBO_CTL_L]     = COMBO(combo_ctl_l, KC_LCTL),
    [COMBO_CMD_L]     = COMBO(combo_cmd_l, KC_LGUI),
    [COMBO_SFT_L]     = COMBO(combo_sft_l, KC_LSFT),
    [COMBO_SFT_CMD_L] = COMBO(combo_sft_cmd_l, LSFT(KC_LGUI)),
    [COMBO_SFT_ALT_L] = COMBO(combo_sft_alt_l, LSFT(KC_LALT)),
    [COMBO_HYPR_L]    = COMBO(combo_hypr_l, LCTL(LSFT(LALT(KC_LGUI)))),
    [COMBO_ALT_R]     = COMBO(combo_alt_r, KC_LALT),
    [COMBO_CTL_R]     = COMBO(combo_ctl_r, KC_LCTL),
    [COMBO_CMD_R]     = COMBO(combo_cmd_r, KC_LGUI),
    [COMBO_SFT_R]     = COMBO(combo_sft_r, KC_LSFT),
    [COMBO_SFT_CMD_R] = COMBO(combo_sft_cmd_r, LSFT(KC_LGUI)),
    [COMBO_SFT_ALT_R] = COMBO(combo_sft_alt_r, LSFT(KC_LALT)),
    [COMBO_HYPR_R]    = COMBO(combo_hypr_r, LCTL(LSFT(LALT(KC_LGUI)))),
    [COMBO_ENTER]     = COMBO(combo_enter, KC_ENT),
    [COMBO_ESC]       = COMBO(combo_esc, KC_ESC),
    [COMBO_BOOT]      = COMBO(combo_boot, QK_BOOT),
    [COMBO_QUOTE]     = COMBO(combo_quote, KC_QUOT),
    [COMBO_ENTER_JK]  = COMBO(combo_enter_jk, KC_ENT),
    [COMBO_TAB]       = COMBO(combo_tab, KC_TAB),
    [COMBO_MOUSE]     = COMBO(combo_mouse, MO(4)),
};

// Shift + ` types `?` (the tilde lives on layer 1 X, and / moved to the layer 1
// calculator). Shift comes from the TLM/TRM combos, which are real modifiers.
const key_override_t question_override = ko_make_basic(MOD_MASK_SHIFT, KC_GRV, KC_QUES);
const key_override_t *key_overrides[]  = {&question_override, NULL};

// A combo-mod must only apply to a key typed with the OPPOSITE hand from the
// one holding the combo (e.g. left-hand TLM+F for Shift only modifies a key
// typed with the right hand) - otherwise it types unmodified. This mirrors
// "chordal hold" and isn't something the combo feature enforces on its own.
static uint16_t active_combo_mod  = KC_NO;
static bool     active_combo_left = false;
// Only one same-hand keystroke is tracked at a time; holding several
// same-hand keys during a combo hold is an edge case this doesn't cover.
static uint16_t suppressed_keycode = KC_NO;

void process_combo_event(uint16_t combo_index, bool pressed) {
    if (combo_index > COMBO_HYPR_R) {
        return;
    }
    if (pressed) {
        active_combo_mod  = key_combos[combo_index].keycode;
        active_combo_left = combo_index <= COMBO_HYPR_L;
    } else {
        active_combo_mod = KC_NO;
    }
}

// crkbd rev4_1 is a direct-pin split matrix with 4 rows per half (see
// matrix_pins in info.json): rows 0-3 are the left half, rows 4-7 the right.
#define KEY_IS_LEFT_HAND(record) ((record)->event.key.row < (MATRIX_ROWS / 2))

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
	[0] = LAYOUT(
		KC_NO, KC_Q, KC_W, KC_E, KC_R, KC_T,                          KC_Y, KC_U, KC_I, KC_O, KC_P, KC_NO,
		KC_NO, KC_A, KC_S, KC_D, KC_F, KC_G,                          KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT,
		KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B,                                KC_N, KC_M, KC_COMM, KC_DOT, KC_GRV, KC_RSFT,
		KC_NO, MO(1), KC_NO,                                                  KC_NO, LT(2, KC_SPC), KC_BSPC
	),
	[1] = LAYOUT(
#ifdef LAYER1_LEGACY_NUMBERS
		// Ancienne disposition : chiffres sur 2 lignes (1-5 home row, 6-0 bas),
		// symboles @ # $ en haut sur W/E/R. Activer avec
		// `#define LAYER1_LEGACY_NUMBERS` (ex. dans config.h) pour revenir en arrière.
		KC_NO, LSFT(KC_1), LSFT(KC_2), LSFT(KC_3), LSFT(KC_4), LSFT(KC_5),   LSFT(KC_6), LSFT(KC_7), LSFT(KC_8), LSFT(KC_9), LSFT(KC_0), KC_TRNS,
		KC_NO, KC_1, KC_2, KC_3, LSFT_T(KC_4), KC_5,                        KC_MINS, RSFT_T(KC_EQL), KC_GRV, KC_LBRC, KC_RBRC, KC_BSLS,
		KC_TRNS, KC_6, KC_7, KC_8, KC_9, KC_0,                                LSFT(KC_MINS), LSFT(KC_EQL), LSFT(KC_GRV), LSFT(KC_LBRC), LSFT(KC_RBRC), KC_TRNS,
#else
		// Calculatrice à droite : 789 sur U/I/O, 456 sur J/K/L, 123 sur M/,/., 0 sur N ;
		// + sur Y, = sur P, - sur H, * sur ;, / sur /.
		// Gauche : ! ^ # ( ) / @ $ & [ ] / _ ~ % { } (Q..T / A..G / Z..B)
		// (` est sur le layer 0 à la place de /, \ est sur le layer 2).
		KC_NO, LSFT(KC_1), LSFT(KC_6), LSFT(KC_3), LSFT(KC_9), LSFT(KC_0),   LSFT(KC_EQL), KC_7, KC_8, KC_9, KC_EQL, KC_TRNS,
		KC_NO, LSFT(KC_2), LSFT(KC_4), LSFT(KC_7), KC_LBRC, KC_RBRC,                        KC_MINS, KC_4, KC_5, KC_6, LSFT(KC_8), KC_BSLS,
		KC_TRNS, LSFT(KC_MINS), LSFT(KC_GRV), LSFT(KC_5), LSFT(KC_LBRC), LSFT(KC_RBRC),                                KC_0, KC_1, KC_2, KC_3, KC_SLSH, KC_TRNS,
#endif
		KC_NO, KC_TRNS, KC_NO,                                                KC_NO, KC_TRNS, LALT(KC_BSPC)
	),
	[2] = LAYOUT(
		KC_NO, KC_NO, KC_NO, KC_NO, KC_F2, KC_NO,                           LCTL(LSFT(LALT(LGUI(KC_Y)))), KC_MPRV, KC_MNXT, KC_MPLY, LGUI(LSFT(KC_T)), KC_NO,
		KC_NO, KC_NO, KC_BSLS, LSFT(KC_BSLS), KC_LSFT, KC_NO,                         KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, LGUI(KC_GRV), LSFT(KC_BSLS),
		KC_TRNS, KC_NO, LGUI(LSFT(KC_4)), KC_NO, KC_NO, KC_NO,                LGUI(KC_PPLS), LGUI(LSFT(KC_LBRC)), LGUI(LSFT(KC_RBRC)), LGUI(KC_PMNS), LGUI(KC_P0), KC_TRNS,
		KC_NO, KC_TRNS, KC_NO,                                                KC_NO, KC_TRNS, KC_TRNS
	),
	[3] = LAYOUT(
		KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,                           KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
		RM_TOGG, RM_HUEU, RM_SATU, RM_VALU, KC_NO, KC_NO,                     LALT(KC_LEFT), LALT(KC_DOWN), LALT(KC_UP), LALT(KC_RGHT), KC_NO, KC_NO,
		KC_NO, RM_HUED, RM_SATD, RM_VALD, KC_NO, KC_NO,                       KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
		KC_TRNS, KC_TRNS, KC_TRNS,                                            KC_TRNS, KC_TRNS, KC_TRNS
	),
	[4] = LAYOUT(
		KC_TRNS, KC_TRNS, LGUI(KC_W), KC_TRNS, LGUI(KC_R), QK_LLCK,        LGUI(KC_LBRC), MS_WHLU, MS_WHLD, LGUI(KC_RBRC), KC_TRNS, KC_NO,
		KC_NO, KC_LALT, KC_LCTL, KC_LGUI, KC_LSFT, KC_TRNS,       MS_LEFT, MS_DOWN, MS_UP, MS_RGHT, KC_TRNS, KC_TRNS,
		KC_TRNS, KC_TRNS, LGUI(KC_X), LGUI(KC_C), LGUI(KC_V), KC_TRNS,       LGUI(KC_PPLS), LGUI(LSFT(KC_LBRC)), LGUI(LSFT(KC_RBRC)), LGUI(KC_PMNS), LGUI(KC_P0), KC_TRNS,
		KC_NO, QK_LLCK, KC_NO,                                                KC_NO, MS_BTN1, MS_BTN2
	)
};

// Couleur RGB en fonction du layer actif. On ne synchronise pas layer_state
// vers la moitié droite (cf. historique dans config.h) : à la place on pilote
// le mode + la couleur rgb_matrix, qui sont déjà synchronisés vers l'esclave
// par le RPC intégré de QMK (RGB_MATRIX_SPLIT, activé via rgb_matrix.split_count
// dans keyboard.json). Ce canal existe indépendamment de nos changements et ne
// nécessite donc aucune transaction supplémentaire côté split_common.
// Hyper est actif via les combos TLM+G / TRM+H (mods "réels", get_mods()).
static bool is_hyper_active(void) {
    return (get_mods() & MOD_HYPR) == MOD_HYPR;
}

static bool is_cmd_active(void) {
    return (get_mods() & MOD_MASK_GUI) != 0;
}

static bool is_ctrl_active(void) {
    return (get_mods() & MOD_MASK_CTRL) != 0;
}

static bool is_opt_active(void) {
    return (get_mods() & MOD_MASK_ALT) != 0;
}

static bool is_shift_active(void) {
    return (get_mods() & MOD_MASK_SHIFT) != 0;
}

// Formes RGB par modificateur (voir rgb_matrix_shapes.c) : carré sur Cmd,
// croix multicolore sur Hyper, ^ sur Ctrl, glyphe sur Opt, ligne sur Shift -
// superposées quand plusieurs mods sont actifs en même temps. Les noms des
// constantes RGB_MATRIX_CUSTOM_SHAPE_* doivent rester synchronisés avec les
// noms déclarés dans rgb_matrix_user.inc.
enum {
    SHAPE_MASK_CMD   = 1 << 0,
    SHAPE_MASK_HYPER = 1 << 1,
    SHAPE_MASK_CTRL  = 1 << 2,
    SHAPE_MASK_OPT   = 1 << 3,
    SHAPE_MASK_SHIFT = 1 << 4,
};

// Hyper est défini comme Ctrl+Shift+Alt+Gui combinés (MOD_HYPR) : dès qu'il
// est actif, get_mods() porte aussi les bits Ctrl/Shift/
// Alt/Gui, ce qui ferait à tort passer is_cmd_active()/is_ctrl_active()/
// is_opt_active()/is_shift_active() à true et superposerait les 4 formes.
// Hyper doit donc rester exclusif des 4 autres pour le choix de la forme.
static uint8_t active_shape_mask(void) {
    if (is_hyper_active()) {
        return SHAPE_MASK_HYPER;
    }
    uint8_t mask = 0;
    if (is_cmd_active()) mask |= SHAPE_MASK_CMD;
    if (is_ctrl_active()) mask |= SHAPE_MASK_CTRL;
    if (is_opt_active()) mask |= SHAPE_MASK_OPT;
    if (is_shift_active()) mask |= SHAPE_MASK_SHIFT;
    return mask;
}

// Hyper étant exclusif (cf. active_shape_mask()), seules les entrées sans le
// bit HYPER sont jamais utilisées ; les autres ne sont pas renseignées
// ci-dessous.
static const uint8_t shape_mode_for_mask[32] = {
    [SHAPE_MASK_HYPER]                                                    = RGB_MATRIX_CUSTOM_SHAPE_HYPER,
    [SHAPE_MASK_CMD]                                                      = RGB_MATRIX_CUSTOM_SHAPE_CMD,
    [SHAPE_MASK_CTRL]                                                     = RGB_MATRIX_CUSTOM_SHAPE_CTRL,
    [SHAPE_MASK_OPT]                                                      = RGB_MATRIX_CUSTOM_SHAPE_OPT,
    [SHAPE_MASK_SHIFT]                                                    = RGB_MATRIX_CUSTOM_SHAPE_SHIFT,
    [SHAPE_MASK_CMD | SHAPE_MASK_CTRL]                                    = RGB_MATRIX_CUSTOM_SHAPE_CMD_CTRL,
    [SHAPE_MASK_CMD | SHAPE_MASK_OPT]                                     = RGB_MATRIX_CUSTOM_SHAPE_CMD_OPT,
    [SHAPE_MASK_CMD | SHAPE_MASK_SHIFT]                                   = RGB_MATRIX_CUSTOM_SHAPE_CMD_SHIFT,
    [SHAPE_MASK_CTRL | SHAPE_MASK_OPT]                                    = RGB_MATRIX_CUSTOM_SHAPE_CTRL_OPT,
    [SHAPE_MASK_CTRL | SHAPE_MASK_SHIFT]                                  = RGB_MATRIX_CUSTOM_SHAPE_CTRL_SHIFT,
    [SHAPE_MASK_OPT | SHAPE_MASK_SHIFT]                                   = RGB_MATRIX_CUSTOM_SHAPE_OPT_SHIFT,
    [SHAPE_MASK_CMD | SHAPE_MASK_CTRL | SHAPE_MASK_OPT]                   = RGB_MATRIX_CUSTOM_SHAPE_CMD_CTRL_OPT,
    [SHAPE_MASK_CMD | SHAPE_MASK_CTRL | SHAPE_MASK_SHIFT]                 = RGB_MATRIX_CUSTOM_SHAPE_CMD_CTRL_SHIFT,
    [SHAPE_MASK_CMD | SHAPE_MASK_OPT | SHAPE_MASK_SHIFT]                  = RGB_MATRIX_CUSTOM_SHAPE_CMD_OPT_SHIFT,
    [SHAPE_MASK_CTRL | SHAPE_MASK_OPT | SHAPE_MASK_SHIFT]                 = RGB_MATRIX_CUSTOM_SHAPE_CTRL_OPT_SHIFT,
    [SHAPE_MASK_CMD | SHAPE_MASK_CTRL | SHAPE_MASK_OPT | SHAPE_MASK_SHIFT] = RGB_MATRIX_CUSTOM_SHAPE_CMD_CTRL_OPT_SHIFT,
};

static void rgb_matrix_update_layer_color(layer_state_t state) {
    uint8_t mask = active_shape_mask();
    if (mask != 0) {
        rgb_matrix_mode_noeeprom(shape_mode_for_mask[mask]);
        return;
    }
    switch (get_highest_layer(state)) {
        case 1:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_BLUE);
            break;
        case 2:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_ORANGE);
            break;
        case 3:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_PURPLE);
            break;
        case 4:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(HSV_YELLOW);
            break;
        default:
            rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_PERSISTENT_HEATMAP);
            break;
    }
}

// Accès automatique au Layer 3 (Layer 1 + Layer 2)
layer_state_t layer_state_set_user(layer_state_t state) {
    state = update_tri_layer_state(state, 1, 2, 3);
    rgb_matrix_update_layer_color(state);
    return state;
}

// Enforces the opposite-hand-only rule for the combo mods above: while a
// combo mod is held, a key typed with the SAME hand as the combo is sent
// unmodified instead of picking up that mod.
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (active_combo_mod == KC_NO) {
        return true;
    }

    if (record->event.pressed) {
        if (keycode == active_combo_mod || suppressed_keycode != KC_NO) {
            return true;
        }
        if (KEY_IS_LEFT_HAND(record) == active_combo_left) {
            unregister_code16(active_combo_mod);
            register_code16(keycode);
            register_code16(active_combo_mod);
            suppressed_keycode = keycode;
            return false;
        }
    } else if (keycode == suppressed_keycode) {
        unregister_code16(keycode);
        suppressed_keycode = KC_NO;
        return false;
    }

    return true;
}

// layer_state_set_user ne se redéclenche pas quand seuls les mods changent
// (combos de mods sur TLM/TRM) : on repère ces
// transitions ici pour rafraîchir la couleur sans repasser par un changement
// de layer.
void matrix_scan_user(void) {
    static uint8_t last_shape_mask = 0;
    uint8_t        mask            = active_shape_mask();
    if (mask != last_shape_mask) {
        last_shape_mask = mask;
        rgb_matrix_update_layer_color(layer_state);
    }
}

// Force la heatmap allumée au boot : RGB_MATRIX_DEFAULT_MODE ne s'applique
// qu'à une EEPROM vierge, donc un mode ou un état enable/disable déjà
// enregistré (ex. cycle_all, RGB éteint via RM_TOGG lors d'un test) ne
// serait sinon jamais remplacé par un flash ultérieur.
void keyboard_post_init_user(void) {
    rgb_matrix_enable_noeeprom();
    rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_PERSISTENT_HEATMAP);
}

// Alimente la heatmap persistante (rgb_matrix_heatmap.c) en continu, quel
// que soit le mode RGB affiché : tourne sur les deux moitiés.
void persistent_heatmap_task(void);

void housekeeping_task_user(void) {
    persistent_heatmap_task();
}

// Entrée en bootloader : bandes verticales de couleurs franches (style rétro,
// sans fondu), évitant les rouges/oranges déjà omniprésents avec la heatmap.
// Appelé juste avant le saut vers le bootloader, uniquement sur la moitié qui
// traite QK_BOOT (le master) ; le flush direct garde les couleurs affichées.
bool shutdown_user(bool jump_to_bootloader) {
    if (jump_to_bootloader) {
        static const uint8_t palette[][3] = {
            {0x00, 0xFF, 0x00}, // vert
            {0x00, 0x00, 0xFF}, // bleu
            {0xFF, 0xFF, 0x00}, // jaune
            {0xFF, 0x00, 0xFF}, // magenta
            {0x00, 0xFF, 0xFF}, // cyan
            {0xFF, 0xFF, 0xFF}, // blanc
        };
        const uint8_t bands = sizeof(palette) / sizeof(palette[0]);
        for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
            uint8_t b = (uint16_t)g_led_config.point[i].x * bands / 225;
            if (b >= bands) b = bands - 1;
            rgb_matrix_set_color(i, palette[b][0], palette[b][1], palette[b][2]);
        }
        rgb_matrix_update_pwm_buffers();
    }
    return true;
}
