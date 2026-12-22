/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_08e3f754");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09d110ac");
extern const CHBTraceInfo traceOperatorEqual __asm__("d_09d110a0");
extern const char textOperatorEqual[] __asm__("s_09869b74");
extern const CHBTraceInfo traceDump __asm__("d_09d11094");
extern const char textDump[] __asm__("s_09869bac");

void staticInitNavLocationDescriptor(int initialize, int priority) __asm__("FUN_08e3a07c");

void staticInitNavLocationDescriptor(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOperatorEqual, textOperatorEqual);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDump, textDump);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDump);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOperatorEqual);
}
