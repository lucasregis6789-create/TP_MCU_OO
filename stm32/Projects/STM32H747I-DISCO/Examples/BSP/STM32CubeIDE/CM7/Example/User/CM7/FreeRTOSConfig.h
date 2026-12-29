#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Configuration FreeRTOS pour le Cortex-M7 de la STM32H747I-DISCO (cœur M7 seul). */

#if defined(__ICCARM__) || defined(__CC_ARM) || defined(__GNUC__)
  #include <stdint.h>
  #ifdef __cplusplus
  extern "C" {                      /* sinon : conflit avec la déclaration de system_stm32h7xx.h en C++ */
  #endif
  extern uint32_t SystemCoreClock;
  #ifdef __cplusplus
  }
  #endif
#endif

#define configUSE_PREEMPTION                     1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  1
#define configUSE_TICKLESS_IDLE                  0
#define configCPU_CLOCK_HZ                       ( SystemCoreClock )
#define configTICK_RATE_HZ                       ( ( TickType_t ) 1000 )
#define configMAX_PRIORITIES                     ( 6 )
#define configMINIMAL_STACK_SIZE                 ( ( uint16_t ) 256 )
#define configTOTAL_HEAP_SIZE                    ( ( size_t ) ( 32 * 1024 ) )
#define configMAX_TASK_NAME_LEN                  ( 12 )
#define configUSE_16_BIT_TICKS                   0
#define configIDLE_SHOULD_YIELD                  1

#define configUSE_MUTEXES                        1
#define configUSE_RECURSIVE_MUTEXES              0
#define configUSE_COUNTING_SEMAPHORES            0
#define configUSE_TASK_NOTIFICATIONS             1
#define configQUEUE_REGISTRY_SIZE                0
#define configUSE_TIMERS                         0
#define configUSE_TRACE_FACILITY                 0
#define configGENERATE_RUN_TIME_STATS           0

#define configSUPPORT_STATIC_ALLOCATION          0
#define configSUPPORT_DYNAMIC_ALLOCATION         1

/* Crochets : la tâche de repos sert à mesurer la charge CPU */
#define configUSE_IDLE_HOOK                      1
#define configUSE_TICK_HOOK                      0
#define configCHECK_FOR_STACK_OVERFLOW           2
#define configUSE_MALLOC_FAILED_HOOK             1

/* Priorités d'interruption : le STM32H7 a 4 bits de priorité.
   Toute interruption qui appelle une fonction "...FromISR" doit avoir un niveau NUMÉRIQUE
   >= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (5). Les EXTI du BSP (joystick, tactile)
   doivent donc être réglés à 5 ou plus (la valeur par défaut du BSP est 15 : OK). */
#ifdef __NVIC_PRIO_BITS
  #define configPRIO_BITS                        __NVIC_PRIO_BITS
#else
  #define configPRIO_BITS                        4
#endif
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY          15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY     5
#define configKERNEL_INTERRUPT_PRIORITY      ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

#define configASSERT( x ) if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

/* Fonctions de l'API conservées dans le noyau */
#define INCLUDE_vTaskDelay                       1
#define INCLUDE_vTaskDelayUntil                  1
#define INCLUDE_xTaskGetSchedulerState           1
#define INCLUDE_xTaskGetCurrentTaskHandle        1
#define INCLUDE_uxTaskGetStackHighWaterMark      1

/* Le noyau prend en charge SVC et PendSV ; SysTick reste géré par stm32h7xx_it.c
   (il appelle HAL_IncTick() ET xPortSysTickHandler(), voir LISEZMOI_RTOS.md) */
#define vPortSVCHandler                          SVC_Handler
#define xPortPendSVHandler                       PendSV_Handler

#endif /* FREERTOS_CONFIG_H */
