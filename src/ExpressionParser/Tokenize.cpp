#include "ExpressionParser.hpp"
#include "Error.hpp"

TokenizeResult ExpressionParser::Tokenize(etl::string_view expression)
{
    TokenizeResult out;
    size_t i = 0;

    while (i < expression.size())
    {
        const char c = expression[i];

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            ++i;
            continue;
        }

        if (out.tokens.full())
        {
            out.error = ParseError::TOO_MANY_TOKENS;
            return out;
        }

        auto push_operator = [&](TokenType type, Operator op = Operator::ADD) {
            out.tokens.push_back(Token{type, op});
            ++i;
        };

        if (c == '+') push_operator(TokenType::OPERATOR, Operator::ADD);
        else if (c == '-')
        {
            const bool is_unary = out.tokens.empty() ||
                out.tokens.back().type == TokenType::OPERATOR ||
                out.tokens.back().type == TokenType::LPAREN;

            out.tokens.push_back(Token{TokenType::OPERATOR, is_unary ? Operator::NEG : Operator::SUB});
            ++i;
        }
        else if (c == '*') push_operator(TokenType::OPERATOR, Operator::MUL);
        else if (c == '/') push_operator(TokenType::OPERATOR, Operator::DIV);
        else if (c == '^') push_operator(TokenType::OPERATOR, Operator::POW);
        else if (c == '(') push_operator(TokenType::LPAREN);
        else if (c == ')') push_operator(TokenType::RPAREN);
        else if ((c >= '0' && c <= '9') || c == '.')
        {
            double val = 0.0;
            bool seen_dot = (c == '.');
            bool seen_digit = (c >= '0' && c <= '9');
            double frac_scale = 0.1;

            if (!seen_dot)
                val = static_cast<double>(c - '0');
            ++i;

            while (i < expression.size())
            {
                const char d = expression[i];
                if (d >= '0' && d <= '9')
                {
                    seen_digit = true;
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
                else if (d == '.')
                {
                    out.error = ParseError::INVALID_NUMBER;
                    return out;
                }
                else break;
            }

            if (!seen_digit)
            {
                out.error = ParseError::INVALID_NUMBER;
                return out;
            }

            out.tokens.push_back(Token{TokenType::NUMBER, Operator::ADD, Function::SIN, val});
        }
        else if (c >= 'a' && c <= 'z')
        {
            const size_t start = i;
            while (i < expression.size())
            {
                const char ch = expression[i];
                if (ch >= 'a' && ch <= 'z') ++i;
                else break;
            }

            const etl::string_view ident = expression.substr(start, i - start);
            if (ident == "sin")
                out.tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::SIN});
            else if (ident == "cos")
                out.tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::COS});
            else if (ident == "tan")
                out.tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::TAN});
            else if (ident == "sqrt")
                out.tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::SQRT});
            else if (ident == "abs")
                out.tokens.push_back(Token{TokenType::FUNCTION, Operator::ADD, Function::ABS});
            else
            {
                out.error = ParseError::UNKNOWN_TOKEN;
                return out;
            }
        }
        else
        {
            out.error = ParseError::UNKNOWN_TOKEN;
            return out;
        }
    }
    return out;
}