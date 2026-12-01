#include "ExpressionParser.hpp"
#include "Error.hpp"
#include "Config.hpp"
#include <etl/stack.h>

// Helper power function (pow() from <math.h> behaves unexpectedly for integers)
double custom_pow(double base, double exp)
{
  if (exp > -16777216.0 && exp < 16777216.0)
  {
    int32_t n = static_cast<int32_t>(lround(exp));

    if (fabs(exp - static_cast<double>(n)) < 1e-5)
    {
      bool neg = n < 0;
      uint32_t k = neg ? (static_cast<uint32_t>(-(n + 1)) + 1UL)
                       : static_cast<uint32_t>(n);
      double res = 1.0;
      double cur = base;

      while (k > 0)
      {
        if (k & 1UL) res *= cur;
        if (k > 1UL) cur *= cur;
        k >>= 1UL;
      }

      return neg ? (1.0 / res) : res;
    }
  }

  return pow(base, exp);
}

EvalResult ExpressionParser::Eval(const TokenList& rpn)
{
    EvalResult out;
    etl::stack<double, MAX_EXPRESSION_LENGTH> values;

    auto pop_val = [&](double& val) {
        if (values.empty())
        {
            out.error = ParseError::STACK_ERROR;
            return false;
        }
        val = values.top();
        values.pop();
        return true;
    };

    auto push_val = [&](double v) {
        if (values.full())
        {
            out.error = ParseError::STACK_ERROR;
            return false;
        }
        values.push(v);
        return true;
    };

    for (size_t i = 0; i < rpn.size(); ++i)
    {
        const Token& tok = rpn[i];

        if (tok.type == TokenType::NUMBER)
        {
            if (!push_val(tok.value)) return out;
        }
        else if (tok.type == TokenType::OPERATOR)
        {
            if (tok.op == Operator::NEG)
            {
                double x = 0.0;
                if (!pop_val(x) || !push_val(-x)) return out;
            }
            else
            {
                double rhs = 0.0;
                double lhs = 0.0;
                if (!pop_val(rhs) || !pop_val(lhs)) return out;

                double res = 0.0;
                switch (tok.op)
                {
                case Operator::ADD: res = lhs + rhs; break;
                case Operator::SUB: res = lhs - rhs; break;
                case Operator::MUL: res = lhs * rhs; break;
                case Operator::DIV:
                    if (rhs == 0.0)
                    {
                        out.error = ParseError::DIV_BY_ZERO;
                        return out;
                    }
                    res = lhs / rhs;
                    break;
                case Operator::POW: res = custom_pow(lhs, rhs); break;
                default:
                    out.error = ParseError::UNKNOWN_TOKEN;
                    return out;
                }

                if (!push_val(res)) return out;
            }
        }
        else if (tok.type == TokenType::FUNCTION)
        {
            double x = 0.0;
            if (!pop_val(x)) return out;

            double res = 0.0;
            switch (tok.func)
            {
            case Function::SIN:  res = sin(x); break;
            case Function::COS:  res = cos(x); break;
            case Function::TAN:  res = tan(x); break;
            case Function::SQRT:
                if (x < 0.0)
                {
                    out.error = ParseError::NEGATIVE_SQRT;
                    return out;
                }
                res = sqrt(x);
                break;
            case Function::ABS:  res = fabs(x); break;
            default:
                out.error = ParseError::UNKNOWN_TOKEN;
                return out;
            }

            if (!push_val(res)) return out;
        }
    }

    if (values.size() != 1)
    {
        out.error = ParseError::STACK_ERROR;
        return out;
    }

    out.value = values.top();
    return out;
}