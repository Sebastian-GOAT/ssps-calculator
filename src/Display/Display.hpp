#pragma once

#include "Config.hpp"
#include <LiquidCrystal_I2C.h>
#include <etl/string_view.h>

using LCD = LiquidCrystal_I2C;

class Display
{
public:
    Display();
    void Init();

    void TogglePower();
    void TurnOn();
    void TurnOff();

    void DisplayResult(double value);
    void DisplayExpression(etl::string_view expression);

private:
    LCD _lcd;
    bool _is_on;

    void ClearRow(uint8_t row_index);
};