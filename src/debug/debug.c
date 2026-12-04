#include "../config.h"

#include "debug.h"
#include "debug_led.h"

#include "logger/log_fmt.h"
#include "status.h"

#include <nanoprintf/nanoprintf.h>

#include <stdarg.h>
//========================================================================================
#define DEBUG_BUF_LOGF_SIZE 128
//========================================================================================
void Debug_Init(void) {
    DebugLogger_Init();
    DEBUG_LOGGER_OK("Debug logger init");

    DebugLed_Init(DL_TYPE_POWER);
    DEBUG_LOGGER_OK("Debug POWER led init");

    DebugLed_SetState(DL_TYPE_POWER, 1);
    DEBUG_LOGGER_OK("Debug POWER led ON");

    DebugLed_Init(DL_TYPE_SIGNAL);
    DEBUG_LOGGER_OK("Debug signal-led init");

    DebugLed_Init(DL_TYPE_EXCEPTION);
    DEBUG_LOGGER_OK("Debug exception-led init");

    DebugLed_SetState(DL_TYPE_EXCEPTION, 1);
    DebugLed_SetState(DL_TYPE_SIGNAL, 1);
    DebugLed_SetState(DL_TYPE_POWER, 1);
}
//----------------------------------------------------------------------------------------
void Debug_Log(const enum Status status, const char* str) {
    DebugLed_SetStatus(status);

    if(str == NULL)
        return;

    switch(status) {
        case STATUS_OK: {
            DEBUG_LOGGER_OK(str);
            return;
        }
        case STATUS_ERROR: {
            DEBUG_LOGGER_ERR(str);
            return;
        }
        case STATUS_EXCEPTION: {
            DEBUG_LOGGER_EXC(str);
            return;
        }
        default: return;
    }
}
//----------------------------------------------------------------------------------------
void Debug_Logf(const enum Status status, const char* fmt, ...) {
    char buffer[DEBUG_BUF_LOGF_SIZE];

    va_list args;
    va_start(args, fmt);
    (void)npf_vsnprintf(buffer, sizeof buffer, fmt, args);
    va_end(args);

    Debug_Log(status, buffer);
}
//========================================================================================
