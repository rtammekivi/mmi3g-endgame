/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 renderOptions=0x09a5f64c */
#include "CGGlobeRenderer.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");

extern int renderOptions __asm__("renderOptions");

enum {
    GL_CULL_FACE = 0xb44,
    GL_LIGHTING = 0xb50,
    GL_NORMALIZE = 0xba1,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_FLAT = 0x1d00,
    GL_SMOOTH = 0x1d01,
    GL_LIGHT0 = 0x4000
};

enum { HideModels = 0x800 };

void CGGlobeRenderer::drawModels()
{
    if (!m_models || (renderOptions & HideModels) > 0)
        return;
    glPushMatrix();
    glScalef(1.0f, 1.0f, 1.0f / m_heightScale);
    glDisable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    const double *matrix = m_camera.matrix();
    float length = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    m_models->draw(m_layers, SGGlobeLight(0.0072f, 1.0f / 90, 0.01f), CScreenPoint(0, 0), m_scale / length, this);
    m_models->finish();
    glShadeModel(GL_FLAT);
    glDisable(GL_NORMALIZE);
    glDisable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}
