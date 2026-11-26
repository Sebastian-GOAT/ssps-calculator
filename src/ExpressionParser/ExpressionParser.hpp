#pragma once

#include "Token.hpp"
#include "Error.hpp"
#include <etl/string_view.h>

// Parser
class ExpressionParser
{
public:
    static TokenizeResult Tokenize(etl::string_view expression);
    static ParseResult Parse(const TokenList& tokens);
    static EvalResult Eval(const TokenList& rpn);
};