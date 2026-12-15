#include "../include/services/ButtonActivityService.h"
#include "../include/config/Config.h"
#include "../include/services/JsonService.h"

ButtonActivityService::ButtonActivityService(BoutonInput *const buttons[], size_t buttonCount,
                                             MqttService &mqttService)
    : buttons(buttons), buttonCount(buttonCount), mqttService(mqttService)
{
}

void ButtonActivityService::update()
{
    for (int  i = 0; i < buttonCount; ++i)
    {
        long count = 0;
        unsigned long windowMs = 0;
        if (!buttons[i]->takeActivityWindow(count, windowMs))
            continue;

        const String payload = JsonService::toButtonActivityJson(
             count, windowMs, millis());

        if (!mqttService.publish(MQTT_TOPIC_BUTTONS, payload))
        {
            Serial.printf("[APPUI] Publication MQTT impossible pour J%d (%lu appuis)\n",
                          buttons[i]->getNumber(), count);
        }
        else
        {
            Serial.printf("[APPUI] J%d : %lu appuis / %lu ms\n",
                          buttons[i]->getNumber(), count, windowMs);
        }

    }
}