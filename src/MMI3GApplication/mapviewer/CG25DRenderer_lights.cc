/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CG25DRenderer.h"

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glLightModelfv(unsigned name, const float *values) __asm__("FUN_0804cc94");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LIGHTING = 0xb50,
    GL_LIGHT_MODEL_AMBIENT = 0xb53,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_SPECULAR = 0x1202,
    GL_POSITION = 0x1203,
    GL_SMOOTH = 0x1d01,
    GL_LIGHT0 = 0x4000
};

static inline int red(int color) { return color >> 16 & 0xff; }
static inline int green(int color) { return color >> 8 & 0xff; }
static inline int blue(int color) { return color & 0xff; }

void CG25DRenderer::setLights()
{
    if (!m_styles)
        return;
    SGLightVector position;
    position = m_lightPosition;
    const SGGlobeStyle *style = m_styles->m_style;
    const SGGlobeLighting &lighting = style->m_lighting;
    float ratio = style->m_lightRatio / 255.0f;
    SGLightVector ambient;
    ambient.m_values[3] = 1.0f;
    ambient.m_values[0] = red(lighting.m_ambientColor & 0xffffff) * ratio;
    ambient.m_values[1] = green(lighting.m_ambientColor & 0xffffff) * ratio;
    ambient.m_values[2] = blue(lighting.m_ambientColor & 0xffffff) * ratio;
    SGLightVector diffuse;
    diffuse.m_values[3] = 1.0f;
    diffuse.m_values[0] = red(lighting.m_diffuseColor & 0xffffff) * ratio;
    diffuse.m_values[1] = green(lighting.m_diffuseColor & 0xffffff) * ratio;
    diffuse.m_values[2] = blue(lighting.m_diffuseColor & 0xffffff) * ratio;
    SGLightVector none;
    none.m_values[3] = 1.0f;
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, none.m_values);
    glLightfv(GL_LIGHT0, GL_POSITION, position.m_values);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse.m_values);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient.m_values);
    glLightfv(GL_LIGHT0, GL_SPECULAR, none.m_values);
}

void CG25DRenderer::drawLight()
{
    if (!m_styles || !m_styles->m_isLightVisible)
        return;
    SGGlobeVector offset(m_styles->m_lightPosition.x(), -(float)m_styles->m_lightPosition.y());
    m_light.place(offset, 0, 0, 1.0);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH);
    float one = 1.0f;
    SGLightVector position;
    position.m_values[2] = 2.0f;
    SGLightVector ambient;
    ambient.m_values[3] = one;
    ambient.m_values[0] = 0;
    ambient.m_values[1] = 0;
    ambient.m_values[2] = 0;
    SGLightVector diffuse;
    diffuse.m_values[3] = one;
    diffuse.m_values[0] = one;
    diffuse.m_values[1] = one;
    diffuse.m_values[2] = one;
    SGLightVector light;
    light.m_values[3] = one;
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient.m_values);
    glLightfv(GL_LIGHT0, GL_POSITION, position.m_values);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse.m_values);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light.m_values);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glPushMatrix();
    glScalef(1.0f, -1.0f, 1.0f);
    m_light.draw(0, m_styles->m_style, m_816[0]);
    glPopMatrix();
    glDisable(GL_LIGHTING);
}
