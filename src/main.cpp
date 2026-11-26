#include "Config.hpp"
#include "ExpressionParser/ExpressionParser.hpp"

void setup()
{
    Serial.begin(9600);

    constexpr etl::string_view expression = "-(-2*3^2+4)";

    auto tokens = ExpressionParser::Tokenize(expression);
    if (!tokens.ok())
    {
        Serial.print("Tokenize error: ");
        Serial.println(static_cast<int>(tokens.error));
        return;
    }

    auto rpn = ExpressionParser::Parse(tokens.tokens);
    if (!rpn.ok())
    {
        Serial.print("Parse error: ");
        Serial.println(static_cast<int>(rpn.error));
        return;
    }

    auto result = ExpressionParser::Eval(rpn.rpn);
    if (!result.ok())
    {
        Serial.print("Eval error: ");
        Serial.println(static_cast<int>(result.error));
        return;
    }

    Serial.println(result.value, 6);
}

void loop()
{

}