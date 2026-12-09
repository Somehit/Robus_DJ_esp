// Les deux yeux du robot (2 écrans ronds GC9A01A, 240x240).
//
//  - musique qui joue -> yeux contents (^ ^), deux images qui alternent
//  - sinon            -> yeux normaux qui clignent de temps en temps
//
// Les images viennent de frames/*.png, converties par tools/png_to_frames.py.
#pragma once

#include <stdint.h>

void yeuxInit();

// À appeler avec contenu[0] d'un message TYPE_ETAT_MUSIQUE
void yeuxEtatMusique(uint8_t etat);

// À appeler à chaque tour de loop()
void yeuxMettreAJour();
