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
constexpr byte ROWS = 4;
constexpr byte COLS = 4;

constexpr byte rowPins[ROWS] = {9, 8, 7, 6};
constexpr byte colPins[COLS] = {13, 12, 11, 10};

constexpr char keys[ROWS][COLS] = {
  {'7', '8', '9', '+'},
  {'4', '5', '6', '-'},
  {'1', '2', '3', '*'},
  {'0', '<', '>', '='}
};

constexpr uint8_t BTN_RED = 2;
constexpr uint8_t BTN_YELLOW = 3;
constexpr uint8_t BTN_GREEN = 4;

// LCD
constexpr uint8_t LCD_WIDTH = 16;
constexpr uint8_t LCD_HEIGHT = 2;
constexpr uint8_t LCD_DECIMAL_PLACES = 6;

constexpr int MAX_EXPRESSION_LENGTH = 32; // Keep it low (<= 32) for Arduino UNO