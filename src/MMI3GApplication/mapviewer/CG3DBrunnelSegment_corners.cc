/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

template <> SGBrunnelCorner &CHBList<SGBrunnelCorner>::operator[](int index) __asm__("FUN_092daa10");

extern const CHBTraceInfo traceCopyCorners __asm__("d_09d89988");
extern const char textOffset[] __asm__("s_09a08384");

enum { StepCount = 3 };

void CGBrunnelRouteSegment::copyCorners(int step, int index)
{
    CHBTrace trace(&traceCopyCorners);
    do {
        trace.info(textOffset, index, m_layers[0].count(), m_layers[1].count(), m_layers[2].count(), m_layers[3].count(), m_layers[4].count(), m_layers[5].count(), m_corners.count(), step);
    } while (0);
    for (int i = step; i < step + StepCount; i++) {
        m_corners[index++] = m_layers[i][0];
        int j;
        for (j = 0; j < m_layers[i].count(); j++)
            m_corners[index + j] = m_layers[i][j];
        int last = index + j;
        m_corners[last] = m_layers[i][m_layers[i].count() - 1];
        index = last + 1;
    }
}
