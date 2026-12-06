#include "../include/config/Config.h"
#include "../include/services/SystemStateService.h"
#include <Arduino.h>

SystemStateService::SystemStateService(float alertHumidityThreshold, float criticalHumidityThreshold) : currentState(SystemState::ACTIF), alertHumidityThreshold(alertHumidityThreshold), criticalHumidityThreshold(criticalHumidityThreshold) {

                                                                                                        };

void SystemStateService::updateFromData(const SensorData &data)
{
    float value = data.getValue();

    if (isnan(value))
    {
        setError();
        return;
    }

    if (data.getType() != TYPE_HUMIDITY)
    {
        return;
    }

    if (value < HUMIDITY_MIN || value > HUMIDITY_MAX)
    {
        setError();
        return;
    }

    if (value >= criticalHumidityThreshold)
    {
        currentState = SystemState::CRITIQUE;
    }
    else if (value >= alertHumidityThreshold)
    {
        currentState = SystemState::ALERTE;
    }
    else
    {
        currentState = SystemState::ACTIF;
    }
}
void SystemStateService::setError()
{
    currentState = SystemState::ERREUR;
}
SystemState SystemStateService::getState() const
{
    return currentState;
}
String SystemStateService::getStateName() const
{
    switch (currentState)
    {
    case SystemState::ERREUR:
        return "ERREUR";
    case SystemState::CRITIQUE:
        return "CRITIQUE";
    case SystemState::ACTIF:
        return "ACTIF";
    case SystemState::ALERTE:
        return "ALERTE";
    }
    return "ERREUR";
}