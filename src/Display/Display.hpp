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

    // Power
    void TogglePower();
    void TurnOn();
    void TurnOff();

    void ClearResult();
    void ClearExpression();

    void DisplayResult(double value);
    void DisplayExpression();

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
    int _left;

    bool IsError();
};