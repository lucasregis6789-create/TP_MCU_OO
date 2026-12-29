#pragma once
#include "game.h"

class Frogger : public Game {
public:
    Frogger() : Game(GameType::Frogger) { setEntities(ents_, N_ENTS); }
    void init() override;
    void moveLeft()  override { slide(frog(), -1); }
    void moveRight() override { slide(frog(), +1); }
    void moveUp()    override;
    void moveDown()  override;
protected:
    void onTick() override;
private:
    enum { LANES = 6, PER_LANE = 2, N_CARS = LANES * PER_LANE, N_ENTS = 1 + N_CARS };

    Entity& frog() { return ents_[0]; }
    Entity* cars() { return &ents_[1]; }
    void resetFrog();
    void moveCars();
    void collisions();

    Entity   ents_[N_ENTS];
    Periodic carTimer_;
};
