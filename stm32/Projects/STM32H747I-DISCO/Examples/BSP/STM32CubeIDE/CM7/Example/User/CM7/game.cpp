#include "game.h"
#include "platform.h"

void Game::tick() {
    if (!alive_ || paused_) return;
    if (flash_ > 0) --flash_;
    onTick();
}

void Game::resetState() {
    alive_ = true;
    paused_ = false;
    result_ = Result::None;
    flash_ = 0;
    level_ = 1;
    score_ = 0;
    rng_ = 2463534242u ^ platform::millis();
    if (rng_ == 0) rng_ = 1;
}

// Java : max(3, baseMs / (1 + 0.2 * (level - 1))), ici en entiers
int Game::delay(int baseMs) const {
    int d = baseMs * 5 / (4 + level_);
    return d < 3 ? 3 : d;
}

void Game::nextLevel() {
    ++level_;
    flash_ = 120;                          // "Niveau n !" affiché 1,2 s
}

void Game::end(Result r) {
    if (!alive_) return;
    result_ = r;
    alive_ = false;
}

void Game::slide(Entity& e, int dir) {
    if (!e.alive) return;
    if (dir < 0 && e.x - 10 >= 0) e.move(-10, 0);
    if (dir > 0 && e.x + e.w + 10 <= cfg::WORLD_W) e.move(10, 0);
}

uint32_t Game::rnd(uint32_t n) {           // xorshift32
    rng_ ^= rng_ << 13;
    rng_ ^= rng_ >> 17;
    rng_ ^= rng_ << 5;
    return rng_ % n;
}
