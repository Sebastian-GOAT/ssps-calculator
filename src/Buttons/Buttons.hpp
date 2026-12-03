#pragma once

#include "Config.hpp"
#include <etl/string_view.h>

using ButtonHandler = void (*)(const etl::string_view& key);

class ButtonManager
{
public:
    bool was_pressed[BTN_MATRIX_ROWS][BTN_MATRIX_COLS] = {};
    ButtonHandler handlers[BTN_MATRIX_ROWS][BTN_MATRIX_COLS] = {};

    void Init();

    void HandlePress(const etl::string_view& key, ButtonHandler handler);
    void CheckPresses();
};