/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG25DRenderer.h"

void CG25DRenderer::drawSky()
{
    if (m_styles && m_styles->m_style->m_skyStyle) {
        float heading = m_projection.pose().heading() / 360.0f;
        const CScreenRect &area = m_area;
        float top = area.y();
        float right = area.right();
        float left = area.x();
        m_sky->draw(m_styles->m_style->m_skyStyle, left, right, top, m_skyScale, heading, m_projection.height() * 2 * 3.1415927f);
    }
}
