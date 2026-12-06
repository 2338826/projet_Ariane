#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "WifiService.h"

using MqttCallback = void (*)(char *, byte *, unsigned int);

class MqttService
{
private:
    WifiService &wifi;
    WiFiClient wifiClient;
    PubSubClient client;

    const char *broker;
    uint16_t port;
    const char *clientId;

    const char *username;
    const char *password;

    unsigned long lastAttemptMs = 0;
    bool wasConnected = false;

    const char *commandTopic;

    bool connectAndSubscribe();

public:
    MqttService(WifiService &wifi, const char *broker, uint16_t port,
                const char *clientId, const char *username, const char *password, const char *commandTopic);

    void begin(MqttCallback callback);
    void update();
    bool publish(const char *topic, const String payload);
    bool isConnected();
};