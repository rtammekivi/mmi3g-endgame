/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern "C" float fabsf(float value) __asm__("FUN_08049f68");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
extern "C" void glActiveTexture(unsigned texture) __asm__("FUN_0804d0f4");

enum {
    GL_FOG = 0xb60,
    GL_TEXTURE_2D = 0xde1,
    GL_TEXTURE0 = 0x84c0,
    GL_TEXTURE1 = 0x84c1
};

enum { FogPlain = 1, FogTextured = 3 };

extern const CHBTraceInfo traceEnableFog __asm__("d_09d89f98");
extern const CHBTraceInfo traceDisableFog __asm__("d_09d89fa4");
extern const CHBTraceInfo traceCalculateFrustum __asm__("d_09d8a004");
extern const char textTilt[] __asm__("s_09a0a6e4");
extern const char textEnableFog[] __asm__("s_09a0a6f4");
extern const char textDisableFog[] __asm__("s_09a0a700");
extern const char textFrustum[] __asm__("s_09a0a70c");
extern float terrainFogAngle __asm__("d_09a5f680");

void CG3DRenderer::enableFog()
{
    CHBTrace trace(&traceEnableFog);
    unsigned angle = (unsigned)terrainFogAngle;
    if (m_styles)
        angle = m_styles->m_style->m_fogAngle;
    trace.info(textTilt, fabsf(tilt(m_projection)), angle);
    if (!m_isPerspective && m_projection && fabsf(tilt(m_projection)) > angle) {
        trace.info(textEnableFog);
        if (m_fogKind == FogPlain)
            glEnable(GL_FOG);
        if (m_fogKind == FogTextured) {
            glActiveTexture(GL_TEXTURE1);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, m_fogTexture);
            glActiveTexture(GL_TEXTURE0);
        }
    }
}

void CG3DRenderer::disableFog()
{
    CHBTrace trace(&traceDisableFog);
    unsigned angle = (unsigned)terrainFogAngle;
    if (m_styles)
        angle = m_styles->m_style->m_fogAngle;
    if (!m_isPerspective && m_projection && fabsf(tilt(m_projection)) > angle) {
        trace.info(textDisableFog);
        if (m_fogKind == FogPlain)
            glDisable(GL_FOG);
        if (m_fogKind == FogTextured) {
            glActiveTexture(GL_TEXTURE1);
            glDisable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, 0);
            glActiveTexture(GL_TEXTURE0);
        }
    }
}

void CG3DRenderer::calculateFrustum(const CG3DCamera &camera, float &distance, float &left, float &right, float &bottom, float &top, float &near, float &far) const
{
    CHBTrace trace(&traceCalculateFrustum);
    float width = camera.window().m_size.m_x;
    float height = camera.window().m_size.m_y;
    distance = cameraDistance(camera);
    float depth = camera.height();
    near = camera.nearDistance();
    far = distance + depth;
    const SGGlobePosition &offset = camera.offset();
    float used = near;
    if (m_isPerspective)
        used = distance;
    double scale = used;
    bottom = (-height + offset.m_y) * scale / distance;
    top = offset.m_y * scale / distance;
    left = -offset.m_x * scale / distance;
    right = scale * (width - offset.m_x) / distance;
    trace.info(textFrustum, distance, near, far);
}
