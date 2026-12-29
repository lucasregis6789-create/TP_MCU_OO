// ---------------------------------------------------------------------------
// Couche matérielle : STM32H747I-DISCO, NOUVELLE API du BSP (BSP_LCD_Init(0, ...),
// UTIL_LCD_*, BSP_TS_Init(0, &cfg)). Noms et signatures vérifiés dans le dépôt
// officiel STMicroelectronics/stm32h747i-disco-bsp.
// Ce fichier est le SEUL à dépendre de la carte.
//
// Trois variantes (voir platform.h) :
//   ARCADE_RTOS absent                       : boucle unique, boutons LUS à chaque tick de 10 ms
//   ARCADE_RTOS + ARCADE_BUTTON_IRQ = 1      : joystick en interruption (EXTI), tactile avec sa broche INT ;
//                                              la lecture est faite par la tâche d'entrée (input_rtos.cpp)
//   ARCADE_RTOS + ARCADE_BUTTON_IRQ = 0      : tâche d'entrée, mais boutons lus toutes les 10 ms (pas d'interruption)
// ---------------------------------------------------------------------------
extern "C" {
#include "main.h"                        // du projet d'exemple : inclut HAL, BSP, UTIL_LCD
#include "stm32h747i_discovery_ts.h"
}
#include "platform.h"

#define ARCADE_USE_JOYSTICK              // joystick de la carte en plus du tactile
// #define ARCADE_MULTITOUCH             // 2 doigts (nécessite USE_TS_MULTI_TOUCH == 1 dans le projet)

namespace {
    TS_Init_t tsCfg;      // (l'exemple déclare déjà un global nommé hTS)

#ifdef ARCADE_USE_JOYSTICK
    // ATTENTION : BSP_JOY_GetState() ignore la broche demandée et ne renvoie que la PREMIÈRE
    // touche pressée. Pour lire les 5 touches indépendamment (diagonales), on lit les broches :
    // elles sont actives à l'état bas (pull-up), comme dans le BSP.
    inline bool keyDown(GPIO_TypeDef* port, uint16_t pin) {
        return HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_RESET;
    }
#endif
}

namespace platform {

void init() {
    // même initialisation que l'exemple ST (main.c d'origine)
    BSP_LCD_Init(0, LCD_ORIENTATION_LANDSCAPE);
    UTIL_LCD_SetFuncDriver(&LCD_Driver);
    UTIL_LCD_Clear(UTIL_LCD_COLOR_BLACK);

    uint32_t w = 0, h = 0;
    BSP_LCD_GetXSize(0, &w);
    BSP_LCD_GetYSize(0, &h);

    tsCfg.Width       = w;
    tsCfg.Height      = h;
    tsCfg.Orientation = TS_SWAP_XY | TS_SWAP_Y;   // identique à touchscreen.c de l'exemple
    tsCfg.Accuracy    = 0;                        // 0 = toutes les positions (comme Touchscreen_demo1)
    BSP_TS_Init(0, &tsCfg);

#if defined(ARCADE_RTOS) && ARCADE_BUTTON_IRQ
    BSP_TS_EnableIT(0);                           // broche INT du FT6x06 (PK7) -> BSP_TS_Callback()
#endif

#ifdef ARCADE_USE_JOYSTICK
  #if defined(ARCADE_RTOS) && ARCADE_BUTTON_IRQ
    BSP_JOY_Init(JOY1, JOY_MODE_EXTI, JOY_ALL);   // fronts montants ET descendants -> BSP_JOY_Callback()
  #else
    BSP_JOY_Init(JOY1, JOY_MODE_GPIO, JOY_ALL);   // broches simples, lues à chaque tick
  #endif
#endif

    // compteur de cycles du cœur (DWT) : sert aux mesures de durée (perf.cpp)
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->LAR = 0xC5ACCE55;                        // déverrouillage (obligatoire sur Cortex-M7)
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

// Tout le dessin passe par le BSP (DMA2D) : le CPU ne touche jamais au framebuffer,
// donc pas de souci de cache avec la zone SDRAM configurée dans MPU_Config().
void fillRect(int x, int y, int w, int h, uint32_t argb) {
    if (w <= 0 || h <= 0 || x < 0 || y < 0) return;
    UTIL_LCD_FillRect((uint32_t)x, (uint32_t)y, (uint32_t)w, (uint32_t)h, argb);
}

// cercle plein dessiné en bandes horizontales (n'utilise que fillRect)
void fillCircle(int cx, int cy, int r, uint32_t argb) {
    for (int j = -r; j <= r; ++j) {
        int half = 0;
        while ((half + 1) * (half + 1) + j * j <= r * r) ++half;
        fillRect(cx - half, cy + j, 2 * half + 1, 1, argb);
    }
}

void text(int x, int y, const char* s, int fontH, uint32_t fg, uint32_t bg) {
    UTIL_LCD_SetFont(fontH <= 12 ? &Font12 : fontH <= 16 ? &Font16 : fontH <= 20 ? &Font20 : &Font24);
    UTIL_LCD_SetTextColor(fg);
    UTIL_LCD_SetBackColor(bg);
    UTIL_LCD_DisplayStringAt((uint32_t)x, (uint32_t)y, (uint8_t*)s, LEFT_MODE);
}

// Lecture IMMÉDIATE du matériel. Version scrutation : appelée à chaque tick par la boucle.
// Version RTOS : appelée par la tâche d'entrée (jamais depuis une interruption : I2C bloquant).
void readInput(Input& in) {
    in = Input();

#if defined(ARCADE_MULTITOUCH) && (USE_TS_MULTI_TOUCH == 1)
    TS_MultiTouch_State_t st;
    if (BSP_TS_Get_MultiTouchState(0, &st) == BSP_ERROR_NONE && st.TouchDetected) {
        in.nTouch = st.TouchDetected > 2 ? 2 : (int)st.TouchDetected;
        for (int i = 0; i < in.nTouch; ++i) { in.tx[i] = (int)st.TouchX[i]; in.ty[i] = (int)st.TouchY[i]; }
    }
#else
    TS_State_t st;
    if (BSP_TS_GetState(0, &st) == BSP_ERROR_NONE && st.TouchDetected) {
        in.nTouch = 1;
        in.tx[0] = (int)st.TouchX;
        in.ty[0] = (int)st.TouchY;
    }
#endif

#ifdef ARCADE_USE_JOYSTICK
    in.joySel   = keyDown(JOY1_SEL_GPIO_PORT,   JOY1_SEL_PIN);
    in.joyDown  = keyDown(JOY1_DOWN_GPIO_PORT,  JOY1_DOWN_PIN);
    in.joyLeft  = keyDown(JOY1_LEFT_GPIO_PORT,  JOY1_LEFT_PIN);
    in.joyRight = keyDown(JOY1_RIGHT_GPIO_PORT, JOY1_RIGHT_PIN);
    in.joyUp    = keyDown(JOY1_UP_GPIO_PORT,    JOY1_UP_PIN);
#endif
}

uint32_t millis() { return HAL_GetTick(); }
uint32_t cycles() { return DWT->CYCCNT; }
uint32_t cyclesPerUs() { return SystemCoreClock / 1000000u; }

}  // namespace platform
