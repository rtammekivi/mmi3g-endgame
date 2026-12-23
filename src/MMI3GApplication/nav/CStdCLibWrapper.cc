/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 memset=0x0804b7cc */
#include "CHBLogdevStream.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

extern const CHBTraceInfo traceMemset __asm__("d_09d10194");
extern const CHBTraceInfo traceMemcpy __asm__("d_09d101a0");
extern const char s_badMemcpy[] __asm__("s_098597e0");
extern const char s_badMemset[] __asm__("s_0985981c");

void *memcpyFWWrap(void *to, const void *from, unsigned size)
{
    CHBTrace trace(&traceMemcpy);
    int isValid = to != 0 && from != 0;
    if (isValid)
        memcpy(to, from, size);
    else
        trace.info(s_badMemcpy, to, from);
    return to;
}

void *memsetFWWrap(void *to, int value, unsigned size)
{
    CHBTrace trace(&traceMemset);
    int isValid = to != 0 && size != 0;
    if (isValid)
        memset(to, value, size);
    else
        trace.info(s_badMemset);
    return to;
}
