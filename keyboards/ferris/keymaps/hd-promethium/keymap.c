#include QMK_KEYBOARD_H

#include "swapper.h"
#include "features/sentence_case.h"
#include "features/adaptive_keys.h"

// delete a word (for applications that support this keybinding)
#define BSWORD A(KC_BSPC)

/* ====== Keybinding macros ===================*/
// Layer shifts
#define LA_SYM LT(_SYM, KC_ENTER)
#define LA_NAV LT(_NAV, BSWORD)

/* Copy, paste */
#define COPY G(KC_C)
#define PASTE G(KC_V)

// Screenshot with selection
#define KC_CAPP LGUI(LSFT(KC_4))
/* ============================================ */

/* ========= HOME ROW MODS ALIASES ============*/
// NOTE: shift is mod-tap on thumb keys, leaving only three mods to deal with on home row
// letters:  S N T H   A E I C
// mods:       A G C   C G A
// Left hand home row mods:
// #define HOME_R LGUI_T(KC_R)
#define HOME_N LALT_T(KC_N)
#define HOME_T LGUI_T(KC_T)
#define HOME_H LCTL_T(KC_H)

// right hand home row mods
#define HOME_A RCTL_T(KC_A)
#define HOME_E RGUI_T(KC_E)
#define HOME_I RALT_T(KC_I)
// #define HOME_H RGUI_T(KC_H)

#define SHFT_SPC RSFT_T(KC_SPC)
#define SHFT_R   LSFT_T(KC_R)

/* ============================================*/

/* ========= COMBO ENVETS ===================== */
enum combo_events {
    COMBO_Z,
    COMBO_Q,
    COMBO_QU,
    COMBO_ESC,
    COMBO_DEL,
    // single letter outputs
    COMBO_REPEAT,
    // combo actions (multi-key combos)
    COMBO_TH,
    COMBO_CH,
    COMBO_SH,
    COMBO_WH,
    COMBO_GH,
    COMBO_PH,
    COMBO_CD,
    // word combos
    COMBO_THE,
    COMBO_AND,
    COMBO_SCH,
    COMBO_SQU,
    COMBO_DCOM, // sends .com
    COMBO_TF,   // sends "terraform"
    COMBO_IVE,
     // quick access to symbols
    COMBO_COLON,
    COMBO_QUEST,
    COMBO_ASTR,
    COMBO_EXLM,
    COMBO_AMPR,
	// COMBO_SCLN,
	COMBO_UNDS,
    // macros
    COMBO_CAPS_WORD,
    // no touchey
    COMBO_LENGTH
};
uint16_t COMBO_LEN = COMBO_LENGTH;


// single letter outputs
const uint16_t PROGMEM combo_z[]  = {KC_V, KC_W, COMBO_END};
const uint16_t PROGMEM combo_q[]  = {KC_V, KC_M, COMBO_END};
const uint16_t PROGMEM combo_qu[] = {KC_W, KC_M, COMBO_END};
// const uint16_t PROGMEM combo_repeat[] = {KC_C, KC_S, COMBO_END};
// Common H digraphs
// Not sure if these h bi-grams will be necessary with this layout.
/* const uint16_t PROGMEM combo_th[] = {HOME_N, HOME_T, COMBO_END}; */
/* const uint16_t PROGMEM combo_ch[] = {KC_C, HOME_T, COMBO_END}; */
/* const uint16_t PROGMEM combo_sh[] = {HOME_S, HOME_N, COMBO_END}; */
/* const uint16_t PROGMEM combo_ph[] = {KC_M, KC_P, COMBO_END}; */
/* const uint16_t PROGMEM combo_wh[] = {KC_L, KC_D, COMBO_END}; */
/* const uint16_t PROGMEM combo_gh[] = {KC_G, KC_M, COMBO_END}; */
// word combos
// quick access to symbols
const uint16_t PROGMEM combo_quest[] = {KC_DOT, KC_EQL, COMBO_END};
// const uint16_t PROGMEM combo_scln[] =  {KC_COMM, HOME_A,   COMBO_END};
const uint16_t PROGMEM combo_exlm[] =  {KC_EQL, KC_SLSH, COMBO_END};
const uint16_t PROGMEM combo_colon[] = {KC_DOT, KC_QUOT, COMBO_END};
const uint16_t PROGMEM combo_astr[] =  {KC_QUOT, KC_EQL, COMBO_END};
const uint16_t PROGMEM combo_ampr[] =  {KC_DOT, KC_SLSH, COMBO_END};
const uint16_t PROGMEM combo_unds[] =  {KC_U, KC_Y, COMBO_END};

