#pragma once

#include <Arduino.h>
#undef min
#undef max
#undef round

#include <etl/string_view.h>
#include <LiquidCrystal_I2C.h>
#undef Rs
#undef Rw
#undef En

// Buttons
constexpr byte BTN_MATRIX_ROWS = 4;
constexpr byte BTN_MATRIX_COLS = 4;

constexpr byte ROW_PINS[BTN_MATRIX_ROWS] = {9, 8, 7, 6};
constexpr byte COL_PINS[BTN_MATRIX_COLS] = {13, 12, 11, 10};

constexpr etl::string_view keys[BTN_MATRIX_ROWS][BTN_MATRIX_COLS] = {
  {"7", "8", "9", "+"},
  {"4", "5", "6", "-"},
  {"1", "2", "3", "*"},
  {"0", "(", ")", "="}
};

constexpr uint16_t BTN_DEBOUNCE_MS = 100;

// LCD
constexpr uint8_t LCD_WIDTH = 16;
constexpr uint8_t LCD_HEIGHT = 2;
constexpr uint8_t LCD_DECIMAL_PLACES = 6;

constexpr int MAX_EXPRESSION_LENGTH = 32; // Keep it low (<= 32) for Arduino UNO