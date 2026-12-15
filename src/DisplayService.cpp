#include "../include/config/Config.h"
#include "../include/services/DisplayService.h"
#include <Arduino.h>
#include "../include/assets/Icon.h"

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

    if (ready)
        drawWaitingMessage();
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

    drawDisplayValue();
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

    drawDisplayValue();

    display.display();

}
void DisplayService::setDisplayValue(int value)
{
    displayValue = value;
    if (!ready)
        return;
    if (remoteMessageReceived)
    {
        drawRemoteMessage();
        return;
    }
    drawDisplayValue();
    display.display();
}

void DisplayService::setRemoteMessage(const String &message)
{
    remoteMessage = message;
    remoteMessageReceived = true;
    drawRemoteMessage();
}

void DisplayService::drawWaitingMessage()
{
    if (!ready)
        return;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);
    display.setCursor(0, 0);
    display.println("Message IoT");
    display.drawFastHLine(0, 12, display.width(), SSD1306_WHITE);
    display.setCursor(0, 24);
    display.println("En attente...");
    display.display();
}

void DisplayService::drawRemoteMessage()
{
    if (!ready)
        return;

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(true);
    display.setCursor(0, 0);
    display.println("Message IoT");
    display.drawBitmap(110, 0, iconActivity,
                       ICON_ACTIVITY_WIDTH, ICON_ACTIVITY_HEIGHT, SSD1306_WHITE);
    display.drawFastHLine(0, 17, display.width(), SSD1306_WHITE);
    display.setCursor(0, 23);
    display.print(remoteMessage);
    display.display();
}

void DisplayService::drawDisplayValue()
{
    // Efface uniquement la zone du bas
    display.fillRect(0, 47, display.width(), 17, SSD1306_BLACK);
    display.drawFastHLine(0, 46, display.width(), SSD1306_WHITE);

    // Icône fournie
    display.drawBitmap(0, 48, iconActivity,
                       ICON_ACTIVITY_WIDTH, ICON_ACTIVITY_HEIGHT, SSD1306_WHITE);

    // Valeur reçue de Grafana, en grand
    display.setTextSize(2);
    display.setCursor(22, 49);
    display.print(displayValue >= 0 ? String(displayValue) : String("--"));

    // Petite étiquette pour dire d'où vient la valeur
    display.setTextSize(1);
    display.setCursor(84, 53);
    display.print("Grafana");
}