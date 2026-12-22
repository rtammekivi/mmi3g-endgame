/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

extern void *Lex_log __asm__("d_0817fe24");

void Lex_Trace(const char *format, ...)
{
    va_list ap;

    if (Lex_log != 0) {
        va_start(ap, format);
        StarRec_PAL_vfprintf(Lex_log, format, ap);
        va_end(ap);
        StarRec_PAL_fflush(Lex_log);
    }
}
