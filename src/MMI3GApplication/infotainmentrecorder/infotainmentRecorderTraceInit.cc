/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCInfotainmentRecorderPresCtrlConstructor __asm__("d_09d01824");
extern const char nameCInfotainmentRecorderPresCtrlConstructor[] __asm__("s_096a52e8");
extern const CHBTraceInfo traceImplDsi __asm__("d_09d01818");
extern const char nameImplDsi[] __asm__("s_096a5340");
extern const CHBTraceInfo traceImplProcessCarKombiEvent __asm__("d_09d0180c");
extern const char nameImplProcessCarKombiEvent[] __asm__("s_096a5378");
extern const CHBTraceInfo traceImplProcessDiagnosticsEvent __asm__("d_09d01800");
extern const char nameImplProcessDiagnosticsEvent[] __asm__("s_096a53c0");
extern const CHBTraceInfo traceImplProcessNetBlockInformationEvent __asm__("d_09d017f4");
extern const char nameImplProcessNetBlockInformationEvent[] __asm__("s_096a540c");
extern const CHBTraceInfo traceImplEnvLogEntry __asm__("d_09d017e8");
extern const char nameImplEnvLogEntry[] __asm__("s_096a5460");

void staticInitInfotainmentRecorderTraces(int initialize, int priority) __asm__("FUN_088d251c");

void staticInitInfotainmentRecorderTraces(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceCInfotainmentRecorderPresCtrlConstructor, nameCInfotainmentRecorderPresCtrlConstructor);
    if (int c = g)
        traceInfoInit(&traceImplDsi, nameImplDsi);
    if (int c = g)
        traceInfoInit(&traceImplProcessCarKombiEvent, nameImplProcessCarKombiEvent);
    if (int c = g)
        traceInfoInit(&traceImplProcessDiagnosticsEvent, nameImplProcessDiagnosticsEvent);
    if (int c = g)
        traceInfoInit(&traceImplProcessNetBlockInformationEvent, nameImplProcessNetBlockInformationEvent);
    if (int c = g)
        traceInfoInit(&traceImplEnvLogEntry, nameImplEnvLogEntry);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceImplEnvLogEntry);
    if (int c = g)
        traceInfoFini(&traceImplProcessNetBlockInformationEvent);
    if (int c = g)
        traceInfoFini(&traceImplProcessDiagnosticsEvent);
    if (int c = g)
        traceInfoFini(&traceImplProcessCarKombiEvent);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceImplDsi);
    if (int c = g)
        traceInfoFini(&traceCInfotainmentRecorderPresCtrlConstructor);
}
