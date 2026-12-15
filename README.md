# Ariane - Base V1 CPP

Première itération du projet Ariane avec des interfaces.

## Objectifs

- Présenter une architecture orientée objet propre;
- Séparer les déclarations et les implémentations;
- Introduire les interfaces;
- Utiliser le polymorphisme;
- Utiliser des entrées simulées;
- Utiliser une sortie série;
- Garder une boucle non bloquante.

## Contenu

Cette version contient :

- `SensorData`
- `IInputSource`
- `IOutputTarget`
- `MockInput`
- `SerialOutput`
- `Application`

## Compilation

```bash
pio run
```

## Moniteur série

```bash
pio device monitor
```

## Activité des boutons et message OLED (examen sommatif)

- Les boutons J1, J2 et J3 sont lus sans attente bloquante et débouncés.
- Chaque nouvel appui est compté une seule fois; un appui maintenu ne répète pas le comptage.
- Une fenêtre de mesure de 5 000 ms est gérée avec `millis()`. À chaque fin de fenêtre, chaque bouton publie un rapport JSON sur `ariane/station01/buttons` avec `button`, `count`, `window_ms`, `rate_per_sec` et `uptime_ms`.
- L’ESP32 écoute `ariane/station01/display`. Un objet JSON valide contenant un champ `message` texte non vide (maximum 72 caractères) actualise l’OLED. Les messages invalides sont ignorés et ne remplacent pas le dernier message accepté.
- L’OLED affiche « En attente… » avant le premier message accepté, puis le texte reçu accompagné du bitmap d’activité fourni.

### Câblage et vérification

Les entrées sont configurées en `INPUT_PULLUP` et actives à l’état bas. Les GPIO 35, 36 et 39 de l’ESP32 ne disposent pas de pull-up interne : chaque bouton utilisé sur ces broches doit donc avoir une résistance pull-up externe adaptée au montage.

Après compilation et transfert, vérifier au moniteur série puis avec Node-RED que :

1. un appui bref augmente le compteur d’une unité et un appui maintenu ne le répète pas;
2. un rapport est émis à chaque fenêtre de cinq secondes, y compris les fenêtres à zéro appui;
3. `rate_per_sec` correspond à `count / (window_ms / 1000)`;
4. un JSON valide publié sur le topic d’affichage apparaît sur l’OLED;
5. un JSON invalide ou un champ `message` vide laisse l’écran inchangé.

La publication MQTT est tentée à la fin de chaque fenêtre; les rapports ne sont pas mis en file si le broker est déconnecté. La configuration des nœuds Node-RED, l’écriture InfluxDB, les panneaux et formulaires Grafana ainsi que les captures de démonstration doivent être vérifiés dans les services réels du projet.

# ce qui ne fonctionne pas 
le message retour de grafana ne fonctionne pas 
