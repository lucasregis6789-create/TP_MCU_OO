#pragma once
#include "platform.h"

// Entrées pilotées par interruption (version FreeRTOS).
//   interruption (front sur une broche) -> réveille la tâche d'entrée
//   tâche d'entrée -> lit le matériel puis échantillonne toutes les 10 ms tant qu'un bouton est enfoncé
//   -> publie l'état dans une "boîte aux lettres" que la tâche de jeu consulte à chaque tick
namespace rtosinput {

void init();                                  // crée la boîte aux lettres et la tâche d'entrée
void get(platform::Input& out);               // dernier état publié (non bloquant)
void notifyFromISR();                         // à appeler depuis une interruption : réveille la tâche

}  // namespace rtosinput
