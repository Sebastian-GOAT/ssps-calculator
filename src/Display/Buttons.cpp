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
}

void Display::HandleClear()
{
    this->expression = "";
    this->_cursor = 0;
    this->DisplayExpression();
    this->DisplayResult(0);
}

void Display::HandleSymbol(const etl::string_view& symbol)
{
    int expr_len = this->expression.length();
    int symbol_len = symbol.length();

    if (expr_len + symbol_len > MAX_EXPRESSION_LENGTH) return;

    this->expression.insert(_cursor, symbol);
    
    this->_cursor += symbol_len;
    if (this->_cursor > this->_left + LCD_WIDTH) 
        this->_left = this->_cursor - LCD_WIDTH;

    this->DisplayExpression();
}

void Display::HandleLeft()
{
    this->_cursor--;
    if (this->_cursor < 0) this->_cursor++;
    if (this->_cursor < this->_left) this->_left--;

    this->DisplayExpression();
}

void Display::HandleRight()
{
    int expr_len = this->expression.length();

    if (this->_cursor < expr_len) this->_cursor++;
    if (this->_cursor > this->_left + LCD_WIDTH) this->_left++;

    this->DisplayExpression();
}

void Display::HandleBackspace()
{
    if (this->expression.empty() || this->_cursor == 0) return;

    this->_cursor--;
    this->expression.erase(this->_cursor, 1);

    this->DisplayExpression();
}