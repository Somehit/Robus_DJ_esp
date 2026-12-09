#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include "yeux.h"
#include "yeux_frames.h"

// ---------- Branchements ----------
const int PIN_SCK = 18;
const int PIN_MOSI = 23;
const int PIN_DC = 22;       // partagé par les deux écrans
const int PIN_RST = 21;      // partagé par les deux écrans
const int PIN_CS_GAUCHE = 4; // si les yeux sont inversés sur le robot,
const int PIN_CS_DROIT = 5;  // échanger ces deux numéros

// Valeur de contenu[0] (TYPE_ETAT_MUSIQUE) qui veut dire "la musique joue"
const uint8_t MUSIQUE_JOUE = 2;

// ---------- Réglages de l'animation ----------
// Un clignement : chaque image, et combien de temps on la garde (en ms).
// 0 = on passe à la suivante tout de suite (dessiner prend déjà ~25 ms).
const YeuxFrame CLIGNEMENT[] = {FR_BLINK1, FR_BLINK2, FR_CLOSED, FR_BLINK2, FR_BLINK1};
const unsigned long DUREE_CLIGNEMENT[] = {0, 0, 70, 0, 0};
const int NB_CLIGNEMENT = sizeof(CLIGNEMENT) / sizeof(CLIGNEMENT[0]);

const unsigned long DUREE_IMAGE_CONTENTE = 350; // les 2 images contentes alternent

// ---------- État ----------
static Adafruit_GC9A01A ecranGauche(&SPI, PIN_DC, PIN_CS_GAUCHE, -1);
static Adafruit_GC9A01A ecranDroit(&SPI, PIN_DC, PIN_CS_DROIT, -1);

enum Humeur
{
    AUCUNE,
    NORMALE,
    CONTENTE
};

static Humeur humeur = AUCUNE; // AUCUNE : rien n'est encore affiché
static uint8_t etatMusique = 0;

static YeuxFrame imageActuelle = FR_IDLE;
static unsigned long debutImage = 0; // quand l'image actuelle a été dessinée
static unsigned long dureeImage = 0; // combien de temps la garder
static int etapeClignement = -1;     // -1 = pas en train de cligner

// ---------- Dessin ----------

// Les images sont plus petites que l'écran : on les centre.
const int X_IMAGE = (240 - YEUX_FRAME_W) / 2;
const int Y_IMAGE = (240 - YEUX_FRAME_H) / 2;

// L'image est en flash. On l'envoie par bandes de quelques lignes,
// en passant par ce petit tampon en RAM (~4,9 Ko).
const int LIGNES_PAR_BANDE = 12;
static uint16_t bande[YEUX_FRAME_W * LIGNES_PAR_BANDE];

// miroir = true : l'image est retournée gauche/droite
static void dessiner(Adafruit_GC9A01A &ecran, YeuxFrame image, bool miroir)
{
    const uint16_t *pixels = YEUX_FRAMES[image];

    for (int y = 0; y < YEUX_FRAME_H; y += LIGNES_PAR_BANDE)
    {
        int lignes = min(LIGNES_PAR_BANDE, YEUX_FRAME_H - y);

        for (int l = 0; l < lignes; l++)
        {
            const uint16_t *source = pixels + (y + l) * YEUX_FRAME_W;
            uint16_t *dest = bande + l * YEUX_FRAME_W;
            for (int x = 0; x < YEUX_FRAME_W; x++)
            {
                dest[x] = miroir ? source[YEUX_FRAME_W - 1 - x] : source[x];
            }
        }
        ecran.drawRGBBitmap(X_IMAGE, Y_IMAGE + y, bande, YEUX_FRAME_W, lignes);
    }
}

// Affiche la même image sur les deux yeux (l'œil gauche en miroir)
// et la garde à l'écran pendant "duree" ms.
static void afficher(YeuxFrame image, unsigned long duree)
{
    dessiner(ecranGauche, image, true);
    dessiner(ecranDroit, image, false);
    imageActuelle = image;
    debutImage = millis();
    dureeImage = duree;
}

// ---------- Fonctions publiques ----------

void yeuxInit()
{
    // Les deux écrans désactivés pendant le démarrage
    pinMode(PIN_CS_GAUCHE, OUTPUT);
    pinMode(PIN_CS_DROIT, OUTPUT);
    digitalWrite(PIN_CS_GAUCHE, HIGH);
    digitalWrite(PIN_CS_DROIT, HIGH);

    SPI.begin(PIN_SCK, -1, PIN_MOSI, -1);

    // Reset partagé : on le fait une seule fois, à la main, pour les deux écrans
    pinMode(PIN_RST, OUTPUT);
    digitalWrite(PIN_RST, LOW);
    delay(50);
    digitalWrite(PIN_RST, HIGH);
    delay(150);

    ecranGauche.begin(40000000);
    ecranDroit.begin(40000000);

    // Le tour de l'écran (hors image) prend la couleur de fond des images
    ecranGauche.fillScreen(YEUX_BG_COLOR);
    ecranDroit.fillScreen(YEUX_BG_COLOR);

    randomSeed(esp_random());
}

void yeuxEtatMusique(uint8_t etat)
{
    etatMusique = etat;
}

void yeuxMettreAJour()
{
    Humeur voulue = (etatMusique == MUSIQUE_JOUE) ? CONTENTE : NORMALE;

    // L'humeur vient de changer : on repart de la première image
    if (voulue != humeur)
    {
        humeur = voulue;
        etapeClignement = -1;
        if (humeur == CONTENTE)
            afficher(FR_HAPPY1, DUREE_IMAGE_CONTENTE);
        else
            afficher(FR_IDLE, random(900, 1800));
        return;
    }

    // L'image actuelle n'a pas fini son temps : rien à faire
    if (millis() - debutImage < dureeImage)
        return;

    if (humeur == CONTENTE)
    {
        afficher(imageActuelle == FR_HAPPY1 ? FR_HAPPY2 : FR_HAPPY1, DUREE_IMAGE_CONTENTE);
        return;
    }

    // Humeur normale : image suivante du clignement (ou le début d'un clignement)
    etapeClignement++;
    if (etapeClignement < NB_CLIGNEMENT)
    {
        afficher(CLIGNEMENT[etapeClignement], DUREE_CLIGNEMENT[etapeClignement]);
    }
    else
    {
        etapeClignement = -1;                  // clignement fini
        afficher(FR_IDLE, random(1500, 3500)); // attendre avant le prochain
    }
}
