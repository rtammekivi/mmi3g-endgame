/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _FSin=0x0804a10c memset=0x0804b7cc */
#include "CG25DRenderer.h"

extern "C" void *memset(void *data, int value, unsigned size);
extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glFogf(unsigned name, float value) __asm__("FUN_08048f8c");
extern "C" void glFogfv(unsigned name, const float *values) __asm__("FUN_08048d24");

enum {
    GL_FOG = 0xb60,
    GL_FOG_START = 0xb63,
    GL_FOG_END = 0xb64,
    GL_FOG_MODE = 0xb65,
    GL_FOG_COLOR = 0xb66,
    GL_LINEAR = 0x2601
};

enum { NoFog = 0x8000 };

extern int rendererFlags __asm__("d_09a5f68c");

struct SGFogStyle {
    unsigned red() const { return m_color >> 16 & 0xff; }
    unsigned green() const { return m_color >> 8 & 0xff; }
    unsigned blue() const { return m_color & 0xff; }

    int m_0[2];
    int m_isEnabled;
    int m_12;
    unsigned m_color;
    int m_depth;
};

const SGFogStyle *fogOf(void *sky) __asm__("FUN_09273658");

struct SGFogColor {
    SGFogColor() { memset(m_values, 0, sizeof m_values); }

    float m_values[4];
};

void CG25DRenderer::beginFog()
{
    if (m_styles && m_styles->m_style->m_skyStyle) {
        const SGFogStyle *fog = fogOf(m_styles->m_style->m_skyStyle);
        int isDisabled = rendererFlags & NoFog;
        int isFoggy = !isDisabled && fog;
        if (isFoggy && fog->m_isEnabled && m_fogLevel > 1.0f) {
            float depth = fog->m_depth;
            SGFogColor color;
            color.m_values[3] = 1.0f;
            color.m_values[0] = float(fog->red()) / 255.0f;
            color.m_values[1] = float(fog->green()) / 255.0f;
            color.m_values[2] = float(fog->blue()) / 255.0f;
            float slope = _FSin(m_skyScale / 180.0f * 3.14159265358979323846, 0);
            glEnable(GL_FOG);
            glFogf(GL_FOG_MODE, GL_LINEAR);
            glFogf(GL_FOG_START, (m_projection.height() - depth) * slope);
            glFogf(GL_FOG_END, m_projection.height() * slope);
            glFogfv(GL_FOG_COLOR, color.m_values);
        }
    }
}
