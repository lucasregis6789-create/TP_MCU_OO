#pragma once
#include "game.h"

// Factory Method : le contrôleur demande un jeu par son type et ne connaît pas
// les classes concrètes. Pas de "new" : les trois jeux existent déjà (mémoire statique),
// la fabrique renvoie celui demandé après l'avoir réinitialisé.
class GameFactory {
public:
    static Game* create(GameType type);
};
