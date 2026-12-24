/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN16SGGlobePixelRectC1ERK18SGGlobePixelOffsetS2_=0x080bc2a0 _ZN16SGGlobePixelRectC1ERKS_=0x08121ba0 */
#include "CGGlobeRenderer.h"

void CGGlobeRenderer::updateBufferedRect(const SGGlobeHeightArea &area)
{
    SGGlobePixelRect rect(SGGlobePixelOffset((int)area.x(), (int)area.y()), SGGlobePixelOffset((int)area.size().m_x, (int)area.size().m_y));
    SGGlobePixelRect buffered(m_rectState.m_rect);
    if (buffered != (rect | buffered)) {
        int length = rect.width() > rect.height() ? rect.width() : rect.height();
        int margin = (length + 9) / 10;
        buffered.setWidth(rect.width() + 2 * margin);
        buffered.setHeight(rect.height() + 2 * margin);
        buffered.setPosition(rect.m_position.x(), rect.m_position.y());
        buffered.moveBack(SGGlobePixelOffset(margin, margin));
        m_rectState.m_isChanged = 1;
        m_rectState.m_rect = buffered;
    }
}
