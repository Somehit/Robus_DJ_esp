#include <Arduino.h>
#include "decoder.h"
#include "../protocole-message/protocole.h"
#include "../radio/radio.h"

// Décide quoi faire d'un message venu de la manette.
// "static" : cette fonction n'est visible que dans ce fichier.
static void traiterMessageManette(const Message &message)
{
    envoyerMessage(Serial2, message);
}

void decoderMettreAJour()
{
    Message message;

    // 1. Manette → Mega : on vide la file radio
    while (radioLireMessage(message)) {
        traiterMessageManette(message);
    }

    // 2. Mega → manette : on relaie chaque message complet reçu sur l'UART
    while (lireMessage(Serial2, message)) {
        radioEnvoyerMessage(message);
    }
}
