#include "view.h"
#include "platform.h"
#include <stdio.h>
#include <string.h>

namespace {
    constexpr uint32_t rgb(int r, int g, int b) {
        return 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
    }
    const uint32_t PANEL_BG   = rgb(24, 28, 44);
    const uint32_t TEXT_FG    = rgb(225, 230, 245);
    const uint32_t BTN_BORDER = rgb(140, 150, 190);

    int maxi(int a, int b) { return a > b ? a : b; }
    int mini(int a, int b) { return a < b ? a : b; }
}

void View::init() {
    uint32_t s = 42;                                    // étoiles fixes, générées une fois
    for (int i = 0; i < 70; ++i) {
        s = s * 1664525u + 1013904223u; stars_[i][0] = (int)((s >> 8) % 480);
        s = s * 1664525u + 1013904223u; stars_[i][1] = (int)((s >> 8) % 480);
        s = s * 1664525u + 1013904223u; stars_[i][2] = 2 + (int)((s >> 8) % 2);
    }
    platform::fillRect(0, 0, cfg::SCREEN_W, cfg::SCREEN_H, rgb(10, 12, 24));
    platform::fillRect(layout::PANEL.x, 0, layout::PANEL.w, layout::PANEL.h, PANEL_BG);
    fullRedraw_ = true;
    panelDirty_ = true;
}

void View::startGame(GameType t) {
    theme_ = t;
    hasTheme_ = true;
    fullRedraw_ = true;
    panelDirty_ = true;
    msgShown_ = false;
}

// ----------------------------------------------------------------- primitives bornées
void View::fillIn(const Rect& clip, int x, int y, int w, int h, uint32_t c) {
    int x0 = maxi(maxi(x, clip.x), layout::PLAY.x);
    int y0 = maxi(maxi(y, clip.y), layout::PLAY.y);
    int x1 = mini(mini(x + w, clip.x + clip.w), layout::PLAY.x + layout::PLAY.w);
    int y1 = mini(mini(y + h, clip.y + clip.h), layout::PLAY.y + layout::PLAY.h);
    if (x1 > x0 && y1 > y0) platform::fillRect(x0, y0, x1 - x0, y1 - y0, c);
}

void View::box(int x, int y, int w, int h, uint32_t c) { fillIn(layout::PLAY, x, y, w, h, c); }

void View::textCentered(const Rect& r, int y, const char* s, int fontH, uint32_t fg, uint32_t bg) {
    int tw = (int)strlen(s) * platform::fontWidth(fontH);
    platform::text(r.x + (r.w - tw) / 2, y, s, fontH, fg, bg);
}

// ----------------------------------------------------------------- fonds (skins)
void View::paintBg(const Rect& r) {
    if (!hasTheme_) { fillIn(r, 0, 0, 480, 480, rgb(16, 20, 44)); return; }

    if (theme_ == GameType::Frogger) {
        int g1 = toScreen(64), g2 = toScreen(304);
        fillIn(r, 0, 0, 480, g1, rgb(46, 125, 50));                    // herbe : arrivée
        fillIn(r, 0, g1, 480, g2 - g1, rgb(59, 63, 74));               // route
        fillIn(r, 0, g2, 480, 480 - g2, rgb(46, 125, 50));             // herbe : départ
        fillIn(r, 0, toScreen(60), 480, 5, rgb(255, 235, 59));         // ligne d'arrivée
        for (int i = 1; i < 6; ++i) {                                  // pointillés des voies
            int y = toScreen(64 + 40 * i);
            if (y + 2 <= r.y || y >= r.y + r.h) continue;
            for (int x = 0; x < 480; x += 30) fillIn(r, x, y, 16, 2, rgb(190, 190, 195));
        }
    } else if (theme_ == GameType::SpaceInvaders) {
        for (int i = 0; i < 12; ++i) {                                 // dégradé en 12 bandes
            int cr = 5 + (35 - 5) * i / 11, cg = 5 + (20 - 5) * i / 11, cb = 26 + (90 - 26) * i / 11;
            fillIn(r, 0, i * 40, 480, 40, rgb(cr, cg, cb));
        }
        for (int i = 0; i < 70; ++i) {                                 // étoiles
            if (stars_[i][0] + 3 <= r.x || stars_[i][0] >= r.x + r.w) continue;
            if (stars_[i][1] + 3 <= r.y || stars_[i][1] >= r.y + r.h) continue;
            fillIn(r, stars_[i][0], stars_[i][1], stars_[i][2], stars_[i][2], rgb(200, 200, 215));
        }
    } else {                                                           // Pong
        fillIn(r, 0, 0, 480, 480, rgb(8, 14, 14));
        for (int v = 48; v < 480; v += 48) {                           // grille
            fillIn(r, v, 0, 1, 480, rgb(22, 44, 32));
            fillIn(r, 0, v, 480, 1, rgb(22, 44, 32));
        }
        uint32_t g = rgb(0, 230, 118);                                 // cadre
        fillIn(r, 0, 0, 480, 3, g);  fillIn(r, 0, 477, 480, 3, g);
        fillIn(r, 0, 0, 3, 480, g);  fillIn(r, 477, 0, 3, 480, g);
    }
}

