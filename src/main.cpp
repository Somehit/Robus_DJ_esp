#include <Arduino.h>
#include "protocole-message/protocole.h"
#include "liaison-mega/liaison-mega.h"
#include "radio/radio.h"
#include "protocole-message/decoder.h"



void setup()
{
    Serial.begin(115200);
    liaisonMegaInit();
    radioInit();
}

void loop()
{
    decoderMettreAJour(); // fonction qui traite les message
}
