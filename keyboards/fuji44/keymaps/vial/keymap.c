#include QMK_KEYBOARD_H
#include "custom_symbols.h"
#include "keycodes.h"
#include "language_state.h"
#include "temporary_layer.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {};

// Номер слоя с цифрами
#define NUM_LAYER 1
// Таймаут для слоя с цифрами
#define NUM_LAYER_TIMEOUT_MS 2000

// QMK callback. Нужен для быстрого срабатывания правого Shift.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SFT_T(KC_QUOTE):
        case RSFT_T(KC_QUOTE):
            return true;
        default:
            return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        return true;
    }

    temporary_layer_refresh();

    switch (keycode) {
        case SWITCH_LANG:
            switch_lang();
            return false;
        case LANG_EN:
            switch_to_en();
            return false;
        case LANG_RU:
            switch_to_ru();
            return false;
        case NUM_LAYER_TIMEOUT:
            temporary_layer_activate(NUM_LAYER, NUM_LAYER_TIMEOUT_MS);
            return false;
    }

    return !process_custom_symbols(keycode, record);
}

void matrix_scan_user(void) {
    temporary_layer_task();
}