// ----------------------------------------------------------------- sprites vectoriels
void View::drawEntity(Entity& e) {
    int sx = toScreen(e.x), sy = toScreen(e.y);
    int sw = maxi(1, toScreen(e.w)), sh = maxi(1, toScreen(e.h));
    bool flip = e.speed < 0;                     // voitures : le museau suit le sens de la marche
    auto fx = [&](int off, int w) { return flip ? sx + sw - off - w : sx + off; };

    switch (e.sprite) {
    case SpriteId::Player:
        box(sx, sy + sh * 2 / 5, sw, sh * 3 / 5, rgb(80, 200, 255));
        box(sx + sw / 4, sy + sh / 5, sw / 2, sh / 4, rgb(150, 230, 255));
        box(sx + sw / 2 - 2, sy, 4, sh / 3, rgb(255, 255, 255));
        break;
    case SpriteId::Enemy: {
        uint32_t c = e.lives >= 2 ? rgb(200, 80, 220) : rgb(90, 220, 110);
        box(sx + sw / 6, sy + sh / 5, sw * 2 / 3, sh * 3 / 5, c);
        box(sx, sy + sh / 2, sw / 6, sh / 3, c);
        box(sx + sw - sw / 6, sy + sh / 2, sw / 6, sh / 3, c);
        box(sx + sw / 4, sy + sh / 3, 4, 4, rgb(20, 20, 30));
        box(sx + sw - sw / 4 - 4, sy + sh / 3, 4, 4, rgb(20, 20, 30));
        break; }
    case SpriteId::PlayerBullet: box(sx, sy, sw, sh, rgb(255, 240, 120)); break;
    case SpriteId::EnemyBullet:  box(sx, sy, sw, sh, rgb(255, 90, 90));   break;
    case SpriteId::Paddle:
        box(sx, sy, sw, sh, rgb(235, 235, 240));
        box(sx, sy, sw, 3, rgb(255, 255, 255));
        break;
    case SpriteId::Ball:
        platform::fillCircle(sx + sw / 2, sy + sh / 2, sw / 2, rgb(255, 200, 60));
        break;
    case SpriteId::Frog:
        box(sx + sw / 6, sy + sh / 6, sw * 2 / 3, sh * 3 / 4, rgb(60, 180, 75));
        box(sx, sy + sh / 2, sw / 5, sh / 3, rgb(30, 120, 45));
        box(sx + sw - sw / 5, sy + sh / 2, sw / 5, sh / 3, rgb(30, 120, 45));
        box(sx + sw / 5, sy, sw / 5, sh / 4, rgb(255, 255, 255));
        box(sx + sw - sw / 5 - sw / 5, sy, sw / 5, sh / 4, rgb(255, 255, 255));
        break;
    case SpriteId::Car:
        box(sx, sy + sh / 3, sw, sh * 2 / 3, rgb(220, 50, 50));
        box(sx + sw / 4, sy, sw / 2, sh / 2, rgb(220, 50, 50));
        box(sx + sw / 4 + 2, sy + 2, sw / 2 - 4, sh / 3, rgb(170, 220, 245));
        box(sx + sw / 6, sy + sh - 4, sw / 5, 5, rgb(25, 25, 25));
        box(sx + sw - sw / 6 - sw / 5, sy + sh - 4, sw / 5, 5, rgb(25, 25, 25));
        box(fx(sw - 3, 3), sy + sh / 2, 3, 4, rgb(255, 230, 120));
        break;
    case SpriteId::Truck:
        box(fx(0, sw * 2 / 3), sy, sw * 2 / 3, sh * 4 / 5, rgb(240, 240, 240));
        box(fx(sw * 2 / 3, sw / 3), sy + sh / 4, sw / 3, sh * 3 / 4, rgb(40, 100, 200));
        box(fx(sw * 2 / 3 + 3, sw / 5), sy + sh / 3, sw / 5, sh / 4, rgb(170, 220, 245));
        box(sx + sw / 8, sy + sh - 4, sw / 9, 5, rgb(25, 25, 25));
        box(sx + sw / 2, sy + sh - 4, sw / 9, 5, rgb(25, 25, 25));
        box(sx + sw - sw / 5, sy + sh - 4, sw / 9, 5, rgb(25, 25, 25));
        break;
    default: break;
    }
    e.drawn = true; e.dx = sx; e.dy = sy; e.dw = sw; e.dh = sh;
}

