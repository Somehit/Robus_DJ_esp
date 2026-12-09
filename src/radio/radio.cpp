#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "radio.h"

// Les messages reçus arrivent dans une autre tâche (celle du Wi-Fi).
// On les met dans cette file, et loop() vient les chercher avec radioLire().
static QueueHandle_t fileRadio = nullptr;
const uint8_t TAILLE_FILE_RADIO = 8;

static void recevoir(const uint8_t *donnees, int taille)
{
    if (taille != sizeof(Message)) return;      // pas un message de notre protocole

    Message message;
    memcpy(&message, donnees, sizeof(Message));
    if (!messageValide(message)) return;        // abîmé ou mauvaise version

    if (message.type == TYPE_STOP_URGENCE) {
        xQueueSendToFront(fileRadio, &message, 0);  // passe avant tous les autres
    } else {
        xQueueSend(fileRadio, &message, 0);
    }
}

// Debug : affiche tout ce qui arrive par ESP-NOW (adresse, taille, octets en hex).
static void afficherRecu(const uint8_t *mac, const uint8_t *donnees, int taille)
{
    // ESP-NOW n'a pas de vraie connexion : on considère la manette "connectée"
    // dès qu'on reçoit son premier paquet.
    static bool manetteConnectee = false;
    if (!manetteConnectee && memcmp(mac, MAC_MANETTE, 6) == 0) {
        manetteConnectee = true;
        Serial.println("[ESP-NOW] manette connectee (premier paquet recu)");
    }

    Serial.printf("[ESP-NOW] recu de %02X:%02X:%02X:%02X:%02X:%02X (%d octets) :",
                  mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], taille);
    for (int i = 0; i < taille; i++) {
        Serial.printf(" %02X", donnees[i]);
    }
    Serial.println();
}

// La signature du callback ESP-NOW a changé entre les versions 2 et 3 du
// core Arduino ESP32. Les deux versions appellent simplement recevoir().
#if ESP_ARDUINO_VERSION_MAJOR >= 3
static void quandRecu(const esp_now_recv_info_t *info, const uint8_t *donnees, int taille)
{
    afficherRecu(info->src_addr, donnees, taille);
    recevoir(donnees, taille);
}
#else
static void quandRecu(const uint8_t *mac, const uint8_t *donnees, int taille)
{
    afficherRecu(mac, donnees, taille);
    recevoir(donnees, taille);
}
#endif

void radioInit()
{
    fileRadio = xQueueCreate(TAILLE_FILE_RADIO, sizeof(Message));

    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK) {
        Serial.println("Erreur : ESP-NOW n'a pas démarré");
        return;
    }

    Serial.print("[ESP-NOW] adresse MAC de cet ESP : ");
    Serial.println(WiFi.macAddress());
    Serial.printf("[ESP-NOW] canal Wi-Fi : %d\n", WiFi.channel());

    esp_now_peer_info_t manette = {};
    memcpy(manette.peer_addr, MAC_MANETTE, 6);
    manette.channel = 0;
    manette.encrypt = false;
    if (esp_now_add_peer(&manette) == ESP_OK) {
        Serial.printf("[ESP-NOW] manette ajoutee comme pair : %02X:%02X:%02X:%02X:%02X:%02X\n",
                      MAC_MANETTE[0], MAC_MANETTE[1], MAC_MANETTE[2],
                      MAC_MANETTE[3], MAC_MANETTE[4], MAC_MANETTE[5]);
    } else {
        Serial.println("Erreur : impossible d'ajouter la manette comme pair");
    }

    esp_now_register_recv_cb(quandRecu);
}

bool radioLire(Message &sortie)
{
    return xQueueReceive(fileRadio, &sortie, 0) == pdTRUE;   // 0 = ne pas attendre
}

bool radioEnvoyer(const Message &message)
{
    return esp_now_send(MAC_MANETTE, (const uint8_t *)&message, sizeof(Message)) == ESP_OK;
}
