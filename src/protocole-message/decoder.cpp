#include <Arduino.h>
#include "decoder.h"
#include "../protocole-message/protocole.h"
#include "../radio/radio.h"

// Décide quoi faire d'un message venu de la manette.
// "static" : cette fonction n'est visible que dans ce fichier.
static void traiterMessageManette(const Message &message)
{
    switch (message.type) {

        case TYPE_BRAS:
            //fonction_bras


            // Si l'équipe décide que les bras sont branchés sur l'ESP,
            // appeler ici la fonction des bras avec message.contenu[0] (n° du mouvement)
            // au lieu de transmettre à la
            break;

        default:
            // Tous les autres types sont pour la Mega : on transmet tel quel
            envoyerMessage(Serial2, message);
            break;
    }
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
