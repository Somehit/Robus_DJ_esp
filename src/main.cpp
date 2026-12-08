#include <Arduino.h>
#include "protocole-message/protocole.h"
#include "liaison-mega/liaison-mega.h"
#include "radio/radio.h"
#include "protocole-message/decoder.h"
#include "ecran-yeux/yeux.h"

unsigned long dernierMessage = 0;

void setup()
{
    Serial.begin(115200);
    Serial.println("Initializing decoder...");
    //liaisonMegaInit();
    radioInit();
    Serial2.begin(9600, SERIAL_8N1, 16, 17); // RX = GPIO16, TX = GPIO17
    RobotEyes::instance().begin(40000000);
}

void loop()

{
     decoderMettreAJour();
    /*if (Serial2.available())
    {
        Serial.print("Received from Mega (HEX): ");
        while (Serial2.available())
        {
            uint8_t b = Serial2.read();

            if (b < 0x10)
                Serial.print("0"); // Leading zero for single-digit hex

            Serial.print(b, HEX);

            Serial.print(" ");
        }
        Serial.println();
    }
        */
//RobotEyes::instance().update();
}

// void loop()
// {
//     decoderMettreAJour(); // fonction qui traite les message

//     // Read what the Mega sends: '1' = music playing, '0' = not playing
//     while (Serial2.available())
//     {
//         char c = Serial2.read();

//         if (c == '1') { RobotEyes::instance().setMusicPlaying(true);  dernierMessage = millis(); }
//         if (c == '0') { RobotEyes::instance().setMusicPlaying(false); dernierMessage = millis(); }

//         Serial.print("Received from Mega: ");
//         Serial.println(c);
//     }

//     // If the Mega goes quiet for 3 seconds, assume no music
//     if (millis() - dernierMessage > 3000)
//     {
//         RobotEyes::instance().setMusicPlaying(false);
//     }

//     RobotEyes::instance().update();
// }