// ----------------------------------------------------------------- messages
void View::drawMessage(Game* g) {
    uint32_t bg = rgb(20, 20, 30);
    char line[40];
    if (!g->isAlive() && g->result() == Result::Lost) {
        textCentered(layout::PLAY, 196, "Perdu !", 24, rgb(255, 120, 120), bg);
        snprintf(line, sizeof line, "Niveau %d - Score : %d", g->level(), g->score());
        textCentered(layout::PLAY, 228, line, 24, rgb(240, 240, 240), bg);
        msgShown_ = true;
    } else if (g->isAlive() && g->flashTicks() > 0) {
        snprintf(line, sizeof line, "Niveau %d !", g->level());
        textCentered(layout::PLAY, 212, line, 24, rgb(255, 235, 120), bg);
        msgShown_ = true;
    } else if (msgShown_) {                  // le message disparaît : on repeint tout
        msgShown_ = false;
        fullRedraw_ = true;
    }
}

// ----------------------------------------------------------------- panneau de droite
void View::drawButton(const Rect& r, const char* label, uint32_t fill) {
    platform::fillRect(r.x, r.y, r.w, r.h, fill);
    platform::fillRect(r.x, r.y, r.w, 2, BTN_BORDER);
    platform::fillRect(r.x, r.y + r.h - 2, r.w, 2, BTN_BORDER);
    platform::fillRect(r.x, r.y, 2, r.h, BTN_BORDER);
    platform::fillRect(r.x + r.w - 2, r.y, 2, r.h, BTN_BORDER);
    int fh = 20;
    textCentered(r, r.y + (r.h - fh) / 2, label, fh, TEXT_FG, fill);
}

void View::setPerfText(const char* s) {
    strncpy(perf_, s, sizeof perf_ - 1);
    perf_[sizeof perf_ - 1] = 0;
    perfDirty_ = true;
}

