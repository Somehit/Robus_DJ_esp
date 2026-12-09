#include <Arduino.h>
#include "protocole-message/protocole.h"
#include "radio/radio.h"
#include "ecran-yeux/yeux.h"

// Liaison avec la Mega
HardwareSerial &mega = Serial2;
const uint8_t PIN_RX_MEGA = 16;
const uint8_t PIN_TX_MEGA = 17;

// Si le message parle de la musique, on met les yeux à jour
void regarderMusique(const Message &message)
{
    if (message.type == TYPE_ETAT_MUSIQUE) {
        yeuxEtatMusique(message.contenu[0]);
    }
}

void setup()
{
    Serial.begin(115200);
    mega.begin(VITESSE_UART, SERIAL_8N1, PIN_RX_MEGA, PIN_TX_MEGA);
    radioInit();
    yeuxInit();
}

void loop()
{
    Message message;

    // 1. Mega -> manette
    while (lireMessage(mega, message)) {
        regarderMusique(message);
    }

    // 2. Manette -> Mega
    while (radioLire(message)) {
        Serial.printf("[RADIO] seq=%u type=%u contenu=", message.sequence, message.type);
        for (int i = 0; i < TAILLE_CONTENU; i++) {
            Serial.printf(" %02X", message.contenu[i]);
        }
        Serial.println();

        regarderMusique(message);
        envoyerMessage(mega, message);
    }

    // 3. Animation des yeux
    yeuxMettreAJour();
}
