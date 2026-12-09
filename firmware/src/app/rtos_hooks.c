/*
 * FreeRTOS error hooks. Every unrecoverable error ends in fatal_error().
 */
#include "FreeRTOS.h"
#include "task.h"

#include "fatal.h"

void vAssertCalled(const char *file, int line)
{
    fatal_error(file, line);
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *task_name)
{
    (void)task;
    fatal_error(task_name, -1);   /* name of the task that overflowed */
}

void vApplicationMallocFailedHook(void)
{
    fatal_error("malloc", -2);
}
