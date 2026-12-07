 #ifndef PROTOCOLE_H
#define PROTOCOLE_H

#include <Arduino.h>

const uint8_t  VERSION_PROTOCOLE = 1;
const uint8_t  OCTET_DEBUT       = 0xAA;
const uint32_t VITESSE_UART      = 115200;
const uint8_t  TAILLE_CONTENU    = 6;

// ---------- Types de messages ----------
// ": uint8_t" force l'enum à 1 octet sur toutes les cartes
enum TypeMessage : uint8_t {
    TYPE_VOLUME        = 1,
    TYPE_CHANSON       = 2,
    TYPE_MOUVEMENT     = 3,
    TYPE_CHOREGRAPHIE  = 4,
    TYPE_BRAS          = 5,
    TYPE_MODE          = 6,
    TYPE_ARRET_URGENCE = 7,
    TYPE_ETAT_MUSIQUE  = 8
};

// ---------- Le message ----------
// "packed" : le compilateur n'ajoute aucun octet de remplissage
struct __attribute__((packed)) Message {
    uint8_t debut;                    // toujours OCTET_DEBUT
    uint8_t version;                  // VERSION_PROTOCOLE
    uint8_t sequence;                 // compteur 0-255
    uint8_t type;                     // une valeur de TypeMessage
    uint8_t contenu[TAILLE_CONTENU];  // sens selon le type
    uint8_t checksum;                 // XOR de tous les octets précédents
};;

uint8_t calculerChecksum(const Message &message);
bool    messageValide(const Message &message);
Message creerMessage(uint8_t type, const uint8_t *donnees, uint8_t taille);
void    envoyerMessage(Stream &port, const Message &message);
bool    lireMessage(Stream &port, Message &sortie);



#endif
