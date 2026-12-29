#pragma once
#include <stdint.h>

// ---------------------------------------------------------------------------
// Constantes globales
//  - le "monde" des jeux reste virtuel, 400 x 400, exactement comme en Java
//  - la vue convertit en pixels écran (x 6/5 : 400 -> 480) : voir toScreen()
// ---------------------------------------------------------------------------
namespace cfg {
    constexpr int WORLD_W   = 400;
    constexpr int WORLD_H   = 400;
    constexpr int SCREEN_W  = 800;    // STM32H747I-DISCO : 800 x 480 en paysage
    constexpr int SCREEN_H  = 480;
    constexpr int PLAY_PX   = 480;    // zone de jeu carrée à gauche, panneau à droite
    constexpr int TICK_MS   = 10;     // pas de simulation (= les Thread.sleep(10) du Java)
    constexpr int RENDER_EVERY = 2;   // on dessine une image sur deux (50 images/s)
}

inline int toScreen(int v) { return v * 6 / 5; }
