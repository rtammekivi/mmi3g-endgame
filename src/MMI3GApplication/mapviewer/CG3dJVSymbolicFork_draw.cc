/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGLineStippleC1Efj=0x080c492c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

extern "C" {
void glDisable(unsigned capability) __asm__("FUN_08049ff4");
void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
}

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102
};

static const unsigned SolidLine = 0xffffffff;
static const unsigned DashedLine = 0xfc00fc00;

static inline void setColor(const CGLineColor *color)
{
    if (color)
        glColor4f(color->m_red, color->m_green, color->m_blue, color->m_alpha);
}

void CG3dJVSymbolicFork::draw(const CGMapSymbolicJVStyleDB *style, const void *options)
{
    if (!m_amount)
        return;
    if (options)
        drawTunnel(style, options);
    drawBorder(style);
    if (options)
        m_leftExit.drawTunnel(style, 1, m_isDouble);
    m_leftExit.CG3dJVSymbolicDoubleExit::draw(style, options);
    glDisable(GL_TEXTURE_2D);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    setColor(&style->lineColor());
    CGLineStipple center(style->laneWidth() * m_amount, SolidLine);
    CGLineStipple border(style->laneWidth() * style->stippleWidth(), SolidLine);
    center.setColor(&style->lineColor());
    border.setColor(&style->stippleColor());
    border.setLength(style->stippleWidth());
    for (int i = LaneAmount - 1; i >= 0; i--) {
        m_lanes[i].restart();
        m_lanes[i].setColor(&style->stippleColor());
        m_lanes[i].setLength(style->stippleWidth());
        m_lanes[i].setPattern(DashedLine);
    }
    int amount = LaneAmount;
    if (amount > m_amount - 1)
        amount = m_amount - 1;
    drawLanes(&m_line, &center, m_lanes, amount, &border, 1);
    border.restart();
    m_leftExit.CG3dJVSymbolicDoubleExit::drawFill(style, options);
    m_rightExit.CG3dJVSymbolicDoubleExit::drawFill(style, options);
    if (options)
        m_leftExit.drawTunnel(style, 0, m_isDouble);
}
