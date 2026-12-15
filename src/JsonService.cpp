#include "../include/services/JsonService.h"
#include <ArduinoJson.h>
#include "../include/config/Config.h"

String JsonService::toJson(const SensorData data, String stateName)
{
    JsonDocument doc;
    doc["source"] = data.getSource();
    doc["type"] = data.getType();
    doc["value"] = data.getValue();
    doc["unit"] = data.getUnit();
    doc["timestamp"] = data.getTimestamp();
    doc["state"] = stateName;

    String json;
    serializeJson(doc, json);
    return json;
}
String JsonService::toAckJson(const String &command, bool success, const String &message)
{
    JsonDocument doc;
    doc["type"] = "ack";
    doc["command"] = command;
    doc["ok"] = success;
    doc["message"] = message;
    doc["timestamp"] = millis();

    String json;
    serializeJson(doc, json);
    return json;
}
String JsonService::toButtonJson(const SensorData data)
{
    JsonDocument doc;
    doc["button"] = static_cast<int>(data.getValue());
    doc["event"] = "pressed";
    doc["uptime_ms"] = data.getTimestamp();

    String json;
    serializeJson(doc, json);
    return json;
}
bool JsonService::parseDisplayValue(const String &json, int &value)
{
    JsonDocument doc;

    // 1. JSON valide (et objet)
    if (deserializeJson(doc, json) || !doc.is<JsonObject>())
        return false;

    // 2. champ présent
    JsonVariant v = doc["display_value"];
    if (v.isNull())
        return false;

    // 3. type entier ("55" et 55.5 sont refusés)
    if (!v.is<int>())
        return false;

    // 4. dans [0, 100]
    int n = v.as<int>();
    if (n < DISPLAY_VALUE_MIN || n > DISPLAY_VALUE_MAX)
        return false;

    value = n;
    return true;
}