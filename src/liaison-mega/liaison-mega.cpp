#include "liaison-mega.h"
#include "../protocole-message/protocole.h"
#include <Arduino.h>


void liaisonMegaInit(){
    Serial2.begin(VITESSE_UART, SERIAL_8N1, PIN_RX_MEGA, PIN_TX_MEGA);
}