// macros
const uint16_t PROGMEM combo_caps_word[] = {HOME_H, HOME_A, COMBO_END};
const uint16_t PROGMEM combo_esc[]       = {KC_S, HOME_N, COMBO_END};

combo_t key_combos[] = {
    [COMBO_Z]         = COMBO(combo_z, KC_Z),
    [COMBO_Q]         = COMBO(combo_q, KC_Q),
    [COMBO_QU]        = COMBO_ACTION(combo_qu),
    [COMBO_CAPS_WORD] = COMBO(combo_caps_word, CW_TOGG),
    [COMBO_ESC]       = COMBO(combo_esc, KC_ESC),
	// bi-graph combos (th, ch, gh, etc)
	// not sure if these h bi-grams will be necessary
	/* [COMBO_TH]        = COMBO_ACTION(combo_th), */
	/* [COMBO_SH]        = COMBO_ACTION(combo_sh), */
	/* [COMBO_CH]        = COMBO_ACTION(combo_ch), */
	/* [COMBO_PH]        = COMBO_ACTION(combo_ph), */
	/* [COMBO_WH]        = COMBO_ACTION(combo_wh), */
	/* [COMBO_GH]        = COMBO_ACTION(combo_gh), */
    // combo actions
	[COMBO_EXLM]      = COMBO(combo_exlm,  KC_EXLM),
	[COMBO_QUEST]     = COMBO(combo_quest, KC_QUES),
	// [COMBO_SCLN]      = COMBO(combo_scln,  KC_SCLN),
	[COMBO_COLON]     = COMBO(combo_colon, KC_COLON),
	[COMBO_ASTR]      = COMBO(combo_astr,  KC_ASTR),
	[COMBO_AMPR]      = COMBO(combo_ampr,  KC_AMPR),
	[COMBO_UNDS]      = COMBO(combo_unds,  KC_UNDS),
};


/* ========= END COMBO EVENTS ================= */

/* ======== Custom keycodes =================== */
// TODO: refactor uses of COMBO_ACTION to just use custom
// keycodes instead and process in `process_record_user`
enum custom_keycodes {
  VRSN = SAFE_RANGE,
  M_THIS,
  REPEAT,
  ILL,
  IVE,
  SW_WIN,
  SW_LANG,
  // emacs command bound to custom keys
  EM_VSPL, // vertical split
  EM_HSPL, // horizontal split
  EM_CL_O, // close [o]ther windows
  EM_CL_T, // close [t]his window
  EM_SW_W, // switch to other window
  EM_BUF,  // binding for switch-to-buffer
  EM_T_NX, // binding for focusing the next tab
  EM_T_PR, // binding for focusing the previous tab
};
/* ============================================ */

