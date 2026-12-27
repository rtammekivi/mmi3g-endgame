/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

extern "C" {
void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
void glDisable(unsigned capability) __asm__("FUN_08049ff4");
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
    GL_TRIANGLE_FAN = 6,
    GL_TEXTURE_2D = 0xde1,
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

enum { PointAmount = 200, TexturePointAmount = 300 };

static inline void bindTexture(const CGMapSymbolicJVStyleDB *style)
{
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
}

void CG3dJVSymbolicDoubleExit::drawTunnel(const CGMapSymbolicJVStyleDB *style, int isBehind, int isDouble)
{
    const CG3dPolyline &curve = m_leftCurveLine;
    const CG3dPolyline &edge = m_leftEdgeLine;
    float points[PointAmount][3];
    float texture[TexturePointAmount][2];
    CGLineColor color;
    style->getTunnelColor(&color);
    CGLineColor shade;
    style->getTunnelShadeColor(&shade);
    float offset = style->stippleWidth();
    if (!isDouble)
        offset = -offset;
    if (isBehind == 1) {
        unsigned i;
        curve.getVertex(0, (CG3dVertex *)points[0]);
        points[0][0] += style->stippleWidth();
        points[0][2] = style->tunnelHeight();
        for (i = 0; i < edge.amount(); i++) {
            edge.getVertex(i, (CG3dVertex *)points[i + 1]);
            points[i + 1][0] += offset * 0.5;
            points[i + 1][2] = style->tunnelHeight();
        }
        points[1][0] -= offset;
        glColor4f(color.m_red, color.m_green, color.m_blue, color.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, edge.amount() + 1);
        bindTexture(style);
        for (i = 0; i < curve.amount(); i++) {
            curve.getVertex(i, (CG3dVertex *)points[2 * i]);
            curve.getVertex(i, (CG3dVertex *)points[2 * i + 1]);
            points[2 * i][2] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / curve.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / curve.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glColor4f(shade.m_red, shade.m_green, shade.m_blue, shade.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glTexCoordPointer(2, GL_FLOAT, 0, texture);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, curve.amount() * 2);
    } else {
        bindTexture(style);
        unsigned i;
        for (i = 0; i < edge.amount(); i++) {
            edge.getVertex(i, (CG3dVertex *)points[2 * i]);
            edge.getVertex(i, (CG3dVertex *)points[2 * i + 1]);
            points[2 * i + 1][0] += offset * 0.5;
            points[2 * i][2] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / edge.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / edge.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        points[2 * i - 2][0] += offset;
        points[2 * i - 1][0] += offset;
        glColor4f(shade.m_red, shade.m_green, shade.m_blue, shade.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glTexCoordPointer(2, GL_FLOAT, 0, texture);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, edge.amount() * 2);
    }
    glDisable(GL_TEXTURE_2D);
}
