#pragma once
#include "view.h"
#include "controller.h"

// Assemble Vue + Contrôleur.
//   logic(in) : entrées -> contrôleur -> un tick de jeu      (appelée toutes les 10 ms)
//   draw()    : dessin de l'état courant                      (appelée toutes les 20 ms)
//   step(in)  : logic + draw une fois sur deux  (version scrutation : tout dans le même fil)
// En version FreeRTOS, logic() et draw() sont appelées par DEUX tâches différentes.
class App {
public:
    App() : controller_(view_) {}
    void init() { view_.init(); }

    void logic(const platform::Input& in);
    void draw();
    void step(const platform::Input& in);

    Game* game() const { return controller_.game(); }

private:
    View       view_;
    Controller controller_;
    int        frame_ = 0;
    bool       haveTick_ = false;
    uint32_t   lastTick_ = 0;
    uint32_t   lastStamp_ = 0;
    uint32_t   lastStat_ = 0;
};
