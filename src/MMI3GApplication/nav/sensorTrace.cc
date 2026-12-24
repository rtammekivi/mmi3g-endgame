/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 memcpy=0x08049910 */
#include "CSensorPhalanx.h"

void traceSensor(void *context, int kind, const char *format, ...) __asm__("FUN_09378ea0");

void traceSensor(void *context, int kind, const char *format, ...)
{
    int level;
    va_list arguments;
    __builtin_va_start(arguments, format);
    if (kind == 3) {
        level = TRACE_WARNING;
    } else {
        level = TRACE_INFO;
        if (kind == 4)
            level = TRACE_IMPORTANT;
    }
    sensorPhalanx()->traceList(level, format, arguments);
}
