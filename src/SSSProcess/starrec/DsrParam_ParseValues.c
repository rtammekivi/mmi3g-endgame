/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

int DsrParam_ParseValuesV(void *param, const char *name, va_list args) __asm__("FUN_080a9b4c");
int DsrParam_ParseValues(void *param, const char *name, ...) __asm__("FUN_080aa10c");

int DsrParam_ParseValues(void *param, const char *name, ...)
{
    va_list args;

    va_start(args, name);
    return DsrParam_ParseValuesV(param, name, args);
}
