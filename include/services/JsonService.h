#pragma once
#include <Arduino.h>
#include <stdint.h>
#include "../include/models/SensorData.h"

class JsonService
{

public:
    String toJson(const SensorData data, String stateName);
    static String toAckJson(
        const String &command,
        bool success,
        const String &message);
    static String toButtonJson(const SensorData data);
    static String toButtonActivityJson( long count,
                                       unsigned long windowMs, unsigned long uptimeMs);
    static bool parseDisplayValue(const String &json, int &value);
    static bool parseDisplayMessage(const String &json, String &message);
};