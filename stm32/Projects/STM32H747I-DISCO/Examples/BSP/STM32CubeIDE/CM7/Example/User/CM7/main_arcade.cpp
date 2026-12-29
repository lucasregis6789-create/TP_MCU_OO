// Point d'entrée du jeu sur la carte.
// Dans le main.c généré par CubeMX, après HAL_Init() / SystemClock_Config() / MX_xxx_Init() :
//     /* USER CODE BEGIN 2 */
//     extern void arcade_run(void);
//     arcade_run();                 // ne retourne jamais
//     /* USER CODE END 2 */
#include "app.h"
#include "perf.h"

static App g_app;                    // mémoire statique : pas de tas, pas de pile surdimensionnée

extern "C" void arcade_run(void) {
    platform::init();
    g_app.init();

    // référence "CPU libre" : on tourne dans le vide pendant 300 ms
    perf::calibrateStart();
    for (uint32_t t0 = platform::millis(); platform::millis() - t0 < 300; ) perf::idle();
    perf::calibrateEnd();

    uint32_t next = platform::millis();
    for (;;) {
        // cadence fixe de TICK_MS ; si on a pris du retard on rattrape (5 ticks au maximum)
        int guard = 0;
        while ((int32_t)(platform::millis() - next) >= 0 && guard < 5) {
            platform::Input in;
            platform::readInput(in);
            g_app.step(in);
            next += cfg::TICK_MS;
            ++guard;
        }
        if (guard == 5) next = platform::millis();       // trop de retard : on se resynchronise
        perf::idle();                                    // attente active : le CPU ne fait rien d'utile
    }
}
