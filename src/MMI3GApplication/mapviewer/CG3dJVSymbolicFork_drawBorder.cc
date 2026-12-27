/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGLineStippleC1Ejf=0x080c492c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

extern "C" {
void glDisable(unsigned capability) __asm__("FUN_08049ff4");
void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
}

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102
};

static const unsigned SolidLine = 0xffffffff;

void CG3dJVSymbolicFork::drawBorder(const CGMapSymbolicJVStyleDB *style)
{
    if (m_amount) {
        glDisable(GL_TEXTURE_2D);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        const CGLineColor *color = &style->lineColor();
        CGLineStipple road(SolidLine, style->laneWidth() * m_amount + 2.0f * style->borderWidth());
        road.setColor(color);
        m_line.draw(0.0f, &road);
    }
}
