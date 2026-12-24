/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN15SGMapLineStylesC1Ev=0x09336a00 _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN14CGMapLineFlagsD1Ev=0x0926a286 _ZN11CGNameColorC1Ej=0x08cf939e _ZN14CGDrawPolylineC1Ei=0x09256c40 _ZN14CGDrawPolylineD1Ev=0x09256aac */
#include "CGDrawJob.h"
#include "CGMapLineStyles.h"

void CGDrawJob::drawTileFrame(const CGDrawFrameRequest *request, int isReady, int isSelected)
{
    if (!request)
        return;
    const CGDrawQuad &quad = request->m_quad;
    SGMapLineStyles styles;
    styles.m_middleLine.m_width = -1;
    styles.m_middleLine.m_borderWidth = 3;
    styles.m_bottomLine.m_borderWidth = 0;
    if (!m_readyLine) {
        styles.m_middleLine.m_colors[0] = CGNameColor(0xff0000ff);
        styles.m_middleLine.m_colors[1] = CGNameColor(0xff0000ff);
        m_readyLine = m_owner->m_pool->allocateLine(styles);
    }
    if (!m_pendingLine) {
        styles.m_middleLine.m_colors[0] = CGNameColor(0xff000000);
        styles.m_middleLine.m_colors[1] = CGNameColor(0xff000000);
        m_pendingLine = m_owner->m_pool->allocateLine(styles);
    }
    if (!m_selectedLine) {
        styles.m_middleLine.m_colors[0] = CGNameColor(0xffff0000);
        styles.m_middleLine.m_colors[1] = CGNameColor(0xffff0000);
        m_selectedLine = m_owner->m_pool->allocateLine(styles);
    }
    if (m_readyLine && m_pendingLine) {
        CGDrawPolyline line(4);
        line.append(quad.corner(0));
        line.append(quad.corner(1));
        line.append(quad.corner(3));
        line.append(quad.corner(2));
        if (isSelected)
            m_owner->m_pool->drawRing(line, m_selectedLine, 1000);
        else
            m_owner->m_pool->draw(line, isReady ? m_readyLine : m_pendingLine, 0x7fffffff);
    }
}
