#pragma once
#include <stdint.h>

// Mesures légères pour COMPARER la version scrutation et la version FreeRTOS.
// Toutes les valeurs affichées sont des MAXIMUMS sur la dernière seconde.
namespace perf {

enum Metric { LOGIC = 0,   // durée d'un tick de logique (contrôleur + jeu)
              DRAW,        // durée d'un dessin
              JITTER,      // écart entre deux ticks et la période idéale (10 ms)
              LATENCY,     // (RTOS) interruption -> prise en compte par le jeu
              N_METRICS };

void record(Metric m, uint32_t cycles);
void idle();                               // à appeler quand le CPU n'a rien à faire
void calibrateStart();                     // fenêtre où le CPU est libre : mesure la référence
void calibrateEnd();
unsigned totalMaxUs(Metric m);             // maximum depuis le démarrage (jamais remis à zéro) : pour les tests
void format(char* buf, int n);             // "CPU 35% J 480 L 120 D 3100 I 900" (µs), remet les maxima à zéro

}  // namespace perf
