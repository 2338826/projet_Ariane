#pragma once

#include <Arduino.h>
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

    static unsigned long lastEventTime;
    static bool hasEvent;

public:
    BoutonInput(String name, int pin, int number, unsigned long debounceDelay = DEBOUNCE_DELAY);

    void begin() override;
    void update();
    bool available() override;
    SensorData read() override;
    String getName() const override;
};