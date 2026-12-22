/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_081c3bb8");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a75fe4");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a75fd8");
extern const char textProcessEvent[] __asm__("s_0940ce64");
extern const CHBTraceInfo traceOnCommand __asm__("d_09a75fcc");
extern const char textOnCommand[] __asm__("s_0940cea8");

void staticInitNavDeviceIntersectionZoomCtrl(int initialize, int priority) __asm__("FUN_081c3adc");

void staticInitNavDeviceIntersectionZoomCtrl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOnCommand, textOnCommand);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOnCommand);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
}
