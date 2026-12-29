#include "space_invaders.h"

namespace {
    const int MAX_X   = 380;   // limite des ennemis (maxPositionX en Java)
    const int LAND_Y  = 300;   // ligne que les ennemis ne doivent pas atteindre
    const int BULLET_MAX_Y = 350;
}

void SpaceInvaders::init() {
    for (int i = 0; i < N_ENTS; ++i) ents_[i] = Entity();
    resetState();

    player().spawn(SpriteId::Player, 0, 300, 36, 24, 3);     // 3 vies
    player().x = (cfg::WORLD_W - player().w) / 2;
    player().setHitMargin(player().w / 5, player().h / 5);

    enemySpeed_ = 5;
    landed_ = false;
    shootTick_ = 0;
    enemyTimer_ = Periodic();
    bulletTimer_ = Periodic();
    spawnWave();
}

// une vague par niveau, avec davantage de rangées (4 au maximum)
void SpaceInvaders::spawnWave() {
    int rows = 2 + (level_ - 1) / 2;
    if (rows > MAX_ROWS) rows = MAX_ROWS;

    for (int i = 0; i < MAX_ENEMIES; ++i) {
        Entity& e = enemies()[i];
        if (i < rows * COLS) {
            int r = i / COLS, c = i % COLS;
            e.spawn(SpriteId::Enemy, 20 + c * 45, 20 + r * 38, 28, 20, r == 0 ? 2 : 1);
            e.setHitMargin(e.w / 3, e.h / 3);
        } else {
            e.kill();                      // on garde l'état d'affichage : la vue effacera
        }
    }
    enemySpeed_ = (enemySpeed_ > 0) ? 5 : -5;
    landed_ = false;
}

int SpaceInvaders::aliveEnemies() {
    int n = 0;
    for (int i = 0; i < MAX_ENEMIES; ++i) if (enemies()[i].alive) ++n;
    return n;
}

void SpaceInvaders::moveEnemies() {
    bool edge = false;
    for (int i = 0; i < MAX_ENEMIES && !edge; ++i) {
        Entity& e = enemies()[i];
        if (!e.alive) continue;
        int nx = e.x + enemySpeed_;
        if (nx < 0 || nx + e.w > MAX_X) edge = true;
    }

    if (edge) {                            // demi-tour et le bloc descend
        enemySpeed_ = -enemySpeed_;
        for (int i = 0; i < MAX_ENEMIES; ++i) if (enemies()[i].alive) enemies()[i].move(0, 20);
    } else {
        for (int i = 0; i < MAX_ENEMIES; ++i) if (enemies()[i].alive) enemies()[i].move(enemySpeed_, 0);
    }

    for (int i = 0; i < MAX_ENEMIES; ++i) {
        Entity& e = enemies()[i];
        if (e.alive && e.y + e.h >= LAND_Y) { landed_ = true; break; }
    }
}

void SpaceInvaders::moveBullets() {
    for (int i = 0; i < MAX_BULLETS; ++i) {
        Entity& b = bullets()[i];
        if (!b.alive) continue;
        int ny = b.y + b.speed;
        if (ny < 0 || ny > BULLET_MAX_Y) b.kill();
        else b.y = ny;
    }
}

// équivalent de launchBullet : on cherche un emplacement libre dans le tableau
void SpaceInvaders::launchBullet(int cx, int y, int speed) {
    for (int i = 0; i < MAX_BULLETS; ++i) {
        Entity& b = bullets()[i];
        if (b.alive) continue;
        bool mine = speed < 0;
        b.spawn(mine ? SpriteId::PlayerBullet : SpriteId::EnemyBullet,
                cx - 3, mine ? y - 14 : y, 6, 14);
        b.speed = speed;
        b.setHitMargin(b.w / 4, b.h / 4);
        return;
    }
    // tableau plein : le tir est ignoré (pas d'allocation dynamique possible)
}

void SpaceInvaders::fire() {
    if (player().alive) launchBullet(player().x + player().w / 2, player().y, -1);
}

// probabilité par millième : 5 % x (1 + 0,15 x (niveau-1)) x (1 + y/300), plafonnée à 30 %
void SpaceInvaders::launchEnemyBullets() {
    for (int i = 0; i < MAX_ENEMIES; ++i) {
        Entity& e = enemies()[i];
        if (!e.alive) continue;
        int p = 50 * (100 + 15 * (level_ - 1)) / 100;
        p = p * (300 + e.y) / 300;
        if (p > 300) p = 300;
        if ((int)rnd(1000) < p) launchBullet(e.x + e.w / 2, e.y + e.h, 1);
    }
}

void SpaceInvaders::collisions() {
    Entity& p = player();
    for (int i = 0; i < MAX_BULLETS; ++i) {
        Entity& b = bullets()[i];
        if (!b.alive) continue;

        if (b.y < 0 || b.y > BULLET_MAX_Y) { b.kill(); continue; }

        if (b.speed > 0) {                                  // missile ennemi contre le joueur
            if (p.alive && b.collides(p)) { p.hit(); b.kill(); }
        } else {                                            // missile du joueur contre les ennemis
            for (int j = 0; j < MAX_ENEMIES; ++j) {
                Entity& e = enemies()[j];
                if (e.alive && b.collides(e)) {
                    e.hit();
                    if (!e.alive) score_ += 10;
                    b.kill();
                    break;
                }
            }
        }
    }
}

void SpaceInvaders::onTick() {
    int n = enemyTimer_.due(delay(50));
    for (int i = 0; i < n; ++i) moveEnemies();

    n = bulletTimer_.due(delay(10));
    for (int i = 0; i < n; ++i) moveBullets();

    if (++shootTick_ >= 50) {                // un tir ennemi toutes les 500 ms
        shootTick_ = 0;
        launchEnemyBullets();
    }

    collisions();

    if (!player().alive || landed_) { end(Result::Lost); return; }

    if (aliveEnemies() == 0) {               // vague détruite : niveau suivant
        nextLevel();
        for (int i = 0; i < MAX_BULLETS; ++i) bullets()[i].kill();
        spawnWave();
    }
}
