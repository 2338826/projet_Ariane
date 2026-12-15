#include "../include/inputs/BoutonInput.h"

BoutonInput::BoutonInput(String name, int pin, int number, unsigned long debounceDelay)
    : pin(pin), name(name), number(number), lastState(false), debouncedState(false), pressed(false),
      lastDebounceTime(0), debounceDelay(debounceDelay)
{
}
unsigned long BoutonInput::lastEventTime = 0;
bool BoutonInput::hasEvent = false;

void BoutonInput::begin()
{
    pinMode(pin, INPUT_PULLUP);
    lastState = digitalRead(pin);
    debouncedState = lastState;
}

void BoutonInput::update()
{
    int reading = digitalRead(pin);

    if (reading != lastState)
    {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay)
    {
        if (reading != debouncedState)
        {
            debouncedState = reading;
            pressed = !reading; // Assuming active-low button
        }
    }

    lastState = reading;
}
bool BoutonInput::available()
{
    update();
    if (!pressed)
        return false;
    pressed = false; // Reset pressed state after acknowledging

    unsigned long currentTime = millis();
    if (hasEvent && (currentTime - lastEventTime) < BOUTON_MIN_INTERVAL_MS)
        return false;

    lastEventTime = currentTime;
    hasEvent = true;
    return true;
}
SensorData BoutonInput::read()
{

    return SensorData(getName(), TYPE_BOUTON, number, "", millis());
}
String BoutonInput::getName() const
{
    return name;
}