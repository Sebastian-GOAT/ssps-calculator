#include "ExpressionParser.hpp"

TokenList ExpressionParser::Tokenize(etl::string_view expression)
{
    TokenList tokens;
    size_t i = 0;

    while (i < expression.size())
    {
        const char c = expression[i];

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            ++i;
            continue;
        }

        if (tokens.full()) return tokens;

        auto push_operator = [&](TokenType type, Operator op = Operator::ADD) {
            tokens.push_back(Token{type, op});
            ++i;
        };

        if (c == '+') push_operator(TokenType::OPERATOR, Operator::ADD);
        else if (c == '-')
        {
            const bool is_unary = tokens.empty() ||
                tokens.back().type == TokenType::OPERATOR ||
                tokens.back().type == TokenType::LPAREN;

            tokens.push_back(Token{TokenType::OPERATOR, is_unary ? Operator::NEG : Operator::SUB});
            ++i;
        }
        else if (c == '*') push_operator(TokenType::OPERATOR, Operator::MUL);
        else if (c == '/') push_operator(TokenType::OPERATOR, Operator::DIV);
        else if (c == '(') push_operator(TokenType::LPAREN);
        else if (c == ')') push_operator(TokenType::RPAREN);
        else if ((c >= '0' && c <= '9') || c == '.')
        {
            double val = 0.0;
            bool seen_dot = (c == '.');
            double frac_scale = 0.1;

            if (!seen_dot)
                val = static_cast<double>(c - '0');
            ++i;

            while (i < expression.size())
            {
                const char d = expression[i];
                if (d >= '0' && d <= '9')
                {
                    if (!seen_dot)
                        val = val * 10.0 + static_cast<double>(d - '0');
                    else
                    {
                        val += static_cast<double>(d - '0') * frac_scale;
                        frac_scale *= 0.1;
                    }
                    ++i;
                }
                else if (d == '.' && !seen_dot)
                {
                    seen_dot = true;
                    ++i;
                }
                else break;
            }

            tokens.push_back(Token{TokenType::NUMBER, Operator::ADD, Function::SIN, val});
        }
        else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        {
            const size_t start = i;
            while (i < expression.size())
            {
                const char ch = expression[i];
                if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
                {
                    ++i;
                }
                else break;
            }

            const etl::string_view ident = expression.substr(start, i - start);
            if (ident == "sin")
                tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::SIN});
            else if (ident == "cos")
                tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::COS});
            else if (ident == "tan")
                tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::TAN});
            else if (ident == "sqrt")
                tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::SQRT});
        }
        else ++i;
    }

    return tokens;
}