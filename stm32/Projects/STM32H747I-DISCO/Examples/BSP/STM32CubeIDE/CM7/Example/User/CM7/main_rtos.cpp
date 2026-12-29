// Version FreeRTOS : au lieu d'une boucle unique cadencée à 10 ms, trois tâches.
//
//   tâche "input" (priorité 4) : réveillée par interruption, lit tactile/joystick   -> input_rtos.cpp
//   tâche "game"  (priorité 3) : toutes les 10 ms, contrôleur + un tick de jeu
//   tâche "disp"  (priorité 2) : toutes les 20 ms, dessin
//   tâche de repos (priorité 0) : mesure la charge CPU (vApplicationIdleHook)
//
// Le jeu et l'affichage partagent les mêmes données : un MUTEX protège tout accès.
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "app.h"
#include "perf.h"
#include "input_rtos.h"

#ifdef ARCADE_SIM
  #define STACK(words_on_board)  16384
#else
  #define STACK(words_on_board)  (words_on_board)
#endif

static App g_app;
static SemaphoreHandle_t g_mutex;

App& rtosApp() { return g_app; }

static void gameTask(void*) {
    TickType_t last = xTaskGetTickCount();
    for (;;) {
        platform::Input in;
        rtosinput::get(in);                                  // dernier état publié par la tâche d'entrée

        xSemaphoreTake(g_mutex, portMAX_DELAY);
        g_app.logic(in);
        xSemaphoreGive(g_mutex);

        vTaskDelayUntil(&last, pdMS_TO_TICKS(cfg::TICK_MS)); // période exacte de 10 ms, sans dérive
    }
}

static void displayTask(void*) {
    // référence "CPU libre" : les autres tâches sont (presque) toutes endormies pendant 300 ms
    vTaskDelay(pdMS_TO_TICKS(100));
    perf::calibrateStart();
    vTaskDelay(pdMS_TO_TICKS(300));
    perf::calibrateEnd();

    TickType_t last = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTake(g_mutex, portMAX_DELAY);
        g_app.draw();
        xSemaphoreGive(g_mutex);

        vTaskDelayUntil(&last, pdMS_TO_TICKS(cfg::TICK_MS * cfg::RENDER_EVERY));
    }
}

extern "C" {

// crochets facultatifs : le test PC en ajoute (tâche qui joue à la place du joueur)
__attribute__((weak)) void arcade_extra_tasks(void) {}

void vApplicationIdleHook(void) { perf::idle(); }

#ifndef ARCADE_SIM
extern void xPortSysTickHandler(void);       // défini dans le port FreeRTOS ARM (port.c)
#endif

// Appelée par SysTick_Handler (stm32h7xx_it.c) : ainsi ce fichier n'a pas besoin d'inclure FreeRTOS.h.
// (Sur PC, le port POSIX a son propre gestionnaire de tick : la fonction ne fait rien.)
void arcade_systick(void) {
#ifndef ARCADE_SIM
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED) {
        xPortSysTickHandler();
    }
#endif
}

void vApplicationStackOverflowHook(TaskHandle_t, char*) { taskDISABLE_INTERRUPTS(); for (;;) {} }
void vApplicationMallocFailedHook(void)                 { taskDISABLE_INTERRUPTS(); for (;;) {} }

void arcade_rtos_run(void) {
    platform::init();
    g_app.init();

    rtosinput::init();
    g_mutex = xSemaphoreCreateMutex();                       // avec héritage de priorité

    xTaskCreate(gameTask,    "game", STACK(1024), nullptr, 3, nullptr);
    xTaskCreate(displayTask, "disp", STACK(1024), nullptr, 2, nullptr);
    arcade_extra_tasks();

    vTaskStartScheduler();                                   // ne retourne jamais (sauf manque de mémoire)
    for (;;) {}
}

}  // extern "C"
