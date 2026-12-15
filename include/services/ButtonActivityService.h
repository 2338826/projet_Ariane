#pragma once

#include <stddef.h>
#include "../inputs/BoutonInput.h"
#include "MqttService.h"

class ButtonActivityService
{
private:
    BoutonInput *const *buttons;
    size_t buttonCount;
    MqttService &mqttService;

public:
    ButtonActivityService(BoutonInput *const buttons[], size_t buttonCount,
                          MqttService &mqttService);
    void update();
};