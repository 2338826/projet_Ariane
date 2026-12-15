#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "../models/SensorData.h"

class DisplayService
{
private:
    Adafruit_SSD1306 &display;
    bool ready;
    int displayValue = -1; // -1 = aucune valeur reçue
    bool remoteMessageReceived = false;
    String remoteMessage;
    void drawDisplayValue();
    void drawWaitingMessage();
    void drawRemoteMessage();

public:
    DisplayService(Adafruit_SSD1306 &display);

    void begin();
    bool isready();
    void showMessage(const String &line1, const String &line2);
    void showObservation(const SensorData &data);
    void setDisplayValue(int value);
    void setRemoteMessage(const String &message);
};