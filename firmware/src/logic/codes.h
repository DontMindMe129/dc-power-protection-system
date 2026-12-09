/*
 * Shared codes: system states, fault causes, warnings and command results.
 * Pure C, no HAL/RTOS: used by logic/, app/ and the host unit tests.
 */
#ifndef CODES_H
#define CODES_H

#include <stdint.h>

/* System states, Design Spec 6.1 / SW Spec 6.1. */
typedef enum {
    ST_INITIALIZING = 0,
    ST_READY,
    ST_RUNNING,
    ST_WARNING,
    ST_FAULT,
    ST_RECOVERING,
} sys_state_t;

/*
 * Fault causes (bitmask). Several can be held at once (Design Spec 6.5
 * "nhiều lỗi đồng thời"); recovery clears all of them together.
 */
enum {
    FAULT_VIN_UV_LEVEL = 1u << 0,  /* V_in reached the under-voltage trip level   */
    FAULT_VIN_UV_TIME  = 1u << 1,  /* V_in stayed in the UV warning band too long */
    FAULT_VIN_OV_LEVEL = 1u << 2,  /* V_in reached the over-voltage trip level    */
    FAULT_VIN_OV_TIME  = 1u << 3,  /* V_in stayed in the OV warning band too long */
    FAULT_I_LEVEL      = 1u << 4,  /* I_load exceeded the software trip level     */
    FAULT_I_TIME       = 1u << 5,  /* I_load stayed in the high-current band too long */
    FAULT_VDROP        = 1u << 6,  /* V_drop reached the trip level while ON      */
    FAULT_HW_OCP       = 1u << 7,  /* hardware over-current latch (PB12)          */
    FAULT_POWER        = 1u << 8,  /* POWER_GOOD_MCU went LOW (PB14)              */
    FAULT_DATA         = 1u << 9,  /* measurement data became invalid while ON    */
    FAULT_CONFIG       = 1u << 10, /* active (default) configuration invalid      */
    FAULT_CLOCK        = 1u << 11, /* HSE clock failure (CSS); needs a reset      */
    FAULT_INIT_TIMEOUT = 1u << 12, /* startup could not get valid data in time    */
};
#define FAULT_COUNT 13u

/* Current warnings (bitmask), FR-08. */
enum {
    WARN_VIN_LOW  = 1u << 0,
    WARN_VIN_HIGH = 1u << 1,
    WARN_I_HIGH   = 1u << 2,
    WARN_VDROP    = 1u << 3,
};
#define WARN_COUNT 4u

/* Result of the last user command handled by the state machine. */
typedef enum {
    RES_NONE = 0,
    RES_ON_OK,
    RES_ON_REJECTED_STATE,     /* ON outside READY: not stored for later (SW Spec 6.1) */
    RES_ON_REJECTED_DATA,      /* measurement not valid: ON blocked (SW Spec 3)      */
    RES_ON_REJECTED_VIN,       /* V_in outside the range allowed by the config       */
    RES_OFF_OK,
    RES_RECOVER_OK,            /* back to READY, output still OFF                    */
    RES_RECOVER_REJECTED_STATE,
    /* Recovery checks not met (FR-11 "thong bao ly do"), first failing check: */
    RES_RECOVER_FAIL_POWER,    /* POWER_GOOD_MCU LOW or a power event             */
    RES_RECOVER_FAIL_DATA,     /* no valid measurement                            */
    RES_RECOVER_FAIL_CONFIG,   /* active configuration invalid                    */
    RES_RECOVER_FAIL_VIN,      /* V_in outside the range allowed by the config    */
    RES_RECOVER_FAIL_ACTIVE,   /* a trip condition / HW_OCP event still present   */
    RES_RECOVER_FAIL_CLEAR,    /* HW_OCP latch still set after the clear pulse       */
    RES_RECOVER_FAIL_CLOCK,    /* clock fault cannot be recovered without a reset    */
} sm_result_t;

const char *state_name(sys_state_t s);         /* "RUNNING" ...      */
const char *fault_short_name(uint32_t bit);    /* "UVL", "HWOCP" ... */
const char *warn_short_name(uint32_t bit);     /* "VL", "IH" ...     */
const char *result_text(sm_result_t r);        /* <= 21 chars        */

#endif /* CODES_H */
