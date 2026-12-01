#include "Config.hpp"
#include "ExpressionParser/ExpressionParser.hpp"
#include "Display/Display.hpp"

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

void setup()
{
    // Physical components
    display.Init();

    pinMode(BTN_RED, INPUT_PULLUP);
    pinMode(BTN_YELLOW, INPUT_PULLUP);
    pinMode(BTN_GREEN, INPUT_PULLUP);

    // Parser
    Serial.begin(9600);

    constexpr etl::string_view expression = "-2^10";

    auto tokens = ExpressionParser::Tokenize(expression);
    if (!tokens.ok())
    {
        Serial.print("Tokenize error");
        return;
    }

    auto rpn = ExpressionParser::Parse(tokens.tokens);
    if (!rpn.ok())
    {
        Serial.print("Parse error");
        return;
    }

    auto result = ExpressionParser::Eval(rpn.rpn);
    if (!result.ok())
    {
        Serial.print("Eval error");
        return;
    }

    Serial.println(result.value, 6);
    display.DisplayExpression(expression);
    display.DisplayResult(result.value);
}

void loop()
{
    if (is_pressed(BTN_RED))
    {
        display.TogglePower();
    }
    if (is_pressed(BTN_YELLOW)) Serial.println("YELLOW");
    if (is_pressed(BTN_GREEN))
    {
        display.DisplayResult(3.14159);
    }

    delay(20);
}