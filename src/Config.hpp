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

constexpr byte ROWS = 4;
constexpr byte COLS = 4;

constexpr byte rowPins[ROWS] = {9, 8, 7, 6};
constexpr byte colPins[COLS] = {13, 12, 11, 10};

constexpr char keys[ROWS][COLS] = {
  {'7', '8', '9', '+'},
  {'4', '5', '6', '-'},
  {'1', '2', '3', '*'},
  {'0', 'C', '=', '/'}
};

constexpr uint8_t LCD_WIDTH = 16;
constexpr uint8_t LCD_HEIGHT = 2;
constexpr uint8_t LCD_DECIMAL_PLACES = 6;

constexpr uint8_t BTN_RED = 2;
constexpr uint8_t BTN_YELLOW = 3;
constexpr uint8_t BTN_GREEN = 4;

constexpr int symbols_length = 28;
constexpr int symbols_max_length = 4;
constexpr etl::string_view symbols[] = {
    "=", "C", "<--", "<", ">",
    ".",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    "+", "-", "*", "/", "^",
    "(", ")",
    "sin", "cos", "tan", "sqrt", "abs"
};

constexpr int MAX_EXPRESSION_LENGTH = 16;