/*
 * FreeRTOS kernel configuration for the DC power protection firmware.
 *
 * Target: STM32F103C8T6 (Cortex-M3, 72 MHz, 20 KB RAM), FreeRTOS-Kernel V11.3.3,
 * port GCC_ARM_CM3, heap_4.
 *
 * Interrupt priority rule (NVIC, 4 priority bits, 0 = highest):
 *   0..4  : emergency ISRs (EXTI HW_OCP, POWER_GOOD). Never masked by the kernel.
 *           MUST NOT call any FreeRTOS API.
 *   5..15 : ISRs that may call ...FromISR() APIs (ADC/DMA, I2C, UART).
 *   15    : kernel (SysTick, PendSV) and HAL timebase TIM4.
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#if !defined(__ASSEMBLER__)
#include <stdint.h>
extern uint32_t SystemCoreClock;
void vAssertCalled(const char *file, int line);
#endif

/* ---- Scheduler ---------------------------------------------------------- */
#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1   /* Cortex-M3 has CLZ */
#define configUSE_TICKLESS_IDLE                 0
#define configUSE_TIME_SLICING                  1
#define configIDLE_SHOULD_YIELD                 1
#define configCPU_CLOCK_HZ                      (SystemCoreClock)
#define configTICK_RATE_HZ                      1000  /* 1 ms tick */
#define configTICK_TYPE_WIDTH_IN_BITS           TICK_TYPE_WIDTH_32_BITS
#define configMAX_PRIORITIES                    6     /* idle + 5 application tasks */
#define configMINIMAL_STACK_SIZE                128   /* words, used by the idle task */
#define configMAX_TASK_NAME_LEN                 12

/* ---- Features ----------------------------------------------------------- */
#define configUSE_TASK_NOTIFICATIONS            1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             0
#define configUSE_COUNTING_SEMAPHORES           0
#define configUSE_QUEUE_SETS                    0
#define configQUEUE_REGISTRY_SIZE               8     /* names queues for the debugger */
#define configUSE_TIMERS                        0     /* no software timers yet */
#define configUSE_NEWLIB_REENTRANT              0
#define configENABLE_BACKWARD_COMPATIBILITY     0

/* ---- Memory: all objects are created once at startup, never freed ------ */
#define configSUPPORT_STATIC_ALLOCATION         0
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configTOTAL_HEAP_SIZE                   ((size_t)(10 * 1024))  /* 7 tasks ~8 KB, see heap free log */

/* ---- Hooks and error detection ------------------------------------------ */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configUSE_MALLOC_FAILED_HOOK            1
#define configASSERT(x)                         if ((x) == 0) { vAssertCalled(__FILE__, __LINE__); }

/* ---- Debug support (RTOS view in VS Code) ------------------------------- */
#define configUSE_TRACE_FACILITY                1
#define configRECORD_STACK_HIGH_ADDRESS         1
#define configGENERATE_RUN_TIME_STATS           0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/* ---- Interrupt priorities ----------------------------------------------- */
#define configPRIO_BITS                               4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY       15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY  5
#define configKERNEL_INTERRUPT_PRIORITY \
    (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/* ---- Optional API functions --------------------------------------------- */
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskDelayUntil                 1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelete                     0
#define INCLUDE_vTaskPrioritySet                0
#define INCLUDE_uxTaskPriorityGet               0
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_uxTaskGetStackHighWaterMark     1

/* ---- Map kernel handlers onto the CMSIS vector names ---------------------
 * CubeMX is set NOT to generate SVC_Handler, PendSV_Handler, SysTick_Handler
 * (NVIC > Code generation), so the kernel provides them. */
#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#endif /* FREERTOS_CONFIG_H */
