#include "codes.h"

const char *state_name(sys_state_t s)
{
    switch (s) {
    case ST_INITIALIZING: return "INIT";
    case ST_READY:        return "READY";
    case ST_RUNNING:      return "RUNNING";
    case ST_WARNING:      return "WARNING";
    case ST_FAULT:        return "FAULT";
    case ST_RECOVERING:   return "RECOVER";
    }
    return "?";
}

const char *fault_short_name(uint32_t bit)
{
    switch (bit) {
    case FAULT_VIN_UV_LEVEL: return "UVL";
    case FAULT_VIN_UV_TIME:  return "UVT";
    case FAULT_VIN_OV_LEVEL: return "OVL";
    case FAULT_VIN_OV_TIME:  return "OVT";
    case FAULT_I_LEVEL:      return "OCL";
    case FAULT_I_TIME:       return "OCT";
    case FAULT_VDROP:        return "VDR";
    case FAULT_HW_OCP:       return "HWOCP";
    case FAULT_POWER:        return "PWR";
    case FAULT_DATA:         return "DATA";
    case FAULT_CONFIG:       return "CFG";
    case FAULT_CLOCK:        return "CLK";
    case FAULT_INIT_TIMEOUT: return "INIT";
    default:                 return "?";
    }
}

const char *warn_short_name(uint32_t bit)
{
    switch (bit) {
    case WARN_VIN_LOW:  return "VL";
    case WARN_VIN_HIGH: return "VH";
    case WARN_I_HIGH:   return "IH";
    case WARN_VDROP:    return "VDR";
    default:            return "?";
    }
}

const char *result_text(sm_result_t r)
{
    switch (r) {
    case RES_NONE:                   return "";
    case RES_ON_OK:                  return "OUTPUT ON";
    case RES_ON_REJECTED_STATE:      return "ON REJECTED: STATE";
    case RES_ON_REJECTED_DATA:       return "ON REJECTED: NO DATA";
    case RES_ON_REJECTED_VIN:        return "ON REJECTED: VIN";
    case RES_OFF_OK:                 return "OUTPUT OFF";
    case RES_RECOVER_OK:             return "RECOVERED, OUT OFF";
    case RES_RECOVER_REJECTED_STATE: return "NOTHING TO RECOVER";
    case RES_RECOVER_FAIL_POWER:     return "RECOVER FAIL: POWER";
    case RES_RECOVER_FAIL_DATA:      return "RECOVER FAIL: NO DATA";
    case RES_RECOVER_FAIL_CONFIG:    return "RECOVER FAIL: CONFIG";
    case RES_RECOVER_FAIL_VIN:       return "RECOVER FAIL: VIN";
    case RES_RECOVER_FAIL_ACTIVE:    return "RECOVER FAIL: ACTIVE";
    case RES_RECOVER_FAIL_CLEAR:     return "RECOVER FAIL: OCP";
    case RES_RECOVER_FAIL_CLOCK:     return "CLK FAIL: RESET MCU";
    }
    return "?";
}
