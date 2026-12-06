#include "../include/config/Config.h"
#include "../include/services/DisplayService.h"
#include <Arduino.h>

DisplayService::DisplayService(Adafruit_SSD1306 &display)
    : display(display), ready(false)
{
}

void DisplayService::begin()
{
    ready = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

    if (!ready)
    {
        Serial.printf("erreur de lecture ");
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);

    Serial.printf("READY ");

    display.display();
}

bool DisplayService::isready()
{
    return ready;
}

void DisplayService::showMessage(const String &line1, const String &line2)
{
    if (!ready)
        return;

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(line1);
    display.println(line2);
    display.display();
}
void DisplayService::showObservation(const SensorData &data)
{
    if (!ready)
        return;

    display.clearDisplay();
    display.setCursor(0, 4);
    display.print("Ariane");
    display.drawFastHLine(0, 14, display.width(), SSD1306_WHITE);

    display.setCursor(0, 20);
    display.print("Source: ");
    display.println(data.getSource());
    display.print("Type: ");
    display.println(data.getType());
    display.print("Valeur: ");
    display.print(data.getValue(), 2);
    display.print(" ");
    display.println(data.getUnit());

    display.display();
}