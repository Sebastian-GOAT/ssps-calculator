#include "Display.hpp"
#include "ExpressionParser/ExpressionParser.hpp"

// ERROR HELPER
bool Display::IsError()
{
    return (
        this->expression == "TOKENIZE ERROR" ||
        this->expression == "PARSE ERROR" ||
        this->expression == "EVAL ERROR"
    );
}

// HANDLERS
void Display::HandleEquals()
{
    if (this->IsError()) return;

    auto tokens = ExpressionParser::Tokenize(this->expression);
    if (!tokens.ok())
    {
        this->expression = "TOKENIZE ERROR";
        this->_cursor = 0;
        this->_left = 0;
        this->DisplayExpression();
        this->_lcd.setCursor(this->expression.length(), 0);
        return;
    }

    auto rpn = ExpressionParser::Parse(tokens.tokens);
    if (!rpn.ok())
    {
        this->expression = "PARSE ERROR";
        this->_cursor = 0;
        this->_left = 0;
        this->DisplayExpression();
        this->_lcd.setCursor(this->expression.length(), 0);
        return;
    }

    auto result = ExpressionParser::Eval(rpn.rpn);
    if (!result.ok())
    {
        this->expression = "EVAL ERROR";
        this->_cursor = 0;
        this->_left = 0;
        this->DisplayExpression();
        this->_lcd.setCursor(this->expression.length(), 0);
        return;
    }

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
    if (this->IsError()) return;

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
    if (this->IsError()) return;

    this->_cursor--;
    if (this->_cursor < 0) this->_cursor++;
    if (this->_cursor < this->_left) this->_left--;

    this->DisplayExpression();
}

void Display::HandleRight()
{
    if (this->IsError()) return;

    int expr_len = this->expression.length();

    if (this->_cursor < expr_len) this->_cursor++;
    if (this->_cursor > this->_left + LCD_WIDTH) this->_left++;

    this->DisplayExpression();
}

void Display::HandleBackspace()
{
    if (this->IsError() || this->expression.empty() || this->_cursor == 0) return;

    this->_cursor--;
    this->expression.erase(this->_cursor, 1);

    this->DisplayExpression();
}