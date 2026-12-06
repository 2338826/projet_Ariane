#pragma once
#include <Arduino.h>
#include "../include/models/SensorData.h"

class JsonService
{

public:
    String toJson(const SensorData data, String stateName);
    static String toAckJson(
        const String &command,
        bool success,
        const String &message);
};