/* ====== LAYERS ============================*/
enum ferris_layers { _BSE, _NAV, _SYM, _NUM, _OSH };

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BSE] = LAYOUT_split_3x5_2(/* Base layer */
        KC_V,     KC_W,      KC_G,    KC_M,    KC_J,      KC_SCLN,  KC_DOT,  KC_QUOT,  KC_EQL,  KC_SLSH,
        KC_S,     HOME_N,    HOME_T,  HOME_H,  KC_K,      KC_COMM,  HOME_A,  HOME_E,   HOME_I,  KC_C, 
        KC_F,     KC_P,      KC_D,    KC_L,    KC_X,      KC_MINS,  KC_U,    KC_O,     KC_Y,    KC_B,
		                              LA_NAV,  SHFT_R,    SHFT_SPC, LA_SYM
   ),
	
   [_NAV] = LAYOUT_split_3x5_2(/* Navigation */
	   SW_WIN,    C(KC_SPC), KC_MPRV, KC_MNXT, KC_VOLU,   KC_NO,    EM_T_PR, EM_T_NX,  KC_NO,   KC_NO, 
       EM_BUF,    KC_LALT,   KC_LGUI, KC_LCTL, KC_VOLD,   KC_LEFT,  KC_DOWN, KC_UP,    KC_RGHT, KC_BSPC,
       OSL(_OSH), COPY,      PASTE,   C(KC_C), KC_MPLY,   EM_CL_O,  EM_CL_T, EM_HSPL,  EM_VSPL, KC_NO,
                                      _______, _______,   EM_SW_W,  _______
   ), /*                              LA_NAV                                                          */
   
   [_SYM] = LAYOUT_split_3x5_2(/* Symbols */
       KC_CIRC,   KC_PERC,  KC_LCBR,  KC_RCBR,  KC_TILD,   KC_NO,    LCMD(KC_MINS), LCMD(KC_EQL),  KC_PLUS,   KC_AT,
       KC_LT,     KC_GT,    KC_LPRN,  KC_RPRN,  KC_DLR,    KC_NO,    KC_RCTL,       KC_RGUI,       KC_RALT,   KC_TAB,
       KC_HASH,   KC_PIPE,  KC_LBRC,  KC_RBRC,  KC_GRV,    KC_NO,    KC_HOME,       KC_END,        KC_CAPP,   KC_NO,
                                      _______,  _______,   _______,  _______
   ), /*                                                             LA_SYM                            */
   
   [_NUM] = LAYOUT_split_3x5_2(/* numpad */
       KC_TRNS,   KC_PERC, KC_EQL,    KC_TRNS, KC_TRNS,   KC_TRNS,  KC_7,   KC_8,    KC_9,     KC_EQL,
       KC_NO,     KC_LALT, KC_LGUI,   KC_LCTL, KC_TRNS,   KC_TRNS,  KC_4,   KC_5,    KC_6,     KC_BSPC,
       QK_BOOT,   KC_PDOT, KC_MINS,   KC_COLN, KC_TRNS,   KC_TRNS,  KC_1,   KC_2,    KC_3,     KC_0,
                                      _______, _______,   _______,  _______
   ), /*                              LA_NAV                        LA_SYM                            */
   
   [_OSH] = LAYOUT(/* [> One Shot Layer <] */
       KC_NO,     KC_NO,   KC_NO,     KC_NO,   KC_NO,     KC_NO,    KC_F7,   KC_F8,    KC_F9,     KC_F12,
       KC_NO,     KC_NO,   KC_NO,     KC_NO,   KC_NO,     KC_NO,    KC_F4,   KC_F5,    KC_F6,     KC_F11,
       KC_NO,     KC_NO,   KC_NO,     KC_NO,   KC_NO,     KC_NO,    KC_F1,   KC_F2,    KC_F3,     KC_F10,
                                      _______, _______,   _______,  _______
)};

/* MOD STATE TRACKING */
uint16_t saved_mods;

uint16_t linger_key   = 0;
uint32_t linger_timer = 0;

#define register_linger_key(kc)      \
    {                                \
        register_code16(kc);         \
        linger_key   = kc;           \
        linger_timer = timer_read(); \
    }
#define unregister_linger_key()        \
    {                                  \
        unregister_code16(linger_key); \
        linger_key = 0;                \
    }
/* END MOD STATE TRACKING */

bool sw_win_active  = false;
bool sw_lang_active = false;

// set the tapping term for mod taps per key code.
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
    case SHFT_SPC:
	    return TAPPING_TERM_THUMB;
    case SHFT_R:
	    return TAPPING_TERM_THUMB;
	case LA_NAV:
	case LA_SYM:
	  return TAPPING_TERM_LAYERS;
    default:
	    return TAPPING_TERM;
    }
}

bool semantic_shift = false;
void sentence_case_primed(bool primed) {
    semantic_shift = primed;
}

