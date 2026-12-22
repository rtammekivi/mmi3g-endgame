/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

struct CEvTime;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructTraceScope(const CHBTraceInfo *scope, const char *name, int level) __asm__("FUN_080795f8");
void constructVersion(CEvTime *version, int major, int minor, int patch) __asm__("FUN_08084d2c");
void evTimeFini(CEvTime *time) __asm__("FUN_08084da2");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo tracePersistence __asm__("d_09a6b8e0");
extern const char textPersistence[] __asm__("s_093d7e58");
extern const CHBTraceInfo dummyScope __asm__("d_09a6b8d4");
extern const char textCHBTraceScopeManagerSDummy[] __asm__("s_093d7e90");
extern CEvTime persistenceVersion __asm__("d_09a6b8cc");

void staticInitHBTraceScopeManager(int initialize, int priority) __asm__("FUN_08095960");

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
