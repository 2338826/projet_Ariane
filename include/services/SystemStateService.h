#pragma once

#include "../models/SensorData.h"

enum class SystemState
{
    ACTIF,
    ALERTE,
    CRITIQUE,
    ERREUR
};
class SystemStateService
{

private:
    SystemState currentState;
    float alertHumidityThreshold;
    float criticalHumidityThreshold;

public:
    SystemStateService(float alertHumidityThreshold, float criticalHumidityThreshold);
    void updateFromData(const SensorData &data);
    void setError();
    SystemState getState() const;
    String getStateName() const;
};