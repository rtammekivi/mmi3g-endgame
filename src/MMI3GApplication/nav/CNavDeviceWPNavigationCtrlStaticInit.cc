/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_081c7ae4");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a76070");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a76064");
extern const char textProcessEvent[] __asm__("s_0940d854");
extern const CHBTraceInfo traceOnCommand __asm__("d_09a76058");
extern const char textOnCommand[] __asm__("s_0940d894");
extern const CHBTraceInfo traceSendMOSTParamError __asm__("d_09a7604c");
extern const char textSendMOSTParamError[] __asm__("s_0940d8d0");
extern const CHBTraceInfo traceHandleSendMOSTError __asm__("d_09a76040");
extern const char textHandleSendMOSTError[] __asm__("s_0940d914");

void staticInitNavDeviceWPNavigationCtrl(int initialize, int priority) __asm__("FUN_081c79c0");

void staticInitNavDeviceWPNavigationCtrl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOnCommand, textOnCommand);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendMOSTParamError, textSendMOSTParamError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHandleSendMOSTError, textHandleSendMOSTError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHandleSendMOSTError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendMOSTParamError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOnCommand);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
}
