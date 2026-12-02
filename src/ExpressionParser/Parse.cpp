#include "ExpressionParser.hpp"
#include "Error.hpp"
#include "Config.hpp"
#include <etl/stack.h>

using Stack = etl::stack<Token, MAX_EXPRESSION_LENGTH>;

namespace
{
    enum class PrevState
    {
        START,
        VALUE,
        BINARY_OP,
        UNARY_OP,
        FUNC,
        LPAREN,
        RPAREN
    };
}

ParseResult ExpressionParser::Parse(const TokenList& tokens)
{
    ParseResult out;
    Stack op_stack;
    PrevState prev = PrevState::START;

    // Helper functions
    auto precedence = [](Operator op) {
        switch (op)
        {
        case Operator::ADD:
        case Operator::SUB:
            return 1;
        case Operator::MUL:
        case Operator::DIV:
            return 2;
        case Operator::NEG:
            return 3;
        case Operator::POW:
            return 4;
        default:
            return 0;
        }
    };

    auto is_right_assoc = [](Operator op) {
        return op == Operator::POW || op == Operator::NEG;
    };

    auto push_rpn = [&](const Token& tok) {
        if (out.rpn.full())
        {
            out.error = ParseError::STACK_ERROR;
            return false;
        }
        out.rpn.push_back(tok);
        return true;
    };

    auto push_op = [&](const Token& tok) {
        if (op_stack.full())
        {
            out.error = ParseError::STACK_ERROR;
            return false;
        }
        op_stack.push(tok);
        return true;
    };

    // Algorithm
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        const Token& tok = tokens[i];

        switch (tok.type)
        {
        case TokenType::NUMBER:
            if (prev == PrevState::VALUE || prev == PrevState::RPAREN)
            {
                out.error = ParseError::MISSING_OPERATOR;
                return out;
            }
            if (!push_rpn(tok)) return out;
            prev = PrevState::VALUE;
            break;

        case TokenType::FUNCTION:
            if (prev == PrevState::VALUE || prev == PrevState::RPAREN)
            {
                out.error = ParseError::MISSING_OPERATOR;
                return out;
            }
            if (!push_op(tok)) return out;
            prev = PrevState::FUNC;
            break;

        case TokenType::LPAREN:
            if (prev == PrevState::VALUE || prev == PrevState::RPAREN)
            {
                out.error = ParseError::MISSING_OPERATOR;
                return out;
            }
            if (!push_op(tok)) return out;
            prev = PrevState::LPAREN;
            break;

        case TokenType::RPAREN:
            if (prev == PrevState::LPAREN)
            {
                out.error = ParseError::EMPTY_PARENS;
                return out;
            }
            if (prev == PrevState::START || prev == PrevState::BINARY_OP ||
                prev == PrevState::UNARY_OP || prev == PrevState::FUNC)
            {
                out.error = ParseError::MISSING_OPERAND;
                return out;
            }

            while (!op_stack.empty() && op_stack.top().type != TokenType::LPAREN)
            {
                if (!push_rpn(op_stack.top())) return out;
                op_stack.pop();
            }

            if (op_stack.empty() || op_stack.top().type != TokenType::LPAREN)
            {
                out.error = ParseError::UNMATCHED_PAREN;
                return out;
            }
            op_stack.pop(); // discard '('

            if (!op_stack.empty() && op_stack.top().type == TokenType::FUNCTION)
            {
                if (!push_rpn(op_stack.top())) return out;
                op_stack.pop();
            }
            prev = PrevState::RPAREN;
            break;

        case TokenType::OPERATOR:
            if (tok.op == Operator::NEG)
            {
                if (prev == PrevState::VALUE || prev == PrevState::RPAREN)
                {
                    out.error = ParseError::MISSING_OPERATOR;
                    return out;
                }
            }
            else
            {
                if (prev == PrevState::START || prev == PrevState::BINARY_OP ||
                    prev == PrevState::UNARY_OP || prev == PrevState::FUNC ||
                    prev == PrevState::LPAREN)
                {
                    out.error = ParseError::MISSING_OPERAND;
                    return out;
                }
            }

            while (!op_stack.empty())
            {
                const Token& top = op_stack.top();
                if (top.type == TokenType::LPAREN) break;

                if (top.type == TokenType::FUNCTION)
                {
                    if (!push_rpn(top)) return out;
                    op_stack.pop();
                    continue;
                }

                if (top.type == TokenType::OPERATOR)
                {
                    const int p_top = precedence(top.op);
                    const int p_cur = precedence(tok.op);
                    const bool should_pop = is_right_assoc(tok.op)
                        ? (p_top > p_cur)
                        : (p_top >= p_cur);

                    if (should_pop)
                    {
                        if (!push_rpn(top)) return out;
                        op_stack.pop();
                        continue;
                    }
                }
                break;
            }

            if (!push_op(tok)) return out;
            prev = (tok.op == Operator::NEG) ? PrevState::UNARY_OP : PrevState::BINARY_OP;
            break;
        }
    }

    if (prev == PrevState::START || prev == PrevState::BINARY_OP ||
        prev == PrevState::UNARY_OP || prev == PrevState::FUNC)
    {
        out.error = ParseError::MISSING_OPERAND;
        return out;
    }

    while (!op_stack.empty())
    {
        if (op_stack.top().type == TokenType::LPAREN)
        {
            out.error = ParseError::UNMATCHED_PAREN;
            return out;
        }
        if (!push_rpn(op_stack.top())) return out;
        op_stack.pop();
    }

    return out;
}