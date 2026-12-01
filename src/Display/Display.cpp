#include "Display.hpp"
#include <etl/string.h>
#include <etl/to_string.h>

// INITIALIZATION
Display::Display() : _lcd(0x27, LCD_WIDTH, LCD_HEIGHT), _is_on(true) {}

void Display::Init()
{
    this->_lcd.init();
    this->_lcd.clear();
    if (this->_is_on) this->TurnOn();
    else this->TurnOff();
}

// POWER
void Display::TogglePower()
{
    this->_is_on = !this->_is_on;

    if (this->_is_on) this->TurnOn();
    else this->TurnOff();
}

void Display::TurnOn()
{
    this->_lcd.backlight();
    this->_lcd.clear();
    this->_lcd.setCursor(0, 1);
}

void Display::TurnOff()
{
    this->_lcd.noBacklight();
    this->_lcd.clear();
}

// DISPLAYING
void Display::ClearRow(uint8_t row_index)
{
    this->_lcd.setCursor(0, row_index);
    for (uint8_t i = 0; i < LCD_WIDTH; ++i) this->_lcd.write(' ');
}

void Display::DisplayResult(double result)
{
    etl::string<LCD_WIDTH> buffer;
    etl::to_string(result, buffer, etl::format_spec().precision(LCD_DECIMAL_PLACES));

    this->ClearRow(1);

    uint8_t start_col = (buffer.size() < LCD_WIDTH) ? (LCD_WIDTH - buffer.size()) : 0;

    // Write
    this->_lcd.setCursor(start_col, 1);
    for (char c : buffer) this->_lcd.write(static_cast<uint8_t>(c));
}

void Display::DisplayExpression(etl::string_view expression)
{
    this->ClearRow(0);
    this->_lcd.setCursor(0, 0);

    // Write char by char
    for (char c : expression) this->_lcd.write(static_cast<uint8_t>(c));
}