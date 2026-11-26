#pragma once

#include "Token.hpp"

enum class ParseError
{
    NONE,
    TOO_MANY_TOKENS,
    UNKNOWN_TOKEN,
    INVALID_NUMBER,
    UNMATCHED_PAREN,
    EMPTY_PARENS,
    MISSING_OPERAND,
    MISSING_OPERATOR,
    DIV_BY_ZERO,
    NEGATIVE_SQRT,
    STACK_ERROR
};

struct TokenizeResult
{
    ParseError error = ParseError::NONE;
    TokenList tokens;

    bool ok() const
    {
        return error == ParseError::NONE;
    }
};

struct ParseResult
{
    ParseError error = ParseError::NONE;
    TokenList rpn;

    bool ok() const
    {
        return error == ParseError::NONE;
    }
};

struct EvalResult
{
    ParseError error = ParseError::NONE;
    double value = 0.0;
    
    bool ok() const
    {
        return error == ParseError::NONE;
    }
};