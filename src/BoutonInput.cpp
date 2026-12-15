#include "../include/inputs/BoutonInput.h"

BoutonInput::BoutonInput(String name, int pin, int number, unsigned long debounceDelay)
    : number(number), pin(pin), name(name), lastState(false), debouncedState(false), pressed(false),
    lastDebounceTime(0), debounceDelay(debounceDelay), windowStartMs(0), windowPressCount(0)
{
}
void BoutonInput::begin()
{
    pinMode(pin, INPUT_PULLUP);
    lastState = digitalRead(pin);
    debouncedState = lastState;
    windowStartMs = millis();
    windowPressCount = 0;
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
            if (!reading) // Bouton actif à l'état bas : compter le front d'appui seulement.
            {
                pressed = true;
                ++windowPressCount;
            }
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

    return true;
}

bool BoutonInput::takeActivityWindow(long &count, unsigned long &windowMs)
{
    const unsigned long now = millis();
    const unsigned long elapsedMs = now - windowStartMs;
    if (elapsedMs < MESURE_BOUTON_INTERVAL_MS)
        return false;

    count = windowPressCount;
    windowMs = elapsedMs;
    windowPressCount = 0;
    windowStartMs = now;
    return true;
}

int BoutonInput::getNumber() const
{
    return number;
}

SensorData BoutonInput::read()
{

    return SensorData(getName(), TYPE_BOUTON, number, "", millis());
}
String BoutonInput::getName() const
{
    return name;
}