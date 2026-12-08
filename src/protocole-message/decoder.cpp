#include <Arduino.h>
#include "decoder.h"
#include "../protocole-message/protocole.h"
#include "../radio/radio.h"
#include "ecran-yeux/yeux.h"


// Décide quoi faire d'un message venu de la manette.
// "static" : cette fonction n'est visible que dans ce fichier.
static void traiterMessageManette(const Message &message)
{
    if(message.type == TYPE_ETAT_MUSIQUE){
        RobotEyes::instance().setMusicPlaying(message.contenu[0]);
    }
    envoyerMessage(Serial2, message);
}

void decoderMettreAJour()
{
    Message message;

// 2. Mega → manette (et yeux sur l'ESP32)
    while (lireMessage(Serial2, message)) {
        if (message.type == TYPE_ETAT_MUSIQUE) {
            Serial.print("Received TYPE_ETAT_MUSIQUE message from Mega: ");
            RobotEyes::instance().setMusicPlaying(message.contenu[0]);
        }
        radioEnvoyerMessage(message);
    }

    // 1. Manette → Mega : on vide la file radio
    while (radioLireMessage(message)) {
        Serial.print("Received from radio (HEX): ");
        traiterMessageManette(message);
    }


}
