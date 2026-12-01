#include "Display.hpp"
#include "ExpressionParser/ExpressionParser.hpp"

void Display::HandleEquals()
{
    auto tokens = ExpressionParser::Tokenize(this->expression);
    if (!tokens.ok())
    {
        Serial.println("TOKENIZE ERROR");
        this->expression = "TOKENIZE ERROR";
        this->DisplayExpression();
        return;
    }

    auto rpn = ExpressionParser::Parse(tokens.tokens);
    if (!rpn.ok())
    {
        Serial.println("PARSE ERROR");
        this->expression = "PARSE ERROR";
        this->DisplayExpression();
        return;
    }

    auto result = ExpressionParser::Eval(rpn.rpn);
    if (!result.ok())
    {
        Serial.println("EVAL ERROR");
        this->expression = "EVAL ERROR";
        this->DisplayExpression();
        return;
    }

    Serial.println(result.value, LCD_DECIMAL_PLACES);
    this->DisplayResult(result.value);
    this->DisplaySymbol(symbols[0]);
}

void Display::HandleClear()
{
    this->expression = "";
    this->_cursor = 0;
    this->DisplayExpression();
    this->DisplaySymbol(symbols[0]);
    this->DisplayResult(0);
}

void Display::HandleSymbol(const etl::string_view& symbol)
{
    if (this->expression.length() >= LCD_WIDTH - symbols_max_length)
    {
        this->ClearExpression();
        this->DisplaySymbol(symbols[0]);
        return;
    }

    this->expression.insert(_cursor, symbol);
    this->_cursor++;
    this->DisplayExpression();
    this->DisplaySymbol(symbols[0]);
}

void Display::HandleLeft()
{
    this->_cursor--;
    if (this->_cursor < 0) this->_cursor = 0;

    this->DisplaySymbol(symbols[0]);
}

void Display::HandleRight()
{
    int expr_len = this->expression.length();

    this->_cursor++;
    if (this->_cursor > expr_len) this->_cursor = expr_len;
    
    this->DisplaySymbol(symbols[0]);
}

void Display::HandleBackspace()
{
    if (this->expression.empty() || this->_cursor == 0) return;

    this->_cursor--;
    this->expression.erase(this->_cursor, 1);

    this->DisplayExpression();
    this->DisplaySymbol(symbols[0]);
}