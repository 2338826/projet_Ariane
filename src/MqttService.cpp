#include "../include/services/MqttService.h"
#include "../include/config/Config.h"

MqttService::MqttService(WifiService &wifi, const char *broker, uint16_t port,
                         const char *clientId, const char *username, const char *password, const char *commandTopic)
    : wifi(wifi), client(wifiClient), broker(broker), port(port),
      clientId(clientId), username(username), password(password), commandTopic(commandTopic)
{
}

void MqttService::begin(MqttCallback callback)
{
    client.setServer(broker, port);
    client.setSocketTimeout(2);
    client.setBufferSize(512);
    client.setCallback(callback);
}

void MqttService::update()
{
    bool connected = client.connected();

    if (connected && !wasConnected)
    {
        Serial.println("[MQTT] Connecte au broker");
    }
    else if (!connected && wasConnected)
    {
        Serial.println("[MQTT] Connexion perdue");
    }
    wasConnected = connected;

    if (connected)
    {
        client.loop();
        return;
    }

    if (!wifi.isconnected())
        return;

    if (millis() - lastAttemptMs >= MQTT_RETRY_INTERVAL_MS)
    {
        lastAttemptMs = millis();

        connectAndSubscribe();
    }
}

bool MqttService::publish(const char *topic, const String payload)
{
    if (!client.connected())
        return false;
    return client.publish(topic, payload.c_str());
}

bool MqttService::isConnected()
{
    return client.connected();
}
bool MqttService::connectAndSubscribe()
{
    Serial.println("[MQTT] Tentative de connexion au broker...");

    if (!client.connect(clientId, username, password))
    {
        Serial.printf("[MQTT] Echec de connexion, state = %d\n", client.state());
        return false;
    }
    if (!client.subscribe(commandTopic))
    {
        Serial.printf("[MQTT] Echec de l'abonnement a %s, nouvelle tentative plus tard\n", commandTopic);
        client.disconnect(); // connexion pas considérée comme rétablie
        return false;
    }

    if (!client.subscribe(MQTT_TOPIC_MESSAGES))
    {
        Serial.printf("[MQTT] Echec de l'abonnement a %s, nouvelle tentative plus tard\n", MQTT_TOPIC_MESSAGES);
        client.disconnect(); // connexion pas considérée comme rétablie
        return false;
    }
    if (!client.subscribe(MQTT_TOPIC_DISPLAY))
    {
        Serial.printf("[MQTT] Echec de l'abonnement a %s, nouvelle tentative plus tard\n", MQTT_TOPIC_DISPLAY);
        client.disconnect(); // connexion pas considérée comme rétablie
        return false;
    }

    Serial.printf("[MQTT] Abonne a %s\n", MQTT_TOPIC_DISPLAY);
    client.subscribe("ariane/station01/test");
    return true;
}