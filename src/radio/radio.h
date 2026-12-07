#ifndef RADIO_H
#define RADIO_H

#include <stdint.h>
#include "../protocole-message/protocole.h"   // pour le type Message

// Adresse MAC de l'ESP de la manette (à remplacer par la vraie)
const uint8_t MAC_MANETTE[6] = {0x24, 0x6F, 0x28, 0x00, 0x00, 0x00};

// Nombre de messages que la file peut garder en attente
const uint8_t TAILLE_FILE_RADIO = 8;

void radioInit();
bool radioLireMessage(Message &sortie);
bool radioEnvoyerMessage(const Message &message);

#endif
