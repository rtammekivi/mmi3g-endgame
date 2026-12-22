/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: memcpy=0x08049910 */
#include "tmcTrace.h"

extern const char textDump[] __asm__("s_0942f4a8");
extern const char textAscii85[] __asm__("s_0942f4b0");

typedef void (*TraceData)(CTmcTraceLevel *level, const char *name, const void *data, int size);

void traceLevelNested(CTmcTraceLevel *level) __asm__("FUN_08e83488");
void traceHex(CTmcTraceLevel *level, const char *name, const void *data, int size) __asm__("FUN_08e82d44");
void traceAscii85(CTmcTraceLevel *level, const char *name, const void *data, int size) __asm__("FUN_08e82e0c");
void tmcTraceData(const char *name, int nested, const void *data, int size, TraceData trace) __asm__("FUN_08261158");

void tmcTraceData(const char *name, int nested, const void *data, int size, TraceData trace)
{
    CTmcTraceLevel *level = &tmcDump;
    CTmcTraceLevel copy;
    if (nested) {
        copy = tmcDump;
        level = &copy;
        traceLevelNested(&copy);
    }
    if (trace)
        trace(level, name, data, size);
}

void tmcTraceHex(const char *name, int nested, const void *data, int size)
{
    tmcTraceData(name ? name : textDump, nested, data, size, traceHex);
}

void tmcTraceAscii85(const char *name, int nested, const void *data, int size)
{
    tmcTraceData(name ? name : textAscii85, nested, data, size, traceAscii85);
}
