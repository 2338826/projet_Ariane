#pragma once

#include <Arduino.h>
#include <stdint.h>
#include "../interfaces/IInputSource.h"
#include "../config/Config.h"

class BoutonInput : public IInputSource
{
private:
    int number;
    int pin;
    String name;

    bool lastState;
    bool debouncedState;
    bool pressed;

    unsigned long lastDebounceTime;
    unsigned long debounceDelay;
    unsigned long windowStartMs;
    uint32_t windowPressCount;

public:
    BoutonInput(String name, int pin, int number, unsigned long debounceDelay = DEBOUNCE_DELAY);

    void begin() override;
    void update();
    bool available() override;
    bool takeActivityWindow(long &count, unsigned long &windowMs);
    int getNumber() const;
    SensorData read() override;
    String getName() const override;
};