/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
float squareRoot(float value) __asm__("FUN_08049788");

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glLightModelfv(unsigned name, const float *values) __asm__("FUN_0804cc94");

extern const CHBTraceInfo traceCG3DRendererSetupLightPosition __asm__("d_09d8a064");
extern float terrainDiffuseLight __asm__("d_09a5f654");
extern float terrainAmbientLight __asm__("d_09a5f650");
extern int terrainLightX __asm__("d_09a5f660");
extern int terrainLightY __asm__("d_09a5f65c");
extern int terrainLightZ __asm__("d_09a5f658");
extern int terrainLightOptions __asm__("d_09a5f67c");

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
static inline double toRadians(double degrees) { return degrees / 57.29577951308232; }

void CG3DRenderer::setLight()
{
    CHBTrace trace(&traceCG3DRendererSetupLightPosition);
    if (m_styles) {
        float diffuseLight = 1.0f;
        float ambientLight = 0;
        if ((terrainLightOptions & FixedIntensity) > 0) {
            diffuseLight = terrainDiffuseLight;
            ambientLight = terrainAmbientLight;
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
            m_lightY = -(float)cosine(radians);
            m_lightZ = height / squareRoot(1.0f - height * height);
        }
        if ((terrainLightOptions & FixedPosition) > 0) {
            m_lightX = terrainLightX;
            m_lightY = terrainLightY;
            m_lightZ = terrainLightZ;
        }
        if (m_isPerspective)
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
}
