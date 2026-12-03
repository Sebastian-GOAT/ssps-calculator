#include "Config.hpp"
#include "ExpressionParser/ExpressionParser.hpp"
#include "Display/Display.hpp"
#include "Buttons/Buttons.hpp"

Display display;
ButtonManager btn_manager;

void setup()
{
    display.Init();
    btn_manager.Init();

    btn_manager.HandlePress("=", []() { display.HandleEquals(); });
    btn_manager.HandlePress("C", []() { display.HandleClear(); });
    btn_manager.HandlePress("<", []() { display.HandleLeft(); });
    btn_manager.HandlePress(">", []() { display.HandleRight(); });
    btn_manager.HandlePress("(", []() { display.HandleSymbol("("); });
    btn_manager.HandlePress(")", []() { display.HandleSymbol(")"); });
    btn_manager.HandlePress("+", []() { display.HandleSymbol("+"); });
    btn_manager.HandlePress("-", []() { display.HandleSymbol("-"); });
    btn_manager.HandlePress("*", []() { display.HandleSymbol("*"); });
    btn_manager.HandlePress("/", []() { display.HandleSymbol("/"); });
    btn_manager.HandlePress("^", []() { display.HandleSymbol("^"); });
    btn_manager.HandlePress("0", []() { display.HandleSymbol("0"); });
    btn_manager.HandlePress("1", []() { display.HandleSymbol("1"); });
    btn_manager.HandlePress("2", []() { display.HandleSymbol("2"); });
    btn_manager.HandlePress("3", []() { display.HandleSymbol("3"); });
    btn_manager.HandlePress("4", []() { display.HandleSymbol("4"); });
    btn_manager.HandlePress("5", []() { display.HandleSymbol("5"); });
    btn_manager.HandlePress("6", []() { display.HandleSymbol("6"); });
    btn_manager.HandlePress("7", []() { display.HandleSymbol("7"); });
    btn_manager.HandlePress("8", []() { display.HandleSymbol("8"); });
    btn_manager.HandlePress("9", []() { display.HandleSymbol("9"); });

    Serial.begin(9600);
}

void loop()
{   
    if (!display.is_on) return;

    btn_manager.CheckPresses();

    delay(BTN_DEBOUNCE_MS);
}