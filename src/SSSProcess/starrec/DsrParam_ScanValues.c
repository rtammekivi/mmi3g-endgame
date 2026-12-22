/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

#include <stdarg.h>

int DsrParam_ScanValuesV(void *param, const char *name, va_list args) __asm__("FUN_080aa4e4");
int DsrParam_ScanValues(void *param, const char *name, ...) __asm__("FUN_080aadb8");

int DsrParam_ScanValues(void *param, const char *name, ...)
{
    va_list args;

    va_start(args, name);
    return DsrParam_ScanValuesV(param, name, args);
}
