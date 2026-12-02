#include "Display.hpp"
#include "Config.hpp"
#include <etl/string.h>
#include <etl/to_string.h>

// INITIALIZATION
Display::Display() : is_on(true), expression(""), _lcd(0x27, LCD_WIDTH, LCD_HEIGHT), _cursor(0), _left(0) {}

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
    this->is_on = !this->is_on;

    if (this->is_on) this->TurnOn();
    else this->TurnOff();
}

void Display::TurnOn()
{
    this->expression = "";
    this->_cursor = 0;
    this->_left = 0;

    this->_lcd.backlight();
    this->_lcd.clear();
    
    this->DisplayResult(0);

    this->_lcd.setCursor(0, 0);
    this->_lcd.blink();
}

void Display::TurnOff()
{
    this->_lcd.noBacklight();
    this->_lcd.clear();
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
    for (uint8_t i = 0; i < LCD_WIDTH; ++i) this->_lcd.write(' ');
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

    auto min = [](int a, int b)
    {
        return a < b ? a : b;
    };
    
    int end = min(this->_left + LCD_WIDTH, this->expression.length());
    etl::string_view view(this->expression);
    etl::string_view sliced = view.substr(this->_left, end);

    // Write char by char
    for (char c : sliced) this->_lcd.write(static_cast<uint8_t>(c));

    this->_lcd.setCursor(this->_cursor - this->_left, 0);
    this->_lcd.blink();
}