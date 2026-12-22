/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CGVertexFormat {
public:
    void construct(const int &components, const int &stride) __asm__("FUN_08121294");
    void destroy() __asm__("FUN_081135f0");
};

extern CGVertexFormat defaultVertexFormat __asm__("d_09da9c50");
extern const CHBTraceInfo traceCGVBOManagerAlloc __asm__("d_09da9cdc");
extern const char textCGVBOManagerAlloc[] __asm__("s_09a272c4");
extern const CHBTraceInfo traceCGVBOManagerFree __asm__("d_09da9cd0");
extern const char textCGVBOManagerFree[] __asm__("s_09a272f0");
extern const CHBTraceInfo traceCGVBOManagerBind __asm__("d_09da9cc4");
extern const char textCGVBOManagerBind[] __asm__("s_09a2731c");
extern const CHBTraceInfo traceCGVBOManagerUnbind __asm__("d_09da9cb8");
extern const char textCGVBOManagerUnbind[] __asm__("s_09a27348");
extern const CHBTraceInfo traceCGVBOManagerLoad __asm__("d_09da9cac");
extern const char textCGVBOManagerLoad[] __asm__("s_09a27378");
extern const CHBTraceInfo traceCGVBOManagerClear __asm__("d_09da9ca0");
extern const char textCGVBOManagerClear[] __asm__("s_09a273a4");
extern const CHBTraceInfo traceCGVBOManagerVertexPointer __asm__("d_09da9c94");
extern const char textCGVBOManagerVertexPointer[] __asm__("s_09a273d0");
extern const CHBTraceInfo traceCGVBOManagerTexCoordPointer __asm__("d_09da9c88");
extern const char textCGVBOManagerTexCoordPointer[] __asm__("s_09a27404");
extern const CHBTraceInfo traceCGVBOManagerColorPointer __asm__("d_09da9c7c");
extern const char textCGVBOManagerColorPointer[] __asm__("s_09a2743c");
extern const CHBTraceInfo traceCGVBOManagerNormalPointer __asm__("d_09da9c70");
extern const char textCGVBOManagerNormalPointer[] __asm__("s_09a27470");
extern const CHBTraceInfo traceCGVBOManagerRemoveFreeBuffer __asm__("d_09da9c64");
extern const char textCGVBOManagerRemoveFreeBuffer[] __asm__("s_09a274a4");
extern const CHBTraceInfo traceCGVBOManagerDump __asm__("d_09da9c58");
extern const char textCGVBOManagerDump[] __asm__("s_09a274dc");

void staticInitCGVBOManager(int initialize, int priority) __asm__("FUN_093c505c");

void staticInitCGVBOManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerAlloc, textCGVBOManagerAlloc);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerFree, textCGVBOManagerFree);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerBind, textCGVBOManagerBind);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerUnbind, textCGVBOManagerUnbind);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerLoad, textCGVBOManagerLoad);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerClear, textCGVBOManagerClear);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerVertexPointer, textCGVBOManagerVertexPointer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerTexCoordPointer, textCGVBOManagerTexCoordPointer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerColorPointer, textCGVBOManagerColorPointer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerNormalPointer, textCGVBOManagerNormalPointer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerRemoveFreeBuffer, textCGVBOManagerRemoveFreeBuffer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGVBOManagerDump, textCGVBOManagerDump);
    if (int now = priority == 0xffff && initialize == 1)
        defaultVertexFormat.construct(3, 16);
    if (int now = priority == 0xffff && initialize == 0)
        defaultVertexFormat.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerDump);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerRemoveFreeBuffer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerNormalPointer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerColorPointer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerTexCoordPointer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerVertexPointer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerClear);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerLoad);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerUnbind);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerBind);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerFree);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGVBOManagerAlloc);
}
