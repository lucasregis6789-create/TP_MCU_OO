#include "game_factory.h"
#include "pong.h"
#include "space_invaders.h"
#include "frogger.h"

Game* GameFactory::create(GameType type) {
    static Pong          pong;
    static SpaceInvaders invaders;
    static Frogger       frogger;

    Game* g = nullptr;
    switch (type) {
        case GameType::Pong:          g = &pong;     break;
        case GameType::SpaceInvaders: g = &invaders; break;
        case GameType::Frogger:       g = &frogger;  break;
    }
    if (g) g->init();
    return g;
}
