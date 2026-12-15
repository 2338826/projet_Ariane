/**
 * @file main.cpp
 * @brief Point d'entrée de l'application Ariane — Itération 4.
 *
 * @details
 * Cette version introduit l'exécution de tâches périodiques non bloquantes
 * fonctionnant à des fréquences différentes.
 *
 * Deux traitements périodiques sont maintenant exécutés :
 *
 * - un diagnostic du système, déclenché toutes les 10000 ms;
 * - une DEL d'état, mise à jour toutes les 500 ms afin de produire
 *   un clignotement régulier.
 *
 * Ces traitements sont exécutés sans utiliser de délai bloquant dans
 * la boucle principale. Chaque composant détermine lui-même, à partir
 * du temps écoulé, si son traitement doit être exécuté.
 *
 * Cette approche permet au système de continuer simultanément :
 * - l'acquisition des données du capteur DHT22;
 * - la validation des observations;
 * - la diffusion des données vers les sorties;
 * - l'exécution du diagnostic périodique;
 * - la gestion de la DEL d'état.
 *
 * Architecture de cette version :
 *
 *                     ┌─────────────────────────┐
 *   DhtInput ────────>│                         │
 *                     │      Application        │──────> SerialOutput
 *                     │                         │
 *                     │  Diagnostic périodique │
 *                     │       10000 ms          │
 *                     └─────────────────────────┘
 *
 *                               +
 *
 *                     ┌─────────────────────────┐
 *                     │      StatusLedTask      │
 *                     │                         │
 *                     │    Clignotement DEL     │
 *                     │        500 ms           │
 *                     └─────────────────────────┘
 *
 * Le fichier main.cpp agit comme point de composition et ordonnanceur
 * coopératif de haut niveau de l'application.
 *
 * Il est responsable uniquement :
 * - de créer les composants principaux;
 * - de configurer leurs périodes d'exécution;
 * - d'enregistrer les entrées et les sorties;
 * - d'initialiser les composants;
 * - d'appeler régulièrement leurs méthodes update().
 *
 * Chaque composant demeure responsable de déterminer le moment où son
 * traitement périodique doit réellement être exécuté.
 *
 * @par Établissement
 * Cégep de Rivière-du-Loup
 *
 * @par Programme
 * Techniques de l'informatique
 *
 * @par Cours
 * Objets connectés - A26
 *
 * @par Projet
 * Ariane — Itération 4
 *
 * @par Concepts introduits
 * - Tâches périodiques
 * - Programmation non bloquante
 * - Ordonnancement coopératif
 * - Gestion de plusieurs intervalles d'exécution
 * - Séparation des responsabilités
 * - Exécution concurrente logique de plusieurs services
 *
 * @par Plateforme
 * - Microcontrôleur : ESP32
 * - Capteur          : DHT22
 * - DEL d'état       : GPIO configuré par STATUS_LED_PIN
 * - Framework        : Arduino
 * - Environnement    : PlatformIO
 * - Langage          : C++
 *
 * @par Composants
 * - Application   : orchestre l'acquisition, la validation, la diffusion
 *                   des observations et le diagnostic périodique.
 * - DhtInput      : acquiert les mesures physiques du capteur DHT22.
 * - DataValidator : valide les observations avant leur diffusion.
 * - SerialOutput  : transmet les observations valides vers le port série.
 * - StatusLedTask : gère le clignotement périodique de la DEL d'état.
 *
 * @par Tâches périodiques
 *
 * Diagnostic :
 * - période : DIAGNOSTIC_INTERVAL_MS;
 * - valeur configurée : 10000 ms;
 * - responsabilité : afficher périodiquement des informations permettant
 *   de vérifier l'état et le fonctionnement du système.
 *
 * DEL d'état :
 * - période : STATUS_LED_INTERVAL_MS;
 * - valeur configurée : 500 ms;
 * - responsabilité : faire clignoter une DEL afin de fournir une indication
 *   visuelle que le système continue de fonctionner.
 *
 * @par Principe d'exécution
 * La fonction loop() joue le rôle d'un ordonnanceur coopératif simple :
 *
 *   loop()
 *      |
 *      +--> app.update()
 *      |
 *      +--> statusLed.update()
 *      |
 *      +--> retour au début de loop()
 *
 * Les méthodes update() sont appelées aussi fréquemment que possible.
 * Chaque composant vérifie ensuite si son intervalle d'exécution est écoulé
 * avant d'effectuer son traitement.
 *
 * Cette approche permet à plusieurs tâches ayant des périodes différentes
 * de fonctionner simultanément sans suspendre l'exécution du programme.
 *
 * @par Contraintes d'exécution
 * La méthode loop() doit demeurer non bloquante.
 *
 * Aucun delay() ne doit être utilisé pour gérer les tâches périodiques.
 * La planification doit être réalisée à partir du temps écoulé, notamment
 * à l'aide de millis() ou d'un mécanisme équivalent.
 *
 * Une méthode update() doit s'exécuter rapidement et retourner le contrôle
 * à la boucle principale afin de ne pas retarder les autres composants.
 *
 * La fréquence d'acquisition du DHT22 doit également respecter les limites
 * imposées par le capteur.
 *
 * @par Évolutivité
 * Le principe introduit dans cette itération permet d'ajouter ultérieurement
 * d'autres tâches périodiques possédant leurs propres intervalles
 * d'exécution sans modifier le fonctionnement général de la boucle
 * principale.
 *
 * Des services comme la surveillance des communications, l'affichage,
 * l'envoi de données ou la vérification de l'état du système pourront
 * utiliser le même modèle begin()/update().
 *
 * @note
 * Cette itération introduit un modèle d'exécution coopératif basé sur
 * des appels fréquents à update(). Il ne s'agit pas de tâches parallèles
 * exécutées simultanément par le processeur, mais de traitements courts
 * exécutés successivement sans blocage.
 *
 * @author Alain Dubé
 * @version 0.4.1
 * @date 2026-08-21
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#include "../include/config/Config.h"
#include "../include/core/Application.h"
#include "../include/inputs/DhtInput.h"
#include "../include/inputs/BoutonInput.h"
#include "../include/outputs/SerialOutput.h"
#include "../include/tasks/StatusLedTask.h"
#include "../include/outputs/OledOutput.h"
#include "../include/services/DisplayService.h"
#include "../include/services/SystemStateService.h"
#include "../include/services/WifiService.h"
#include "../include/services/MqttService.h"
#include "../include/outputs/MqttOutput.h"
#include "../include/services/JsonService.h"
#include "../include/services/ButtonActivityService.h"
#include "../include/services/BuzzerService.h"
#include "../include/services/CommandRouter.h"
#include "../include/config/secret.h"

DhtInput dhtInput(
    "dht22",
    DHT_PIN,
    DHT_TYPE,
    DHT_INTERVAL_MS);

// BoutonInput boutonJ1("boutonJ1", BOUTONJ1, 1);
// BoutonInput boutonJ2("boutonJ2", BOUTONJ2, 2);
BoutonInput boutonJ3("boutonJ3", BOUTONJ3, 3);

SerialOutput serialOutput;

StatusLedTask statusLed(
    STATUS_LED_PIN,
    STATUS_LED_INTERVAL_MS);
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DisplayService displayService(oled);
OledOutput oledOutput(displayService);

SystemStateService systemStateService(ALERTEHUMIDITY, CRITICALHUMIDITY);
WifiService wifiService;
MqttService mqttService(wifiService, MQTT_HOST, MQTT_PORT, MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD, MQTT_TOPIC_COMMANDS);
BuzzerService buzzerService(
    BUZZER_PIN,
    BUZZER_FREQUENCY_HZ);
CommandRouter commandRouter(
    buzzerService,
    BUZZER_DEFAULT_DURATION_MS,
    BUZZER_MAX_DURATION_MS);

MqttOutput mqttOutput(mqttService, systemStateService, MQTT_TOPIC);

BoutonInput *buttonInputs[] = { &boutonJ3};
ButtonActivityService buttonActivityService(
    buttonInputs,
    sizeof(buttonInputs) / sizeof(buttonInputs[0]),
    mqttService);

Application app(DIAGNOSTIC_INTERVAL_MS, systemStateService);
void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    if (strcmp(topic, MQTT_TOPIC_MESSAGES) == 0)
    {
        if (length == 0 || length > MQTT_MAX_DISPLAY_MESSAGE_CHARS)
        {
            Serial.println("[MESSAGE] Message vide ou trop long : ignore");
            return;
        }

        String message;
        message.reserve(length);
        for (unsigned int i = 0; i < length; i++)
            message += static_cast<char>(payload[i]);

        String displayMessage;
        if (JsonService::parseDisplayMessage(message, displayMessage))
        {
            displayService.setRemoteMessage(displayMessage);
            Serial.printf("[MESSAGE] Nouveau message : %s\n", displayMessage.c_str());
        }
        else
        {
            Serial.println("[MESSAGE] JSON ou champ message invalide : ignore");
        }
        return;
    }
    if (strcmp(topic, MQTT_TOPIC_COMMANDS) != 0)
    {
        Serial.printf("[MQTT] Topic inattendu ignore : %s\n", topic);
        return;
    }
    // Refuser un message vide
    if (length == 0)
    {
        Serial.printf("[MQTT] Message vide recu sur %s : ignore\n", topic);
        return;
    }
    if (length > MQTT_MAX_COMMAND_BYTES)
    {
        Serial.printf("[MQTT] Message trop long sur %s : %u octets (max %d) : ignore\n",
                      topic, length, MQTT_MAX_COMMAND_BYTES);
        return;
    }

    String message;
    message.reserve(length);
    for (unsigned int i = 0; i < length; i++)
    {
        message += static_cast<char>(payload[i]);
    }
    const CommandResult result =
        commandRouter.handle(message);

    const String ack = JsonService::toAckJson(result.command, result.success, result.message);
    mqttService.publish(MQTT_TOPIC_ACKS, ack);
}

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);
    Wire.begin();

    app.addInput(&dhtInput);
    // app.addInput(&boutonJ1);
    // app.addInput(&boutonJ2);
    app.addInput(&boutonJ3);

    app.addOutput(&serialOutput);
    app.addOutput(&oledOutput);
    app.addOutput(&mqttOutput);

    wifiService.begin();
    mqttService.begin(mqttCallback);
    buzzerService.begin();

    app.begin();
    statusLed.begin();

    Serial.println("Ariane V4 - Taches periodiques et architecture non bloquante");
}

void loop()
{
    wifiService.update();
    mqttService.update();
    app.update();
    buttonActivityService.update();
    statusLed.update();
    buzzerService.update();
}