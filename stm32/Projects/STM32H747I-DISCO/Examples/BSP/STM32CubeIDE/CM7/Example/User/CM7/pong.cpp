#include "pong.h"

void Pong::init() {
    for (int i = 0; i < 2; ++i) ents_[i] = Entity();
    resetState();

    paddle().spawn(SpriteId::Paddle, 0, 330, 60, 14, 3);     // 3 vies
    paddle().x = (cfg::WORLD_W - paddle().w) / 2;

    bounces_ = 0;
    ballTimer_ = Periodic();
    spawnBall();
}

void Pong::spawnBall() {
    ball().spawn(SpriteId::Ball, 190, 40, 15, 15);
    speedX_ = 1;
    speedY_ = 1;
}

void Pong::moveBall() {
    Entity& b = ball();
    Entity& p = paddle();
    if (!b.alive || !p.alive) return;

    if (b.x + b.w >= 385) speedX_ = -1;
    if (b.x <= 0)         speedX_ = 1;
    if (b.y <= 0)         speedY_ = 1;
    if (b.collides(p) && speedY_ > 0) {      // rebond compté une seule fois
        speedY_ = -1;
        ++bounces_;
        score_ += 10;
    }

    b.move(speedX_, speedY_);

    if (bounces_ >= 5) {                     // niveau réussi : la balle accélère
        bounces_ = 0;
        nextLevel();
    }
    if (b.y > p.y + p.h) {                   // balle perdue
        b.kill();
        p.hit();
        if (!p.alive) end(Result::Lost);
        else          spawnBall();
    }
}

void Pong::onTick() {
    int steps = ballTimer_.due(delay(10));
    for (int i = 0; i < steps && isAlive(); ++i) moveBall();
}
