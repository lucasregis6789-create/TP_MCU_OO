#pragma once
#include "game.h"
#include "view.h"
#include "platform.h"

// Contrôleur : transforme les entrées (tactile, joystick) en commandes pour le jeu
// et gère le menu (choix du jeu, Play/Pause, changement de jeu en cours de partie).
class Controller {
public:
    explicit Controller(View& view) : view_(view) {}

    void update(const platform::Input& in);      // appelée à chaque tick
    Game*   game() const { return game_; }
    UiState ui() const;

private:
    uint16_t readButtons(const platform::Input& in) const;
    void     startGame(GameType t);

    View&    view_;
    Game*    game_ = nullptr;
    GameType selected_ = GameType::Pong;
    uint16_t held_ = 0, prev_ = 0;
    int      moveCd_ = 0, upCd_ = 0, downCd_ = 0, fireCd_ = 0;
};
