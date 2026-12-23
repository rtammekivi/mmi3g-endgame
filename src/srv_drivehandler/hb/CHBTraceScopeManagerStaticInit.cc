/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBTrace.h"

struct CEvTime;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080507d4");
void constructTraceScope(const CHBTraceInfo *scope, const char *name, int level) __asm__("FUN_08050824");
void constructVersion(CEvTime *version, int major, int minor, int patch) __asm__("FUN_0805b324");
void evTimeFini(CEvTime *time) __asm__("FUN_0805b37e");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08050870");

extern const CHBTraceInfo tracePersistence __asm__("d_080807b0");
extern const char textPersistence[] __asm__("s_08078230");
extern const CHBTraceInfo dummyScope __asm__("d_080807a4");
extern const char textCHBTraceScopeManagerSDummy[] __asm__("s_08078268");
extern CEvTime persistenceVersion __asm__("d_0808079c");

void staticInitHBTraceScopeManager(int initialize, int priority) __asm__("FUN_0805e074");

void staticInitHBTraceScopeManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&tracePersistence, textPersistence);
    if (int now = priority == 0xffff && initialize == 1)
        constructTraceScope(&dummyScope, textCHBTraceScopeManagerSDummy, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructVersion(&persistenceVersion, 1, 0, 0);
    if (int now = priority == 0xffff && initialize == 0)
        evTimeFini(&persistenceVersion);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&dummyScope);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&tracePersistence);
}
