/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo traceMutePinWorker0 __asm__("d_09cfb1d8");
extern const char nameMutePinWorker0[] __asm__("s_096347b8");
extern const CHBTraceInfo traceMutePinWorker1 __asm__("d_09cfb1d4");
extern const char nameMutePinWorker1[] __asm__("s_096347f0");

void staticInitMutePinWorker(int initialize, int priority) __asm__("FUN_087ed528");

void staticInitMutePinWorker(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceMutePinWorker0, nameMutePinWorker0);
    if (int c = g)
        eventInfoInit(&traceMutePinWorker1, nameMutePinWorker1);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&traceMutePinWorker1);
    if (int c = g)
        traceInfoFini(&traceMutePinWorker0);
}
