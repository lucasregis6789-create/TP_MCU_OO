#pragma once
#include <stdint.h>

enum class SpriteId : uint8_t {
    None, Player, Enemy, PlayerBullet, EnemyBullet, Paddle, Ball, Frog, Car, Truck
};

// Équivalent de la classe Java Entity, SANS image, SANS Observable :
//  - la forme est dessinée par la vue d'après "sprite"
//  - les entités vivent dans des tableaux fixes (aucun new / delete)
struct Entity {
    int x = 0, y = 0, w = 0, h = 0;      // coordonnées dans le monde virtuel 400 x 400
    int hitX = 0, hitY = 0;              // marge de collision (hitbox réduite)
    int lives = 1;
    int speed = 0;                       // vitesse signée (missiles, voitures)
    bool alive = false;
    SpriteId sprite = SpriteId::None;

    // état d'affichage tenu par la vue : rectangle ÉCRAN dessiné à l'image précédente
    bool drawn = false;
    int dx = 0, dy = 0, dw = 0, dh = 0;

    // (ré)active l'entité en gardant l'état d'affichage (la vue effacera l'ancien dessin)
    void spawn(SpriteId s, int px, int py, int pw, int ph, int nLives = 1) {
        sprite = s; x = px; y = py; w = pw; h = ph;
        lives = nLives; speed = 0; hitX = 0; hitY = 0; alive = true;
    }
    void setHitMargin(int mx, int my) { hitX = mx; hitY = my; }
    void move(int sx, int sy) { x += sx; y += sy; }
    void hit()  { if (--lives <= 0) alive = false; }
    void kill() { alive = false; }

    bool collides(const Entity& e) const {
        int xm1 = x + hitX,     ym1 = y + hitY;
        int xp1 = x + w - hitX, yp1 = y + h - hitY;
        int xm2 = e.x + e.hitX,       ym2 = e.y + e.hitY;
        int xp2 = e.x + e.w - e.hitX, yp2 = e.y + e.h - e.hitY;
        return !(xm2 >= xp1 || xm1 >= xp2 || ym2 >= yp1 || ym1 >= yp2);
    }
};
