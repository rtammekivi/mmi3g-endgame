/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_081c5bcc");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a7603c");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a76030");
extern const char textProcessEvent[] __asm__("s_0940d3c4");
extern const CHBTraceInfo traceOnCommand __asm__("d_09a76024");
extern const char textOnCommand[] __asm__("s_0940d400");
extern const CHBTraceInfo traceHandleWPRecording __asm__("d_09a76018");
extern const char textHandleWPRecording[] __asm__("s_0940d43c");
extern const CHBTraceInfo traceSendMOSTParamError __asm__("d_09a7600c");
extern const char textSendMOSTParamError[] __asm__("s_0940d480");
extern const CHBTraceInfo traceHandleSendMOSTError __asm__("d_09a76000");
extern const char textHandleSendMOSTError[] __asm__("s_0940d4c4");

void staticInitNavDeviceNavTrailMgtCtrl(int initialize, int priority) __asm__("FUN_081c5a68");

void staticInitNavDeviceNavTrailMgtCtrl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceOnCommand, textOnCommand);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHandleWPRecording, textHandleWPRecording);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendMOSTParamError, textSendMOSTParamError);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHandleSendMOSTError, textHandleSendMOSTError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHandleSendMOSTError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendMOSTParamError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHandleWPRecording);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceOnCommand);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
}
