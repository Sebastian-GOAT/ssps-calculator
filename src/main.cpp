#include "Config.hpp"
#include "ExpressionParser/ExpressionParser.hpp"
#include "Display/Display.hpp"
#include <etl/string.h>
#include <etl/string_view.h>

Display display;

bool wasRedPressed = false;
bool wasYellowPressed = false;
bool wasGreenPressed = false;

bool is_pressed(uint8_t btn_pin)
{
    if (btn_pin == BTN_RED)
    {
        if (digitalRead(btn_pin) == LOW)
        {
            if (wasRedPressed) return false;
            wasRedPressed = true;
            return true;
        }
        else
        {
            wasRedPressed = false;
            return false;
        }
    }
    else if (btn_pin == BTN_YELLOW)
    {
        if (digitalRead(btn_pin) == LOW)
        {
            if (wasYellowPressed) return false;
            wasYellowPressed = true;
            return true;
        }
        else
        {
            wasYellowPressed = false;
            return false;
        }
    }
    else if (btn_pin == BTN_GREEN)
    {
        if (digitalRead(btn_pin) == LOW)
        {
            if (wasGreenPressed) return false;
            wasGreenPressed = true;
            return true;
        }
        else
        {
            wasGreenPressed = false;
            return false;
        }
    }
    return false;
}

int symbols_index = 0;

void setup()
{
    display.Init();

    display.DisplaySymbol(symbols[0]);
    display.DisplayResult(0);

    pinMode(BTN_RED, INPUT_PULLUP);
    pinMode(BTN_YELLOW, INPUT_PULLUP);
    pinMode(BTN_GREEN, INPUT_PULLUP);

    for (byte r = 0; r < ROWS; r++)
    {
        pinMode(rowPins[r], OUTPUT);
        digitalWrite(rowPins[r], HIGH);
    }

    for (byte c = 0; c < COLS; c++)
        pinMode(colPins[c], INPUT_PULLUP);

    Serial.begin(9600);
}

void loop()
{
    if (is_pressed(BTN_RED)) display.TogglePower();
    
    if (!display.is_on) return;

    for (byte r = 0; r < ROWS; r++)
    {
        // 1. Pull the current row LOW (ground)
        digitalWrite(rowPins[r], LOW);
        
        // 2. Check each column for a LOW signal
        for (byte c = 0; c < COLS; c++)
        {
            if (digitalRead(colPins[c]) == LOW)
            {
                char key = keys[r][c];
                Serial.println(key);
                if (key == '=') display.HandleEquals();
                else if (key == 'C') display.HandleClear();
                else
                {
                    etl::string_view symbol(&key, 1);
                    display.HandleSymbol(symbol);
                }
                delay(50);
            }
        }
        
        // 3. Return the row to HIGH before moving to the next
        digitalWrite(rowPins[r], HIGH);
    }

    if (is_pressed(BTN_YELLOW))
    {
        symbols_index = (symbols_index + 1) % symbols_length;
        display.DisplaySymbol(symbols[symbols_index]);
    }
    if (is_pressed(BTN_GREEN))
    {
        if (display.expression == "TOKENIZE ERROR" || display.expression == "TOKENIZE ERROR" || display.expression == "TOKENIZE ERROR")
        {
            display.expression = "";
            symbols_index = 0;
            display.ClearExpression();
            display.DisplaySymbol(symbols[0]);
            return;
        }

        const etl::string_view symbol = symbols[symbols_index];
        
        if (symbol == "=") display.HandleEquals();
        else if (symbol == "<--") display.HandleBackspace();
        else if (symbol == "<") display.HandleLeft();
        else if (symbol == ">") display.HandleRight();
        else if (symbol == "C") display.HandleClear();
        else display.HandleSymbol(symbol);

        symbols_index = 0;
    }

    delay(20);
}