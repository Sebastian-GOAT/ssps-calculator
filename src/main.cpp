#include "Config.hpp"
#include "ExpressionParser/ExpressionParser.hpp"
#include "Display/Display.hpp"
#include <etl/string_view.h>

Display display;

void setup()
{
    display.Init();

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

                if (
                    display.expression == "PARSE ERROR" ||
                    display.expression == "TOKENIZE ERROR" ||
                    display.expression == "EVAL ERROR"
                )
                {
                    if (key == 'C') display.HandleClear();
                    continue;
                }

                if (key == '=') display.HandleEquals();
                else if (key == 'C') display.HandleClear();
                else if (key == '<') display.HandleLeft();
                else if (key == '>') display.HandleRight();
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

    delay(20);
}