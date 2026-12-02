#include "Display.hpp"
#include "Config.hpp"
#include <etl/string.h>
#include <etl/to_string.h>

// INITIALIZATION
Display::Display() : is_on(true), expression(""), _lcd(0x27, LCD_WIDTH, LCD_HEIGHT), _cursor(0) {}

void Display::Init()
{
    this->_lcd.init();
    this->_lcd.clear();
    if (this->is_on) this->TurnOn();
    else this->TurnOff();
}

// POWER
void Display::TogglePower()
{
    this->expression = "";
    this->_cursor = 0;

    this->is_on = !this->is_on;

    if (this->is_on) this->TurnOn();
    else this->TurnOff();
}

void Display::TurnOn()
{
    this->_lcd.backlight();
    this->_lcd.clear();

    this->DisplaySymbol(symbols[0]);
    this->DisplayResult(0);
}

void Display::TurnOff()
{
    this->_lcd.noBacklight();
    this->_lcd.clear();
}

// CURSOR
void Display::SetCursor(int cursor)
{
    this->_cursor = cursor;
}

int Display::GetCursor() const
{
    return this->_cursor;
}

// CLEARING
void Display::ClearResult()
{
    this->_lcd.setCursor(0, 1);
    for (uint8_t i = 0; i < LCD_WIDTH; ++i) this->_lcd.write(' ');
}

void Display::ClearExpression()
{
    this->_lcd.setCursor(0, 0);
    for (uint8_t i = 0; i < LCD_WIDTH - symbols_max_length - 1; ++i) this->_lcd.write(' ');
}

void Display::ClearSymbol()
{
    this->_lcd.setCursor(LCD_WIDTH - symbols_max_length, 0);
    for (uint8_t i = 0; i < symbols_max_length; ++i) this->_lcd.write(' ');
}

// DISPLAYING
void Display::DisplayResult(double result)
{
    etl::string<LCD_WIDTH> buffer;
    etl::to_string(result, buffer, etl::format_spec().precision(LCD_DECIMAL_PLACES));

    this->ClearResult();

    uint8_t start_col = (buffer.size() < LCD_WIDTH) ? (LCD_WIDTH - buffer.size()) : 0;

    // Write
    this->_lcd.setCursor(start_col, 1);
    for (char c : buffer) this->_lcd.write(static_cast<uint8_t>(c));
}

void Display::DisplayExpression()
{
    this->ClearExpression();
    this->_lcd.setCursor(0, 0);

    // Write char by char
    for (char c : this->expression) this->_lcd.write(static_cast<uint8_t>(c));
}

void Display::DisplaySymbol(const etl::string_view& symbol)
{
    this->ClearSymbol();
    this->_lcd.setCursor(LCD_WIDTH - symbol.length(), 0);

    // Write char by char
    for (char c : symbol) this->_lcd.write(static_cast<uint8_t>(c));
}