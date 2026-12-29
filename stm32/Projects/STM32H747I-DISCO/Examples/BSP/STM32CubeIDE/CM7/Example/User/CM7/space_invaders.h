#pragma once
#include "game.h"

class SpaceInvaders : public Game {
public:
    SpaceInvaders() : Game(GameType::SpaceInvaders) { setEntities(ents_, N_ENTS); }
    void init() override;
    void moveLeft()  override { slide(player(), -1); }
    void moveRight() override { slide(player(), +1); }
    void fire() override;
protected:
    void onTick() override;
private:
    enum { COLS = 5, MAX_ROWS = 4, MAX_ENEMIES = COLS * MAX_ROWS, MAX_BULLETS = 40,
           N_ENTS = 1 + MAX_ENEMIES + MAX_BULLETS };

    Entity& player()  { return ents_[0]; }
    Entity* enemies() { return &ents_[1]; }
    Entity* bullets() { return &ents_[1 + MAX_ENEMIES]; }

    void spawnWave();
    int  aliveEnemies();
    void moveEnemies();
    void moveBullets();
    void launchBullet(int cx, int y, int speed);
    void launchEnemyBullets();
    void collisions();

    Entity   ents_[N_ENTS];
    int      enemySpeed_ = 5;
    bool     landed_ = false;
    int      shootTick_ = 0;
    Periodic enemyTimer_, bulletTimer_;
};
