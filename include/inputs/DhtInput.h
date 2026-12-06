#pragma once

#include <Arduino.h>
#include <DHT.h>
#include "../interfaces/IInputSource.h"

class DhtInput : public IInputSource
{
private:
    String name;
    String currentType;
    String currentUnit;

    DHT dht;

    unsigned long intervalMs;
    unsigned long lastRead;

    bool readTemperatureNext;

public:
    DhtInput(
        String name,
        uint8_t pin,
        uint8_t type,
        unsigned long intervalMs);

    void begin() override;
    bool available() override;
    SensorData read() override;
    String getName() const override;
};