/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGLineStippleC1Efj=0x080c492c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicExit.h"
#include "CGMapJVRenderer.h"

extern "C" {
void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
void glDisable(unsigned capability) __asm__("FUN_08049ff4");
void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
void glDrawArrays(unsigned mode, int first, int amount) __asm__("FUN_08049e50");
void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
void glTexEnvf(int target, int name, float value) __asm__("FUN_0804c054");
}
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102,
    GL_FLOAT = 0x1406,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

enum { PointAmount = 4 };

static const unsigned SolidLine = 0xffffffff;
static const unsigned DashedLine = 0xfc00fc00;
static const float TextureRepeat = 5.0f;

static inline void setColor(const CGLineColor *color)
{
    if (color)
        glColor4f(color->m_red, color->m_green, color->m_blue, color->m_alpha);
}

void CG3dJVSymbolicExit::draw(const CGMapSymbolicJVStyleDB *style, const void *options)
{
    glDisable(GL_TEXTURE_2D);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    const CGLineColor *color = &style->lineColor();
    setColor(color);
    CGLineStipple center(style->laneWidth() * m_amount, SolidLine);
    CGLineStipple shown(style->laneWidth() * m_shownAmount, SolidLine);
    CGLineStipple next(style->laneWidth() * m_nextAmount, SolidLine);
    CGLineStipple border(style->laneWidth() * style->stippleWidth(), SolidLine);
    center.setColor(color);
    shown.setColor(color);
    border.setColor(&style->stippleColor());
    border.setLength(style->stippleWidth());
    next.setColor(color);
    int i;
    for (i = LaneAmount - 1; i >= 0; i--) {
        m_lanes[i].restart();
        m_lanes[i].setColor(&style->stippleColor());
        m_lanes[i].setLength(style->stippleWidth());
        m_lanes[i].setPattern(DashedLine);
    }
    if (style->borderWidth() != 0.0f) {
        glDisable(GL_TEXTURE_2D);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        CGLineStipple road(style->laneWidth() * m_amount + 2.0f * style->borderWidth(), SolidLine);
        road.setColor(color);
        m_line.draw(0.0f, &road);
    }
    if (options) {
        CG3dVertex points[PointAmount];
        float texture[PointAmount][2];
        const float offset = (style->laneWidth() * m_amount + style->borderWidth()) * 0.5f;
        CGLineColor tunnel;
        style->getTunnelColor(&tunnel);
        CGLineColor shade;
        style->getTunnelShadeColor(&shade);
        for (i = 0; i < m_line.amount(); i++) {
            m_line.getVertex(i, &points[2 * i]);
            m_line.getVertex(i, &points[2 * i + 1]);
            points[2 * i].m_coordinates[0] -= offset;
            points[2 * i + 1].m_coordinates[0] += offset;
            points[2 * i].m_coordinates[2] = style->tunnelHeight();
            points[2 * i + 1].m_coordinates[2] = style->tunnelHeight();
        }
        glColor4f(tunnel.m_red, tunnel.m_green, tunnel.m_blue, tunnel.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, m_line.amount() * 2);
        if (style->tunnelTexture()) {
            glBindTexture(GL_TEXTURE_2D, style->tunnelTexture());
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
            glEnable(GL_TEXTURE_2D);
        }
        for (i = 0; i < m_line.amount(); i++) {
            points[2 * i].m_coordinates[0] += 2.0f * offset;
            points[2 * i].m_coordinates[2] = 0.0f;
            texture[2 * i][0] = i * TextureRepeat / m_line.amount();
            texture[2 * i][1] = 1.0f;
            texture[2 * i + 1][0] = i * TextureRepeat / m_line.amount();
            texture[2 * i + 1][1] = 0.0f;
        }
        glColor4f(shade.m_red, shade.m_green, shade.m_blue, shade.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glTexCoordPointer(2, GL_FLOAT, 0, texture);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, m_line.amount() * 2);
        for (i = 0; i < m_line.amount(); i++) {
            points[2 * i].m_coordinates[0] -= 2.0f * offset;
            points[2 * i + 1].m_coordinates[0] -= 2.0f * offset;
            texture[2 * i][0] = i * TextureRepeat / m_line.amount();
            texture[2 * i][1] = 1.0f;
            texture[2 * i + 1][0] = i * TextureRepeat / m_line.amount();
            texture[2 * i + 1][1] = 0.0f;
        }
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, m_line.amount() * 2);
        glDisable(GL_TEXTURE_2D);
    }
    int amount = LaneAmount;
    if (amount > m_amount - 1)
        amount = m_amount - 1;
    drawLanes(&m_line, &center, m_lanes, amount, &border, 1);
    border.restart();
    if (options && m_8 != 0xffff)
        m_exit.drawTunnel(style, 1, m_isRamp);
    m_exit.CG3dJVSymbolicDoubleExit::drawFill(style, options);
    if (options && m_8 != 0xffff)
        m_exit.drawTunnel(style, 0, m_isRamp);
}
