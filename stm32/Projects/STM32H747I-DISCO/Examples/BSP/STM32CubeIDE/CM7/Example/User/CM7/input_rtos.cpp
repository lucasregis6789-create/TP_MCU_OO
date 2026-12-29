#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "input_rtos.h"
#include "config.h"

#ifndef ARCADE_SIM
extern "C" {
#include "main.h"                             // types du BSP (JOY_TypeDef)
}
#endif

namespace {
    TaskHandle_t  inputTask = nullptr;
    QueueHandle_t mailbox   = nullptr;        // file de longueur 1 : on écrase toujours avec la valeur la plus récente
    volatile uint32_t irqStamp = 0;

    bool anyPressed(const platform::Input& in) {
        return in.nTouch > 0 || in.joyLeft || in.joyRight || in.joyUp || in.joyDown || in.joySel;
    }

    // Tâche d'entrée : dort tant qu'aucune interruption ne la réveille.
    //  - une interruption la réveille (appui)
    //  - elle lit alors le matériel (I2C + GPIO) en contexte de tâche, ce qui est interdit dans une interruption
    //  - tant que le bouton reste enfoncé elle relit toutes les 10 ms : c'est l'équivalent d'une
    //    interruption "en niveau" (les EXTI du STM32 ne détectent que des fronts)
    //  - au relâchement (2 lectures vides d'affilée) elle publie "plus rien" et se rendort
    void inputTaskMain(void*) {
        // interruption : on dort jusqu'à un réveil ; scrutation : on se réveille seul toutes les 10 ms
        const TickType_t idleWait = ARCADE_BUTTON_IRQ ? portMAX_DELAY : pdMS_TO_TICKS(cfg::TICK_MS);

        for (;;) {
            ulTaskNotifyTake(pdTRUE, idleWait);              // sommeil jusqu'à une interruption

            platform::Input in;
            platform::readInput(in);
            if (!anyPressed(in)) continue;                   // fausse alerte ou relâchement : on se rendort

            uint32_t stamp = irqStamp;                       // la latence n'est mesurée que sur le 1er échantillon
            TickType_t last = xTaskGetTickCount();
            int empty = 0;

            for (;;) {
                if (anyPressed(in)) {
                    empty = 0;
                    in.stamp = stamp;
                    stamp = 0;
                    xQueueOverwrite(mailbox, &in);
                } else if (++empty >= 2) {
                    in.stamp = 0;
                    xQueueOverwrite(mailbox, &in);           // état "relâché"
                    break;
                }
                vTaskDelayUntil(&last, pdMS_TO_TICKS(cfg::TICK_MS));
                platform::readInput(in);
            }
            ulTaskNotifyTake(pdTRUE, 0);                     // purge les réveils arrivés pendant la phase active
        }
    }
}

namespace rtosinput {

void init() {
    mailbox = xQueueCreate(1, sizeof(platform::Input));
    xTaskCreate(inputTaskMain, "input",
#ifdef ARCADE_SIM
                16384,
#else
                512,
#endif
                nullptr, 4, &inputTask);
}

void get(platform::Input& out) {
    if (!mailbox || xQueuePeek(mailbox, &out, 0) != pdTRUE) out = platform::Input();
}

void notifyFromISR() {
    if (!inputTask) return;
    irqStamp = platform::cycles();
#ifdef ARCADE_SIM
    xTaskNotifyGive(inputTask);                              // la simulation n'a pas de vraie interruption
#else
    BaseType_t woken = pdFALSE;
    vTaskNotifyGiveFromISR(inputTask, &woken);
    portYIELD_FROM_ISR(woken);                               // bascule tout de suite vers la tâche d'entrée
#endif
}

}  // namespace rtosinput

#ifndef ARCADE_SIM
// Callbacks du BSP : appelés DANS l'interruption (même nom et signature que dans l'exemple ST)
extern "C" void BSP_JOY_Callback(JOY_TypeDef JOY, uint32_t JoyPin) {
    (void)JOY; (void)JoyPin;
    rtosinput::notifyFromISR();
}

extern "C" void BSP_TS_Callback(uint32_t Instance) {
    (void)Instance;
    rtosinput::notifyFromISR();
}
#endif
