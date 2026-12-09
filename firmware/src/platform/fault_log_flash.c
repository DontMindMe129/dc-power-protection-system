#include "fault_log_flash.h"

#include <stdint.h>

#include "main.h" /* FLASH registers (CMSIS) */

#define LOG_ADDR        0x0800FC00u
#define LOG_PAGE_SIZE   1024u

#define ERASED          0xFFFFu
#define MARK_SET        0xA5C3u
#define MARK_HANDLED    0x3C5Au

typedef struct {
    uint16_t set;
    uint16_t clear;
} slot_t;

#define SLOT_COUNT  (LOG_PAGE_SIZE / sizeof(slot_t))
#define SLOTS       ((volatile const slot_t *)LOG_ADDR)

/* Cached page state, rebuilt by scan(). */
static bool     s_scanned;  /* false until the first scan() */
static bool     s_active;   /* an active or corrupt slot exists */
static uint32_t s_next;     /* first slot after the last used one */

/* Task owns the Flash controller; an ISR must not touch it now. */
static volatile bool s_busy;
static volatile bool s_pending;

/* ---- Flash controller, registers only (the HAL keeps a lock an ISR
 *      cannot wait for). Callers guarantee exclusive access. ---- */

static void flash_unlock(void)
{
    if (FLASH->CR & FLASH_CR_LOCK) {
        FLASH->KEYR = FLASH_KEY1;
        FLASH->KEYR = FLASH_KEY2;
    }
    while (FLASH->SR & FLASH_SR_BSY) {
    }
    FLASH->SR = FLASH_SR_EOP | FLASH_SR_PGERR | FLASH_SR_WRPRTERR; /* write 1 to clear */
}

static void flash_lock(void)
{
    FLASH->CR |= FLASH_CR_LOCK;
}

static bool program_halfword(volatile const uint16_t *addr, uint16_t value)
{
    flash_unlock();
    FLASH->CR |= FLASH_CR_PG;
    *(volatile uint16_t *)addr = value;
    while (FLASH->SR & FLASH_SR_BSY) {
    }
    FLASH->CR &= ~FLASH_CR_PG;
    flash_lock();
    return *addr == value;
}

static void erase_page(void)
{
    flash_unlock();
    FLASH->CR |= FLASH_CR_PER;
    FLASH->AR = LOG_ADDR;
    FLASH->CR |= FLASH_CR_STRT;
    while (FLASH->SR & FLASH_SR_BSY) {
    }
    FLASH->CR &= ~FLASH_CR_PER;
    flash_lock();
}

/* ---- log logic ---- */

static void scan(void)
{
    bool active = false;
    uint32_t next = 0;

    for (uint32_t i = 0; i < SLOT_COUNT; i++) {
        slot_t s = SLOTS[i];
        if (s.set == ERASED && s.clear == ERASED)
            continue;
        next = i + 1u;
        if (!(s.set == MARK_SET && s.clear == MARK_HANDLED))
            active = true;   /* active, or corrupt: treated the same */
    }
    s_active = active;
    s_next = next;
    s_scanned = true;
}

static void write_record(void)
{
    /* EXTI is live from MX_GPIO_Init(), before fault_log_init() runs. */
    if (!s_scanned)
        scan();
    if (s_active)
        return;              /* idempotent: one active record is enough */
    if (s_next >= SLOT_COUNT)
        return;              /* full: cannot happen, clear erases a full page */

    (void)program_halfword(&SLOTS[s_next].set, MARK_SET);
    /* Even if programming failed, the slot is no longer empty and reads
     * as corrupt = active on the next boot. */
    s_active = true;
    s_next++;
}

static void task_begin(void)
{
    s_busy = true;
}

static void task_end(void)
{
    s_busy = false;
    /* An ISR that arrived while busy left its write for us. If another
     * one arrives right now it sees busy == false and writes itself;
     * both paths are idempotent. */
    if (s_pending) {
        s_pending = false;
        s_busy = true;
        write_record();
        s_busy = false;
    }
}

void fault_log_init(void)
{
    task_begin();
    scan();
    task_end();
}

bool fault_log_ocp_record(void)
{
    return s_active;
}

void fault_log_write_ocp(void)
{
    task_begin();
    write_record();
    task_end();
}

void fault_log_write_ocp_from_isr(void)
{
    if (s_busy)
        s_pending = true;    /* task is mid-operation: it finishes our write */
    else
        write_record();      /* priority 0: nothing can preempt us here */
}

bool fault_log_clear_ocp(void)
{
    task_begin();

    for (uint32_t i = 0; i < s_next; i++) {
        if (SLOTS[i].set == MARK_SET && SLOTS[i].clear == ERASED)
            (void)program_halfword(&SLOTS[i].clear, MARK_HANDLED);
    }
    scan();

    /* Corrupt slots cannot be marked; a full page cannot take a new record. */
    if (s_active || s_next >= SLOT_COUNT) {
        erase_page();
        scan();
    }

    bool ok = !s_active;
    task_end();
    return ok;
}
