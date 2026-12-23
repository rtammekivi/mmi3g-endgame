/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
class CHBTraceInfo;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080507d4");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08050870");
extern const CHBTraceInfo traceThreadTerminated __asm__("d_08080ccc");
extern const CHBTraceInfo traceComponentLoaded __asm__("d_08080cc0");
extern const CHBTraceInfo traceWatchdogWarning __asm__("d_08080cb4");
extern const char threadTerminatedName[] __asm__("s_0807d8f4");
extern const char componentLoadedName[] __asm__("s_0807d938");
extern const char watchdogWarningName[] __asm__("s_0807d97c");
void rootServiceTraces(int initialize, int priority) __asm__("FUN_0806e534");

void rootServiceTraces(int initialize, int priority)
{
    int all = 0xffff;
    int selected = priority == all && initialize == 1;
    if (int now = selected)
        traceInfoInit(&traceThreadTerminated, threadTerminatedName);
    if (int now = selected)
        traceInfoInit(&traceComponentLoaded, componentLoadedName);
    if (int now = selected)
        traceInfoInit(&traceWatchdogWarning, watchdogWarningName);
    selected = priority == all && initialize == 0;
    if (int now = selected)
        traceInfoFini(&traceWatchdogWarning);
    if (int now = selected)
        traceInfoFini(&traceComponentLoaded);
    if (int now = selected)
        traceInfoFini(&traceThreadTerminated);
}
