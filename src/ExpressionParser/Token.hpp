#pragma once

#include <stddef.h>
#include <etl/vector.h>

enum class Function
{
    SIN,
    COS,
    TAN,
    SQRT,
    ABS
};

enum class Operator
{
    ADD,
    SUB,
    MUL,
    DIV,
    POW,
    NEG // Unary minus
};

enum class TokenType
{
    NUMBER,
    OPERATOR,
    FUNCTION,
    LPAREN,
    RPAREN
};

struct Token
{
    TokenType type;
    Operator op = Operator::ADD;
    Function func = Function::SIN;
    double value = 0.0;
};

constexpr size_t MAX_TOKENS = 32;
using TokenList = etl::vector<Token, MAX_TOKENS>;