#include "ExpressionParser.hpp"
#include <etl/stack.h>

using Stack = etl::stack<Token, MAX_TOKENS>;

TokenList ExpressionParser::Parse(const TokenList& tokens)
{
    TokenList rpn;
    Stack op_stack;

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
        if (rpn.full()) return false;
        rpn.push_back(tok);
        return true;
    };

    // Algorithm
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        const Token& tok = tokens[i];

        switch (tok.type)
        {
        case TokenType::NUMBER:
            if (!push_rpn(tok)) return rpn;
            break;

        case TokenType::FUNCTION:
            if (!op_stack.full()) op_stack.push(tok);
            break;

        case TokenType::LPAREN:
            if (!op_stack.full()) op_stack.push(tok);
            break;

        case TokenType::RPAREN:
            while (!op_stack.empty() && op_stack.top().type != TokenType::LPAREN)
            {
                if (!push_rpn(op_stack.top())) return rpn;
                op_stack.pop();
            }
            if (!op_stack.empty() && op_stack.top().type == TokenType::LPAREN)
            {
                op_stack.pop(); // discard '('
            }
            if (!op_stack.empty() && op_stack.top().type == TokenType::FUNCTION)
            {
                if (!push_rpn(op_stack.top())) return rpn;
                op_stack.pop();
            }
            break;

        case TokenType::OPERATOR:
            while (!op_stack.empty())
            {
                const Token& top = op_stack.top();
                if (top.type == TokenType::LPAREN) break;

                if (top.type == TokenType::FUNCTION)
                {
                    if (!push_rpn(top)) return rpn;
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
                        if (!push_rpn(top)) return rpn;
                        op_stack.pop();
                        continue;
                    }
                }
                break;
            }
            if (!op_stack.full()) op_stack.push(tok);
            break;
        }
    }

    while (!op_stack.empty())
    {
        if (op_stack.top().type != TokenType::LPAREN)
        {
            if (!push_rpn(op_stack.top())) return rpn;
        }
        op_stack.pop();
    }

    return rpn;
}