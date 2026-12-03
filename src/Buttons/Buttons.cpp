#include "Buttons.hpp"

void ButtonManager::Init()
{
    for (byte r = 0; r < BTN_MATRIX_ROWS; r++)
    {
        pinMode(ROW_PINS[r], OUTPUT);
        digitalWrite(ROW_PINS[r], HIGH);
    }

    for (byte c = 0; c < BTN_MATRIX_COLS; c++)
        pinMode(COL_PINS[c], INPUT_PULLUP);
}

void ButtonManager::HandlePress(const etl::string_view& key, ButtonHandler handler)
{
    for (byte r = 0; r < BTN_MATRIX_ROWS; r++)
    {
        for (byte c = 0; c < BTN_MATRIX_COLS; c++)
        {
            if (keys[r][c] == key)
            {
                this->handlers[r][c] = handler;
                return;
            }
        }
    }
}

void ButtonManager::CheckPresses()
{
    for (byte r = 0; r < BTN_MATRIX_ROWS; r++)
    {
        // 1. Pull the current row LOW (ground)
        digitalWrite(ROW_PINS[r], LOW);

        // 2. Check each column for a LOW signal
        for (byte c = 0; c < BTN_MATRIX_COLS; c++)
        {
            bool is_pressed = (digitalRead(COL_PINS[c]) == LOW);

            // Trigger only when the button goes from NOT pressed -> PRESSED
            if (is_pressed && !this->was_pressed[r][c] && this->handlers[r][c] != nullptr)
                this->handlers[r][c](keys[r][c]);

            // Save current state for the next scan
            this->was_pressed[r][c] = is_pressed;
        }

        // 3. Return the row to HIGH before moving to the next
        digitalWrite(ROW_PINS[r], HIGH);
    }
}