/* Process combo events */
void process_combo_event(uint16_t combo_index, bool pressed) {
    saved_mods   = get_mods() | get_weak_mods() | get_oneshot_mods();
    bool caps_on = is_caps_word_on();
    if (caps_on) {
        register_mods(MOD_MASK_SHIFT);
    }
    bool shifted = saved_mods & MOD_MASK_SHIFT;
    if (semantic_shift) {
        shifted = true;
        register_mods(MOD_MASK_SHIFT);
        sentence_case_clear();
    }
    if (pressed) {
        switch (combo_index) {
            case COMBO_DCOM:
                unregister_mods(MOD_MASK_SHIFT);
                send_string(".com");
                break;
            case COMBO_QU:
                tap_code(KC_Q);
                if (shifted && !caps_on) {
                    unregister_mods(MOD_MASK_SHIFT);
                }
                tap_code(KC_U);
                break;
            case COMBO_TF:
                tap_code(KC_T);
                if (shifted && !caps_on) {
                    unregister_mods(MOD_MASK_SHIFT);
                }
                send_string("erraform");
                break;
            case COMBO_THE:
                tap_code(KC_T);
                if (shifted && !caps_on) {
                    unregister_mods(MOD_MASK_SHIFT);
                }
                send_string("he ");
                break;
            case COMBO_AND:
                tap_code(KC_A);
                if (shifted && !caps_on) {
                    unregister_mods(MOD_MASK_SHIFT);
                }
                send_string("nd ");
                break;
            case COMBO_SCH:
                tap_code(KC_S);
                if (shifted && !caps_on) {
                    unregister_mods(MOD_MASK_SHIFT);
                }
                send_string("ch");
                break;
            case COMBO_SQU:
                tap_code(KC_S);
                tap_code(KC_Q);
                tap_code(KC_U);
                break;
			// Not sure if these h bi-gram combos are necessary with this layout
            /* case COMBO_TH: */
            /*     tap_code(KC_T); */
            /*     if (shifted && !caps_on) { */
            /*         unregister_mods(MOD_MASK_SHIFT); */
            /*     } */
            /*     tap_code(KC_H); */
            /*     break; */
            /* case COMBO_CH: */
            /*     tap_code(KC_C); */
            /*     if (shifted && !caps_on) { */
            /*         unregister_mods(MOD_MASK_SHIFT); */
            /*     } */
            /*     tap_code(KC_H); */
            /*     break; */
            /* case COMBO_SH: */
            /*     tap_code(KC_S); */
            /*     if (shifted && !caps_on) { */
            /*         unregister_mods(MOD_MASK_SHIFT); */
            /*     } */
            /*     tap_code(KC_H); */
            /*     break; */
            /* case COMBO_WH: */
            /*     tap_code(KC_W); */
            /*     if (shifted && !caps_on) { */
            /*         unregister_mods(MOD_MASK_SHIFT); */
            /*     } */
            /*     tap_code(KC_H); */
            /*     break; */
            /* case COMBO_PH: */
            /*     tap_code(KC_P); */
            /*     if (shifted && !caps_on) { */
            /*         unregister_mods(MOD_MASK_SHIFT); */
            /*     } */
            /*     tap_code(KC_H); */
            /*     break; */
            /* case COMBO_GH: */
            /*     tap_code(KC_G); */
            /*     if (shifted && !caps_on) { */
            /*         unregister_mods(MOD_MASK_SHIFT); */
            /*     } */
            /*     tap_code(KC_H); */
            /*     break; */
            case COMBO_CD:
                tap_code(KC_C);
                if (shifted && !caps_on) {
                    unregister_mods(MOD_MASK_SHIFT);
                }
                tap_code(KC_D);
                break;
        }
    }
    if (caps_on) {
        unregister_mods(MOD_MASK_SHIFT);
    }
}

// NOTE: the first key (and only the first key) of the adaptive key sequence
// needs to be aware of any modifiers attached to it.  For example, on my home row
// S, N, T,   A, E, I
// are all mod tap key.  I have them aliased to HOME_S, HOME_N, etc.
// so in this array, the first key of the sequence, if it starts with T, must instead be:
// HOME_T.
struct adaptive_key adaptive_keys[] = {
    {KC_A,    KC_COMM, KC_U},       // A' -> AU
    {KC_G,    KC_M,    KC_L},       // GM -> GL
	{KC_M,    KC_G,    KC_L, KC_G}, // MG -> LG
    {KC_P,    KC_D,    KC_L},       // PM -> PL
    {KC_W,    KC_V,    KC_L, KC_V}, // PV -> LV
 	{KC_M,    KC_W,    KC_M, KC_P}, // MW -> MP
	{KC_U,    KC_C,    KC_A},       // UC -> UA
	{KC_W,    KC_G,    KC_N},       // WG -> WN
};

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
	  //       case SHFT_R:
        case SHFT_SPC:
            return true;
        default:
            return false;   // home row mods keep Permissive Hold
    }
}

