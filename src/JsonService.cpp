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
    int buttonNumber = static_cast<int>(data.getValue());
    JsonDocument doc;
    doc["button"] = buttonNumber;
    doc["event"] = "pressed";
    doc["uptime_ms"] = data.getTimestamp();

    String json;
    serializeJson(doc, json);
    return json;
}

String JsonService::toButtonActivityJson( long count,
                                         unsigned long windowMs, unsigned long uptimeMs)
{
    JsonDocument doc;
    doc["count"] = count;
    doc["window_ms"] = windowMs;
    doc["rate_per_sec"] = windowMs == 0
                               ? 0.0f
                               : static_cast<float>(count) * 1000.0f / static_cast<float>(windowMs);
    doc["uptime_ms"] = uptimeMs;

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

bool JsonService::parseDisplayMessage(const String &json, String &message)
{
    JsonDocument doc;
    if (deserializeJson(doc, json) || !doc.is<JsonObject>())
        return false;

    JsonVariantConst value = doc["message"];
    if (!value.is<const char *>())
        return false;

    const char *text = value.as<const char *>();
    if (text == nullptr)
        return false;

    String candidate(text);
    candidate.trim();
    if (candidate.length() == 0 || candidate.length() > MQTT_MAX_DISPLAY_MESSAGE_CHARS)
        return false;

    message = candidate;
    return true;
}