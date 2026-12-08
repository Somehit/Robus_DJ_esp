#include "protocole.h"


uint8_t calculerChecksum(const Message &message){
    const uint8_t *octets = (const uint8_t *)&message;
    uint8_t resultat = 0;

    for (uint8_t i = 0; i < sizeof(Message) - 1; i++) {
        resultat ^= octets[i];
    }
    return resultat;
}
Message creerMessage(uint8_t type, const uint8_t *donnees, uint8_t taille){
        static uint8_t compteur = 0;   // "static" : garde sa valeur entre deux appels

    Message message = {};          // tout à 0 au départ
    message.debut    = OCTET_DEBUT;
    message.version  = VERSION_PROTOCOLE;
    message.sequence = compteur++;
    message.type     = type;

    if (taille > TAILLE_CONTENU) taille = TAILLE_CONTENU;   // sécurité
    for (uint8_t i = 0; i < taille; i++) {
        message.contenu[i] = donnees[i];
    }

    message.checksum = calculerChecksum(message);   // toujours en dernier
    return message;
}

bool messageValide(const Message &message){
    if (message.debut != OCTET_DEBUT)          return false;
    if (message.version != VERSION_PROTOCOLE)  return false;
    if (message.checksum != calculerChecksum(message)) return false;
    return true;
}

void envoyerMessage(Stream &port, const Message &message){
    port.write((const uint8_t *)&message, sizeof(Message));
}
bool lireMessage(Stream &port, Message &sortie){
      static uint8_t tampon[sizeof(Message)];
    static uint8_t position = 0;

    Serial.println((int)port.available(), HEX);
    while (port.available() > 0) {
        uint8_t octet = port.read();
        Serial.print("Read byte: ");
        Serial.println(octet, HEX);

        // Tant qu'on n'a pas vu l'octet de début, on ignore tout
        if (position == 0 && octet != OCTET_DEBUT) continue;

        tampon[position] = octet;
        position++;

        // Message complet ?
        if (position == sizeof(Message)) {
            position = 0;   // on repart à zéro pour le prochain

            Message recu;
            memcpy(&recu, tampon, sizeof(Message));
            Serial.print("Received message (HEX): ");
            for (size_t i = 0; i < sizeof(Message); i++) {
                Serial.print(tampon[i], HEX);
                Serial.print(" ");
            }

            if (messageValide(recu)) {
                sortie = recu;
                return true;
            }
            // Invalide : on le jette et on recherche un 0xAA
        }
    }
    return false;
}
