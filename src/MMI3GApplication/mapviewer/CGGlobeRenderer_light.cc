/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CGGlobeRenderer.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
float squareRoot(float value) __asm__("FUN_08049788");

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glLightModelfv(unsigned name, const float *values) __asm__("FUN_0804cc94");

extern float globeDiffuseLight __asm__("d_09a5f630");
extern float globeAmbientLight __asm__("d_09a5f62c");
extern int globeLightX __asm__("d_09a5f63c");
extern int globeLightY __asm__("d_09a5f638");
extern int globeLightZ __asm__("d_09a5f634");
extern int renderOptions __asm__("d_09a5f64c");

enum { FixedPosition = 8, FixedIntensity = 16 };

enum {
    GL_LIGHTING = 0xb50,
    GL_LIGHT_MODEL_AMBIENT = 0xb53,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_POSITION = 0x1203,
    GL_LIGHT0 = 0x4000
};

static inline double sine(double angle) { return _Sin(angle, 0); }
static inline double cosine(double angle) { return _Sin(angle, 1); }
static inline double toRadians(double degrees) { return degrees * 3.14159265358979323846 / 180; }

void CGGlobeRenderer::setLight()
{
    if (!m_styles)
        return;
    float diffuseLight = 1.0f;
    float ambientLight = 0;
    if ((renderOptions & FixedIntensity) > 0) {
        diffuseLight = globeDiffuseLight;
        ambientLight = globeAmbientLight;
    }
    const SGGlobeStyle *style = m_styles->m_style;
    float height = 1.0f / style->m_lightRatio;
    if (height >= 1.0f) {
        m_lightX = 0;
        m_lightY = 0;
        m_lightZ = 1.0f;
    } else {
        float angle = style->m_lightAngle;
        double radians = toRadians(angle);
        m_lightX = sine(radians);
        m_lightY = cosine(radians);
        m_lightZ = height / squareRoot(1.0f - height * height);
    }
    if ((renderOptions & FixedPosition) > 0) {
        m_lightX = globeLightX;
        m_lightY = globeLightY;
        m_lightZ = globeLightZ;
    }
    if (m_isFlat)
        m_lightY = -m_lightY;
    SGLightVector ambient;
    ambient.m_values[3] = 1.0f;
    ambient.m_values[0] = ambientLight;
    ambient.m_values[1] = ambientLight;
    ambient.m_values[2] = ambientLight;
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient.m_values);
    SGLightVector diffuse;
    diffuse.m_values[3] = 1.0f;
    diffuse.m_values[0] = diffuseLight;
    diffuse.m_values[1] = diffuseLight;
    diffuse.m_values[2] = diffuseLight;
    SGLightVector none;
    none.m_values[3] = 1.0f;
    if (m_hasTint > 0) {
        diffuse.m_values[0] *= 1.0f - (1.0f - m_tintRed) * m_tintStrength;
        diffuse.m_values[1] *= 1.0f - (1.0f - m_tintGreen) * m_tintStrength;
        diffuse.m_values[2] *= 1.0f - (1.0f - m_tintBlue) * m_tintStrength;
    }
    glLightfv(GL_LIGHT0, GL_POSITION, &m_lightX);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse.m_values);
    glLightfv(GL_LIGHT0, GL_AMBIENT, none.m_values);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
}
