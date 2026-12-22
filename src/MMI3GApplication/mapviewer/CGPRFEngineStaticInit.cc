/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CGMutex;

void constructMutex(CGMutex *mutex, int count, int flags) __asm__("FUN_080847d8");
void destroyMutex(CGMutex *mutex) __asm__("FUN_080847ec");
void operator delete[](void *memory);

class CGPRFFactory {
public:
    void construct() __asm__("FUN_08cfb624");
    void destroy() __asm__("FUN_08cfde6c");
};

class CGPRFCache {
public:
    void construct() __asm__("FUN_08cfb63c");
    void destroy() __asm__("FUN_08cfde44");
};

struct CGPRFGlyphRange {
    ~CGPRFGlyphRange() {}

    int m_first;
    int m_last;
};

struct CGPRFGlyphRanges {
    void clear()
    {
        delete[] m_ranges;
        m_ranges = 0;
    }

    CGPRFGlyphRange *m_ranges;
    int m_count;
};

extern CGPRFFactory fontFactory __asm__("d_09d0b740");
extern CGPRFCache fontCache __asm__("d_09d0b730");
extern CGMutex fontMutex __asm__("d_09d0b728");
extern CGMutex rangeMutex __asm__("d_09d0b758");
extern CGPRFGlyphRanges glyphRanges __asm__("d_09d0b750");
extern const CHBTraceInfo traceCGPRFEngineRegisterFont __asm__("d_09d0b76c");
extern const char textCGPRFEngineRegisterFont[] __asm__("s_0982e468");
extern const CHBTraceInfo traceCGPRFEngineRenderText __asm__("d_09d0b760");
extern const char textCGPRFEngineRenderText[] __asm__("s_0982e4a0");

void staticInitCGPRFEngine(int initialize, int priority) __asm__("FUN_08cfde94");

void staticInitCGPRFEngine(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGPRFEngineRegisterFont, textCGPRFEngineRegisterFont);
    if (int now = priority == 0xffff && initialize == 1)
        fontFactory.construct();
    if (int now = priority == 0xffff && initialize == 1)
        fontCache.construct();
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&fontMutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGPRFEngineRenderText, textCGPRFEngineRenderText);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&rangeMutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1) {
        glyphRanges.m_ranges = 0;
        glyphRanges.m_count = 0;
    }
    if (int now = priority == 0xffff && initialize == 0)
        glyphRanges.clear();
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&rangeMutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGPRFEngineRenderText);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&fontMutex);
    if (int now = priority == 0xffff && initialize == 0)
        fontCache.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        fontFactory.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGPRFEngineRegisterFont);
}
