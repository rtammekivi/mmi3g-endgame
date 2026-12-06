/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceVideoManagementDevCtrlConfig __asm__("d_09cdb948");
extern const CHBTraceInfo traceVideoManagementDevCtrlPersistency __asm__("d_09cdbf08");
extern const CHBTraceInfo traceVideoControlInterface __asm__("d_09cdbf90");
extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");
extern const char nameVideoManagementDevCtrlConfig[] __asm__("s_0951070c");
extern const char nameVideoManagementDevCtrlPersistency[] __asm__("s_09513504");
extern const char nameVideoControlInterface[] __asm__("s_09516220");
extern const char nameVideoConnection[] __asm__("s_09517148");

void staticInitVideoManagementDevCtrlConfig(int initialize, int priority) __asm__("FUN_08427264");

void staticInitVideoManagementDevCtrlConfig(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoManagementDevCtrlConfig, nameVideoManagementDevCtrlConfig);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoManagementDevCtrlConfig);
}

void staticInitVideoManagementDevCtrlPersistency(int initialize, int priority) __asm__("FUN_0842ebb4");

void staticInitVideoManagementDevCtrlPersistency(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoManagementDevCtrlPersistency, nameVideoManagementDevCtrlPersistency);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoManagementDevCtrlPersistency);
}

void staticInitVideoControlInterface(int initialize, int priority) __asm__("FUN_084330e8");

void staticInitVideoControlInterface(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoControlInterface, nameVideoControlInterface);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoControlInterface);
}

void staticInitVideoConnection(int initialize, int priority) __asm__("FUN_08435aa8");

void staticInitVideoConnection(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoConnection, nameVideoConnection);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoConnection);
}
