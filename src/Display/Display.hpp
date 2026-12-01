#pragma once

#include "Config.hpp"
#include <LiquidCrystal_I2C.h>
#include <etl/string.h>
#include <etl/string_view.h>

using LCD = LiquidCrystal_I2C;

class Display
{
public:
    bool is_on;
    etl::string<MAX_EXPRESSION_LENGTH> expression;

    Display();
    void Init();

    void TogglePower();
    void TurnOn();
    void TurnOff();

    void SetCursor(int cursor);
    int GetCursor() const;

    void ClearResult();
    void ClearExpression();
    void ClearSymbol();

    void DisplayResult(double value);
    void DisplayExpression();
    void DisplaySymbol(const etl::string_view& symbol);

    // Buttons
    void HandleEquals();
    void HandleClear();
    void HandleSymbol(const etl::string_view& symbol);
    void HandleLeft();
    void HandleRight();
    void HandleBackspace();

private:
    LCD _lcd;
    int _cursor;
};