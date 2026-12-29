#include "frogger.h"

namespace {
    const int STEP    = 40;
    const int START_Y = 310;
    const int GOAL_Y  = 30;
    const int LANE_SPEEDS[6] = { 2, -3, 2, -2, 3, -2 };
}

void Frogger::init() {
    for (int i = 0; i < N_ENTS; ++i) ents_[i] = Entity();
    resetState();

    frog().spawn(SpriteId::Frog, 0, START_Y, 28, 28, 3);     // 3 vies
    frog().setHitMargin(6, 6);
    resetFrog();

    for (int lane = 0; lane < LANES; ++lane) {
        int laneY = 270 - lane * STEP;
        bool truck = (lane % 2 == 1);
        int w = truck ? 64 : 40;
        int h = truck ? 21 : 20;
        for (int k = 0; k < PER_LANE; ++k) {
            Entity& c = cars()[lane * PER_LANE + k];
            c.spawn(truck ? SpriteId::Truck : SpriteId::Car,
                    k * 200 + (lane * 37) % 150, laneY + (28 - h) / 2, w, h);
            c.speed = LANE_SPEEDS[lane];
            c.setHitMargin(c.w / 8, c.h / 6);
        }
    }
    carTimer_ = Periodic();
}

void Frogger::resetFrog() {
    frog().x = (cfg::WORLD_W - frog().w) / 2;
    frog().y = START_Y;
}

void Frogger::moveUp() {
    if (frog().alive && frog().y - STEP >= 0) frog().move(0, -STEP);
}

void Frogger::moveDown() {
    if (frog().alive && frog().y + STEP <= START_Y) frog().move(0, STEP);
}

void Frogger::moveCars() {
    for (int i = 0; i < N_CARS; ++i) {
        Entity& c = cars()[i];
        int nx = c.x + c.speed;
        if (c.speed > 0 && nx > cfg::WORLD_W) nx = -c.w;         // réapparition de l'autre côté
        if (c.speed < 0 && nx + c.w < 0)      nx = cfg::WORLD_W;
        c.x = nx;
    }
}

void Frogger::collisions() {
    Entity& f = frog();
    for (int i = 0; i < N_CARS; ++i) {
        if (cars()[i].collides(f)) {
            f.hit();
            if (!f.alive) { end(Result::Lost); return; }
            resetFrog();
            break;
        }
    }
    if (f.y <= GOAL_Y) {                     // traversée réussie : niveau suivant
        score_ += 100;
        nextLevel();
        resetFrog();
    }
}

void Frogger::onTick() {
    int n = carTimer_.due(delay(20));
    for (int i = 0; i < n; ++i) moveCars();
    collisions();
}
