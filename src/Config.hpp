#pragma once

#include <Arduino.h>
#undef min
#undef max
#undef round

#include <LiquidCrystal_I2C.h>
#undef Rs
#undef Rw
#undef En

constexpr uint8_t LCD_WIDTH = 16;
constexpr uint8_t LCD_HEIGHT = 2;
constexpr uint8_t LCD_DECIMAL_PLACES = 6;

constexpr uint8_t BTN_RED = 2;
constexpr uint8_t BTN_YELLOW = 3;
constexpr uint8_t BTN_GREEN = 4;