// Runs constantly in the background, in a loop
// primarily used to handle linger keys.
void matrix_scan_user(void) {
  if (linger_key && timer_elapsed(linger_timer) > LINGER_TIME) {
	saved_mods = get_mods();
	clear_mods();
	/* unregister_mods(MOD_MASK_SHIFT); */
	switch (linger_key) {
	  /* case KC_Q: */
	  /*   tap_code(KC_U); */
	  /*   break; */
	case KC_GT:
	  tap_code16(KC_BSPC);
	  tap_code(KC_MINS);
	  tap_code16(KC_GT);
	  break;
	case KC_LT:
	  tap_code16(KC_GT);
	  tap_code(KC_LEFT);
	  break;
	case KC_GRV:
	  tap_code(KC_GRV);
	  tap_code(KC_GRV);
	  tap_code(KC_ENTER);
	  tap_code(KC_ENTER);
	  tap_code(KC_GRV);
	  tap_code(KC_GRV);
	  tap_code(KC_GRV);
	  tap_code(KC_UP);
	  break;
	case KC_QUOT:
	  tap_code(KC_QUOT);
	  tap_code(KC_LEFT);
	  break;
	case KC_DQUO:
	  tap_code16(KC_DQUO);
	  tap_code(KC_LEFT);
	default:
	  break;
	}
	linger_timer = linger_key = 0; // done lingering
	set_mods(saved_mods);
  }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    update_swapper(&sw_win_active, KC_LGUI, KC_TAB, SW_WIN, keycode, record);
    update_swapper(&sw_lang_active, KC_LCTL, KC_SPC, SW_LANG, keycode, record);

    saved_mods        = get_mods() | get_weak_mods();
    bool shifted      = saved_mods & MOD_MASK_SHIFT;
    bool return_state = true;

    if (!process_sentence_case(keycode, record)) {
        return false;
    }

    if (!process_adaptive_keys(keycode, record, saved_mods, adaptive_keys, ARRAY_SIZE(adaptive_keys))) {
        // This means we already took care of the key
        // and do not need to process it further
        return false;
    }

    if (record->event.pressed) {
	  if (is_caps_word_on()) add_weak_mods(MOD_BIT(KC_LSFT));
	  switch (keycode) {
	  case KC_GT:
		register_linger_key(KC_GT);
		return_state = false;
		break;
	  case KC_GRV:
		register_linger_key(KC_GRV);
		return_state = false;
		break;
		// ( by itself is still (
	  case KC_LT:
		register_linger_key(keycode);
		return_state = false;
		break;
	  case KC_SLSH:
		if (shifted) {
		  set_mods(saved_mods & ~MOD_MASK_SHIFT);
		  tap_code16(KC_BSLS);
		  set_mods(saved_mods);
		  return_state = false;
		}
		break;
	  case KC_UNDS:
		if (shifted) {
		  set_mods(saved_mods & ~MOD_MASK_SHIFT);
		  tap_code16(KC_MINS);
		  set_mods(saved_mods);
		  return_state = false;
		}
		break;
	  case EM_VSPL:
		tap_code16(LCTL(KC_X));
		tap_code(KC_3);
		return_state = false;
		break;
	  case EM_HSPL:
		tap_code16(LCTL(KC_X));
		tap_code(KC_2);
		return_state = false;
		break;
	  case EM_CL_T:
		tap_code16(LCTL(KC_X));
		tap_code(KC_0);
		return_state = false;
		break;
	  case EM_CL_O:
		tap_code16(LCTL(KC_X));
		tap_code(KC_1);
		return_state = false;
		break;
	  case EM_SW_W:
		tap_code16(LCTL(KC_X));
		tap_code(KC_O);
		return_state = false;
		break;
	  case EM_BUF:
		tap_code16(LCTL(KC_X));
		tap_code(KC_B);
		return_state = false;
		break;
	  case EM_T_NX:
		tap_code16(LCTL(KC_X));
		tap_code(KC_T);
		tap_code(KC_O);
		break;
	  case EM_T_PR:
		tap_code16(LCTL(KC_X));
		tap_code(KC_T);
		tap_code16(LSFT(KC_O));
		break;
	  } // end switch (keycode)
    } else { // else branch of if (record->event.pressed)
	  switch (keycode) {
	  case KC_GT:
		unregister_linger_key();
		return_state = false;
		break;
	  case KC_LT:
		unregister_linger_key();
		return_state = false;
		break;
	  case KC_GRV:
		unregister_linger_key();
		return_state = false;
		break;
	  }
    }
    return return_state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _SYM, _NAV, _NUM);
}

#if defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {

};
#endif // defined(ENCODER_ENABLE) && defined(ENCODER_MAP_ENABLE)
