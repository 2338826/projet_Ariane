#include "../include/inputs/DhtInput.h"

DhtInput::DhtInput(
    String name,
    uint8_t pin,
    uint8_t type,
    unsigned long intervalMs)
    : name(name),
      currentType("temperature"),
      currentUnit("C"),
      dht(pin, type),
      intervalMs(intervalMs),
      lastRead(0),
      readTemperatureNext(true)
{
}

void DhtInput::begin()
{
    dht.begin();
}

bool DhtInput::available()
{
    return millis() - lastRead >= intervalMs;
}

SensorData DhtInput::read()
{
    lastRead = millis();

    float value;

    if (readTemperatureNext)
    {
        value = dht.readTemperature();
        currentType = "temperature";
        currentUnit = "C";
    }
    else
    {
        value = dht.readHumidity();
        currentType = "humidity";
        currentUnit = "%";
    }

    readTemperatureNext = !readTemperatureNext;

    return SensorData(
        name,
        currentType,
        value,
        currentUnit,
        millis());
}

String DhtInput::getName() const
{
    return name;
}