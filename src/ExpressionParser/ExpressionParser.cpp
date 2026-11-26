#include "ExpressionParser.hpp"

TokenList ExpressionParser::Tokenize(etl::string_view expression)
{
    TokenList tokens;

    for (const char c : expression)
    {
        if (c == ' ') continue;

        switch (c)
        {
        case '+':
            continue;

        case '-':
            continue;
        
        default:
            break;
        }
    }

    return tokens;
}

TokenList ExpressionParser::Parse(const TokenList& tokens)
{
    TokenList rpn;

    return rpn;
}

double ExpressionParser::Eval(const TokenList& rpn)
{
    return 0;
}