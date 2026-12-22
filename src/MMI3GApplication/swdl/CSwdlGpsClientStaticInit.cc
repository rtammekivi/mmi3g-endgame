/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"

inline void *operator new(unsigned, void *place) throw()
{
    return place;
}

class CASWDLString;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructSwdlString(CASWDLString *string, const char *text) __asm__("FUN_08609af8");
void destroySwdlString(CASWDLString *string) __asm__("FUN_08609ae0");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceProcessJobFinishedEvent __asm__("d_09ce4c48");
extern const char textProcessJobFinishedEvent[] __asm__("s_095c2474");
extern const CHBTraceInfo traceOnSystemFileOpened __asm__("d_09ce4c3c");
extern const char textOnSystemFileOpened[] __asm__("s_095c24b0");
extern const CHBTraceInfo traceOnBlockExReceived __asm__("d_09ce4c30");
extern const char textOnBlockExReceived[] __asm__("s_095c24e8");
extern const CHBTraceInfo traceOnReceivedDeviceDescription __asm__("d_09ce4c24");
extern const char textOnReceivedDeviceDescription[] __asm__("s_095c2520");
extern const CHBTraceInfo traceTriggerUpdate __asm__("d_09ce4c18");
extern const char textTriggerUpdate[] __asm__("s_095c2560");
extern CHBString defaultString __asm__("d_09ce4c14");
extern CASWDLString aSWDLStringMuGPS __asm__("d_09ce4c08");
extern const char textMuGPS[] __asm__("s_095c2594");

void staticInitSwdlGpsClient(int initialize, int priority) __asm__("FUN_086aaf24");

void staticInitSwdlGpsClient(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceProcessJobFinishedEvent, textProcessJobFinishedEvent);
    if (int c = g)
        traceInfoInit(&traceOnSystemFileOpened, textOnSystemFileOpened);
    if (int c = g)
        traceInfoInit(&traceOnBlockExReceived, textOnBlockExReceived);
    if (int c = g)
        traceInfoInit(&traceOnReceivedDeviceDescription, textOnReceivedDeviceDescription);
    if (int c = g)
        traceInfoInit(&traceTriggerUpdate, textTriggerUpdate);
    if (int c = g)
        new (&defaultString) CHBString;
    if (int c = g)
        constructSwdlString(&aSWDLStringMuGPS, textMuGPS);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        destroySwdlString(&aSWDLStringMuGPS);
    if (int c = g)
        destroyString(&defaultString);
    if (int c = g)
        traceInfoFini(&traceTriggerUpdate);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceOnReceivedDeviceDescription);
    if (int c = g)
        traceInfoFini(&traceOnBlockExReceived);
    if (int c = g)
        traceInfoFini(&traceOnSystemFileOpened);
    if (int c = g)
        traceInfoFini(&traceProcessJobFinishedEvent);
}
