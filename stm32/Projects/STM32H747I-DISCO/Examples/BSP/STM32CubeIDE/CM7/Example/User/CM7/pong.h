#pragma once
#include "game.h"

class Pong : public Game {
public:
    Pong() : Game(GameType::Pong) { setEntities(ents_, 2); }
    void init() override;
    void moveLeft()  override { slide(paddle(), -1); }
    void moveRight() override { slide(paddle(), +1); }
protected:
    void onTick() override;
private:
    Entity& paddle() { return ents_[0]; }
    Entity& ball()   { return ents_[1]; }
    void spawnBall();
    void moveBall();

    Entity   ents_[2];
    int      speedX_ = 1, speedY_ = 1;
    int      bounces_ = 0;
    Periodic ballTimer_;
};
