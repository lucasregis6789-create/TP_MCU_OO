#pragma once

struct Rect {
    int x, y, w, h;
    constexpr bool contains(int px, int py) const {
        return px >= x && px < x + w && py >= y && py < y + h;
    }
};

// Zones de l'écran (pixels). Partagées par la vue (dessin) et le contrôleur (tactile).
namespace layout {
    constexpr Rect PLAY      = {   0,   0, 480, 480 };
    constexpr Rect PANEL     = { 480,   0, 320, 480 };

    constexpr Rect HUD       = { 486,   4, 308, 112 };
    constexpr Rect BTN_PONG  = { 490, 124, 300,  36 };
    constexpr Rect BTN_SI    = { 490, 166, 300,  36 };
    constexpr Rect BTN_FROG  = { 490, 208, 300,  36 };
    constexpr Rect BTN_PLAY  = { 490, 256, 300,  48 };

    constexpr Rect BTN_UP    = { 486, 320, 134,  44 };
    constexpr Rect BTN_LEFT  = { 486, 372,  64,  48 };
    constexpr Rect BTN_RIGHT = { 556, 372,  64,  48 };
    constexpr Rect BTN_DOWN  = { 486, 426, 134,  44 };
    constexpr Rect BTN_FIRE  = { 630, 320, 160, 150 };
}
