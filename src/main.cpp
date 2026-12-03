#include "Config.hpp"
#include "ExpressionParser/ExpressionParser.hpp"
#include "Display/Display.hpp"
#include "Buttons/Buttons.hpp"

Display display;
ButtonManager btn_manager;

void setup()
{
    Serial.begin(9600);

    display.Init();
    btn_manager.Init();

    btn_manager.HandlePress("=", [](const etl::string_view&) { display.HandleEquals(); });
    btn_manager.HandlePress("C", [](const etl::string_view&) { display.HandleClear(); });
    btn_manager.HandlePress("<", [](const etl::string_view&) { display.HandleLeft(); });
    btn_manager.HandlePress(">", [](const etl::string_view&) { display.HandleRight(); });

    constexpr etl::string_view symbols[] = {
        "(", ")", "+", "-", "*", "/", "^",
        "0", "1", "2", "3", "4", "5", "6", "7", "8", "9"
    };

    for (const auto sym : symbols)
        btn_manager.HandlePress(sym, [](const etl::string_view& key) { display.HandleSymbol(key); });
}

void loop()
{   
    if (!display.is_on) return;

    btn_manager.CheckPresses();

    delay(BTN_DEBOUNCE_MS);
}