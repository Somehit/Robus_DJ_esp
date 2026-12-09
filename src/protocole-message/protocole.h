#ifndef PROTOCOLE_H
#define PROTOCOLE_H

#include <Arduino.h> // Stream, memcpy, uint8_t

const uint8_t VERSION_PROTOCOLE = 2;
const uint8_t OCTET_DEBUT = 0xAA;
const uint32_t VITESSE_UART = 115200;
const uint8_t TAILLE_CONTENU = 6;

enum TypeMessage : uint8_t
{
    TYPE_VOLUME = 1, // valeur du volume
    TYPE_UP_VOLUME = 2,
    TYPE_DOWN_VOLUME = 3,
    TYPE_NEXT_SONG = 4,
    TYPE_PREVIOUS_SONG = 5,
    TYPE_SELECT_SONG = 6, // numero de chanson 1-32
    TYPE_PAUSE_PLAY = 7,  // 0=play 1=pause
    TYPE_SWITCH_MODE = 8, // 0=auto 1=manuel
    TYPE_MOVEMENT = 9,    // 0=rien 1=avance 2=recul 3=gauche 4=droite
    TYPE_MOVEMENT_MODE = 10,
    TYPE_STOP_URGENCE = 11,
    TYPE_ETAT_MUSIQUE = 12,
    TYPE_SLOT_1 = 13, // on ajoute en plus au cas ou
    TYPE_SLOT_2 = 14,
    TYPE_SLOT_3 = 15,
};

// ---------- Le message ----------
// "packed" : le compilateur n'ajoute aucun octet de remplissage
struct __attribute__((packed)) Message
{
    uint8_t debut;                   // toujours OCTET_DEBUT
    uint8_t version;                 // VERSION_PROTOCOLE
    uint8_t sequence;                // compteur 0-255
    uint8_t type;                    // une valeur de TypeMessage
    uint8_t contenu[TAILLE_CONTENU]; // sens selon le type
    uint8_t checksum;                // XOR de tous les octets précédents
};

uint8_t calculerChecksum(const Message &message);
bool messageValide(const Message &message);
Message creerMessage(uint8_t type, const uint8_t *donnees, uint8_t taille);
void envoyerMessage(Stream &port, const Message &message);
bool lireMessage(Stream &port, Message &sortie);

#endif
