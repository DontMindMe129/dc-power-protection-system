/*
 * fault_log_flash: the persistent "HW_OCP held" record (SW Spec 6.2, 7).
 *
 * Page: last 1 KB of Flash (0x0800FC00), kept out of the image by the
 * linker script. 256 slots of two halfwords, erased = 0xFFFF:
 *
 *   set     clear     meaning
 *   FFFF    FFFF      empty
 *   A5C3    FFFF      active record: HW_OCP held, not yet recovered
 *   A5C3    3C5A      handled (recovery succeeded)
 *   other combination corrupt (power lost while programming) -> as active
 *
 * Writing a record = programming one halfword (~50-70 us), safe in an ISR.
 * Clearing = programming the "clear" halfword; the page is erased (20-40 ms,
 * the CPU stalls on every Flash fetch meanwhile, ISRs included) only from
 * fault_log_clear_ocp(), which runs during recovery with the output OFF.
 *
 * Concurrency: the PB12 ISR (priority 0) and the core task can both write.
 * Task-side calls mark the module busy; an ISR arriving then only leaves a
 * pending request that the task completes before returning. Writes are
 * idempotent: with an active record already present they do nothing.
 */
#ifndef FAULT_LOG_FLASH_H
#define FAULT_LOG_FLASH_H

#include <stdbool.h>

/* Task context, once at boot before the scheduler. Scans the page. */
void fault_log_init(void);

/* Active or corrupt record present -> sm_in_t.ocp_record. */
bool fault_log_ocp_record(void);

/* Store "HW_OCP held". Task context (sm_out_t.write_ocp_record). */
void fault_log_write_ocp(void);

/* Same, from the PB12 EXTI ISR only. */
void fault_log_write_ocp_from_isr(void);

/*
 * Mark every record handled; erase the page if a slot cannot be marked or
 * the page is full. Task context, output OFF only (sm_out_t.clear_ocp_record).
 * Returns true when no active record remains.
 */
bool fault_log_clear_ocp(void);

#endif /* FAULT_LOG_FLASH_H */
