/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
typedef __builtin_va_list va_list;

#include "CHBSWDLDebugLog.h"

struct FILE;

int hbFormatV(char *buffer, unsigned size, const char *format, va_list arguments) __asm__("FUN_08080870");
int hbFprintf(FILE *file, const char *format, ...) __asm__("FUN_0804a7f0");

extern FILE *logFile __asm__("d_09a5c8d4");
extern const char newline[] __asm__("s_09948a8c");

void swdlDebugLog(const char *format, ...)
{
    char buffer[400];
    if (logFile) {
        va_list arguments;
        __builtin_va_start(arguments, format);
        if (hbFormatV(buffer, 400, format, arguments) == -1)
            buffer[0] = 0;
        hbFprintf(logFile, buffer);
        hbFprintf(logFile, newline);
        __builtin_va_end(arguments);
    }
}
