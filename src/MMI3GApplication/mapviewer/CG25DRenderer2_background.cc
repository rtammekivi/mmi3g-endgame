/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG25DRenderer2.h"

extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");

enum { GL_MODELVIEW = 0x1700, GL_TEXTURE = 0x1702 };
enum { SkyBlue = 0xb4dcff, DeepBlue = 0x6496f0 };

void CG25DRenderer2::drawBackground()
{
    if (m_painter->hasGradient()) {
        const SGGlobeGradient *background = m_styles ? m_styles->m_style->background() : 0;
        if (background && background->m_count && m_styles)
            m_painter->clear(background->m_stops[1].m_color, background->m_stops[background->m_count - 1].m_color, m_styles->m_style->m_kind == 1);
        else
            m_painter->clear(SkyBlue, DeepBlue, 1);
    } else if (m_styles) {
        if (!m_painter->m_hasTextures)
            hbAssertFailed(1329, fileCG25DRenderer2);
        const void *style = m_styles->m_style->m_skyStyle;
        if (style) {
            glMatrixMode(GL_TEXTURE);
            glPushMatrix();
            glLoadIdentity();
            glMatrixMode(GL_MODELVIEW);
            float heading = m_camera.pose().heading() / 360.0f;
            float angle = m_camera.height() * 6.2831855f;
            const SGGlobeWindow &area = m_area;
            float left = area.m_x;
            float right = area.m_x + area.m_size.m_x;
            float top = area.m_y;
            m_sky->draw(style, left, right, top, m_skyScale, heading, angle);
            glMatrixMode(GL_TEXTURE);
            glPopMatrix();
            glMatrixMode(GL_MODELVIEW);
        }
    }
}
