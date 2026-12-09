// Radio ESP-NOW avec la manette.
#pragma once

#include "../protocole-message/protocole.h"

// Adresse MAC de l'ESP de la manette
const uint8_t MAC_MANETTE[6] = {0x28, 0x05, 0xA5, 0xE3, 0x07, 0x2C};

void radioInit();

// Donne le prochain message reçu de la manette. false s'il n'y en a pas.
bool radioLire(Message &sortie);

// Envoie un message à la manette. false si ESP-NOW a refusé.
bool radioEnvoyer(const Message &message);
