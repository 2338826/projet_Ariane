#include "../include/outputs/MqttOutput.h"
#include "../include/services/JsonService.h"
#include "../include/config/Config.h"

MqttOutput::MqttOutput(MqttService &mqttService, SystemStateService &stateService, const char *topic)
    : mqttService(mqttService), stateService(stateService), topic(topic)
{
}
void MqttOutput::begin()
{
}
bool MqttOutput::send(const SensorData &data)
{
    if (data.getType() == TYPE_BOUTON)
    {
        return mqttService.publish(MQTT_TOPIC_BUTTONS, JsonService::toButtonJson(data));
    }

    if (!mqttService.isConnected())
    {

        return false;
    }

    JsonService jsonService;
    String json = jsonService.toJson(data, stateService.getStateName());
    bool ok = mqttService.publish(topic, json);

    return ok;
}
String MqttOutput::getName() const
{
    return "MQTT";
}