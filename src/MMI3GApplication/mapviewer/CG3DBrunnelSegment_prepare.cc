/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern "C" float fabsf(float value) __asm__("FUN_08049f68");

extern const CHBTraceInfo tracePrepare __asm__("d_09d899ac");
extern const char textStart[] __asm__("s_09a083c4");
extern const char textEnd[] __asm__("s_09a08400");
extern const char textHeights[] __asm__("s_09a08438");
extern const char textRebuild[] __asm__("s_09a08448");
extern const char textGeometry[] __asm__("s_09a08468");

void CGBrunnelRouteSegment::prepare(SGBrunnelVertex first, SGBrunnelVertex last, float scale, int isElevated, int isCarmine)
{
    CHBTrace trace(&tracePrepare);
    trace.info(textStart, first.x(), first.y(), first.z(), m_start.x(), m_start.y(), m_start.z());
    trace.info(textEnd, last.x(), last.y(), last.z(), m_end.x(), m_end.y(), m_end.z());
    m_buffer.m_isChanged = 0;
    if (fabsf(m_start.z() - first.z()) > 1 || fabsf(m_end.z() - last.z()) > 1) {
        trace.info(textHeights);
        int hasHeights = isElevated || (first.z() != 0 && last.z() != 0);
        m_start = first;
        m_end = last;
        if (hasHeights) {
            updateHeights();
            m_buffer.m_isChanged = 1;
        }
    }
    int isChanged = m_buffer.m_isChanged;
    if (m_isChanged || m_436 != scale) {
        trace.info(textRebuild);
        for (int i = 0; i < 2; i++) {
            createLayers(i != 0, scale, isCarmine);
            copyCorners(i * 3, i * (m_layers[0].count() * 3 + 6));
        }
        m_436 = scale;
        m_isChanged = 0;
        m_buffer.m_isChanged = 1;
        isChanged = 0;
    }
    if (isChanged) {
        trace.info(textGeometry);
        copyCorners(0, 0);
        copyCorners(3, m_layers[0].count() * 3 + 6);
        m_isChanged = 0;
    }
}
