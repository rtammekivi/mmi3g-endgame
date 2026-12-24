/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGInterleavedSoarTerrain.h"
#include "CGSoarTerrainProxy.h"
#include "CHBTrace.h"

extern const char textGenerating[] __asm__("s_09a14d54");
extern const char textNoLevel[] __asm__("s_09a14d84");
extern const CHBTraceInfo traceFillArray __asm__("d_09d8adf4");

void CGInterleavedSoarTerrain::fillArray(CGMeshIndexCache &heights, const CGMeshIndex &index)
{
    CHBTrace trace(&traceFillArray);
    trace.info(textGenerating, index.x(), index.y(), index.level());
    m_isComplete = 1;
    unsigned short count = 0;
    if (m_proxy->getLevelCount(count)) {
        m_isComplete = 0;
        return;
    }
    if (index.level() <= count) {
        CGSoarTriangle bottom(m_roots[0]);
        CGSoarTriangle right(m_roots[1]);
        CGSoarTriangle top(m_roots[2]);
        CGSoarTriangle left(m_roots[3]);
        select(bottom, right, top, left, index);
        int rest = count - index.level();
        unsigned char level = 2 * rest - 1;
        if (level > 5)
            level = 5;
        m_shift = rest - ((level + 1) >> 1);
        refineAll(heights, index.level() != count, bottom, right, top, left, index.level(), level);
    } else {
        trace.error(textNoLevel);
    }
}