void View::drawPanel(Game* g, const UiState& ui) {
    if (perfDirty_) {                                   // petite ligne de mesures (bande libre y = 306..320)
        perfDirty_ = false;
        platform::fillRect(486, 306, 308, 14, PANEL_BG);
        platform::text(490, 306, perf_, 12, rgb(150, 160, 190), PANEL_BG);
    }
    int level = g ? g->level() : 0, lives = g ? g->lives() : 0, score = g ? g->score() : 0;
    if (!panelDirty_ && level == cache_.level && lives == cache_.lives && score == cache_.score &&
        ui.active == cache_.active && ui.paused == cache_.paused &&
        (int)ui.selected == cache_.selected && ui.held == cache_.held) return;

    cache_.level = level; cache_.lives = lives; cache_.score = score;
    cache_.active = ui.active; cache_.paused = ui.paused;
    cache_.selected = (int)ui.selected; cache_.held = ui.held;
    panelDirty_ = false;

    // informations de partie
    platform::fillRect(layout::HUD.x, layout::HUD.y, layout::HUD.w, layout::HUD.h, PANEL_BG);
    char line[40];
    if (g) {
        snprintf(line, sizeof line, "Niveau : %d", level); platform::text(496, 10, line, 24, TEXT_FG, PANEL_BG);
        snprintf(line, sizeof line, "Vies   : %d", lives); platform::text(496, 44, line, 24, TEXT_FG, PANEL_BG);
        snprintf(line, sizeof line, "Score  : %d", score); platform::text(496, 78, line, 24, TEXT_FG, PANEL_BG);
    } else {
        platform::text(496, 10, "Arcade STM32", 24, TEXT_FG, PANEL_BG);
        platform::text(496, 44, "Choisis un jeu", 24, TEXT_FG, PANEL_BG);
        platform::text(496, 78, "puis Play", 24, TEXT_FG, PANEL_BG);
    }

    // sélecteur de jeu (le jeu choisi est mis en évidence)
    auto sel = [&](GameType t, uint16_t b) {
        if (ui.held & b) return rgb(90, 110, 170);
        return ui.selected == t ? rgb(30, 120, 200) : rgb(52, 60, 92);
    };
    drawButton(layout::BTN_PONG, "Pong",          sel(GameType::Pong,          B_SEL_PONG));
    drawButton(layout::BTN_SI,   "Space Invaders", sel(GameType::SpaceInvaders, B_SEL_SI));
    drawButton(layout::BTN_FROG, "Frogger",       sel(GameType::Frogger,       B_SEL_FROG));

    bool running = ui.active && !ui.paused;
    uint32_t playFill = (ui.held & B_PLAY) ? rgb(120, 200, 140)
                      : running ? rgb(200, 140, 30) : rgb(46, 160, 80);
    drawButton(layout::BTN_PLAY, running ? "Pause" : "Play", playFill);

    // commandes tactiles
    auto pad = [&](uint16_t b) { return (ui.held & b) ? rgb(90, 110, 170) : rgb(52, 60, 92); };
    drawButton(layout::BTN_UP,    "^",    pad(B_UP));
    drawButton(layout::BTN_LEFT,  "<",    pad(B_LEFT));
    drawButton(layout::BTN_RIGHT, ">",    pad(B_RIGHT));
    drawButton(layout::BTN_DOWN,  "v",    pad(B_DOWN));
    drawButton(layout::BTN_FIRE,  "FIRE", (ui.held & B_FIRE) ? rgb(220, 120, 90) : rgb(170, 70, 60));
}

// ----------------------------------------------------------------- image
void View::render(Game* g, const UiState& ui) {
    if (fullRedraw_) {
        paintBg(layout::PLAY);
        if (g) for (int i = 0; i < g->entityCount(); ++i) g->entity(i).drawn = false;
        fullRedraw_ = false;
    }

    if (g) {
        // 1) effacer ce qui a bougé ou disparu
        for (int i = 0; i < g->entityCount(); ++i) {
            Entity& e = g->entity(i);
            if (!e.drawn) continue;
            bool gone = !e.alive;
            bool moved = e.alive && (e.dx != toScreen(e.x) || e.dy != toScreen(e.y) ||
                                     e.dw != maxi(1, toScreen(e.w)) || e.dh != maxi(1, toScreen(e.h)));
            if (gone || moved) {
                paintBg({ e.dx - 1, e.dy - 1, e.dw + 2, e.dh + 2 });   // marge : tracé des cercles
                if (gone) e.drawn = false;
            }
        }
        // 2) redessiner toutes les entités vivantes (recouvre aussi les voisines effacées)
        for (int i = 0; i < g->entityCount(); ++i) {
            Entity& e = g->entity(i);
            if (e.alive) drawEntity(e);
        }
        drawMessage(g);
    }
    drawPanel(g, ui);
}
