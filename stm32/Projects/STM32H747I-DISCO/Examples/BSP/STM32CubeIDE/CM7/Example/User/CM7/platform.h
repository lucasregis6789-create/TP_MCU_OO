#pragma once
#include <stdint.h>

// ---- Choix de la version : DEUX réglages indépendants ----------------------
//
// 1) ORGANISATION du programme
//      boucle unique de 10 ms  : laisse la ligne suivante EN COMMENTAIRE
//      tâches FreeRTOS         : enlève les // devant la ligne suivante
#define ARCADE_RTOS
//
// 2) LECTURE des boutons (tactile + joystick), seulement avec FreeRTOS
//      1 = par INTERRUPTION : un appui réveille la tâche d'entrée
//      0 = par SCRUTATION   : la tâche d'entrée lit le matériel toutes les 10 ms
//    (sans FreeRTOS, la boucle unique lit toujours par scrutation : ce réglage est ignoré)
#ifndef ARCADE_BUTTON_IRQ
#define ARCADE_BUTTON_IRQ 1
#endif
//
//  Combinaisons possibles :
//    ARCADE_RTOS commenté                       -> boucle unique  + scrutation
//    ARCADE_RTOS actif, ARCADE_BUTTON_IRQ = 1   -> FreeRTOS       + interruptions
//    ARCADE_RTOS actif, ARCADE_BUTTON_IRQ = 0   -> FreeRTOS       + scrutation
// ----------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Couche d'abstraction matérielle : SEUL point de contact avec la carte.
//   platform_h747.cpp : STM32H747I-DISCO (BSP ST)
//   platform_sim.cpp  : simulation sur PC (tests)
// Les couleurs sont en ARGB8888 : 0xFFRRGGBB
// ---------------------------------------------------------------------------
namespace platform {

struct Input {
    int  nTouch = 0;                 // nombre de doigts (0, 1 ou 2)
    int  tx[2] = { 0, 0 };
    int  ty[2] = { 0, 0 };
    bool joyLeft = false, joyRight = false, joyUp = false, joyDown = false, joySel = false;
    uint32_t stamp = 0;              // (version RTOS) instant de l'interruption à l'origine de cet état
};

void     init();                                       // SDRAM, LCD, tactile, joystick
void     fillRect(int x, int y, int w, int h, uint32_t argb);
void     fillCircle(int cx, int cy, int r, uint32_t argb);
void     text(int x, int y, const char* s, int fontH, uint32_t fg, uint32_t bg);
void     readInput(Input& in);
uint32_t millis();
uint32_t cycles();                                     // compteur de cycles CPU (mesures de durées)
uint32_t cyclesPerUs();                                // cycles par microseconde

// largeur d'un caractère des polices ST (Font12/16/20/24)
inline int fontWidth(int fontH) {
    return fontH <= 12 ? 7 : fontH <= 16 ? 11 : fontH <= 20 ? 14 : 17;
}

}  // namespace platform
