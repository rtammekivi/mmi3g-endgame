/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN7CHBListIP14CGTexturedFaceEixEi=0x092e4228 _FAtan=0x0804c984 qsort=0x08049718 */
#include "CGTexturedFaceList.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
float squareRoot(float value) __asm__("FUN_08049788");
extern "C" float _FAtan(float value);
extern "C" void qsort(void *items, unsigned count, unsigned size, int (*compare)(const void *, const void *));

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glAlphaFunc(unsigned function, float reference) __asm__("FUN_080494e8");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");
void placeShadows(const SGLightVector &light, float yaw, float pitch) __asm__("FUN_092acea0");
int compareGlobeLabels(const void *first, const void *second) __asm__("FUN_092e052c");

extern float globeViewX __asm__("d_09d89cec");
extern float globeViewY __asm__("d_09d89ce8");

enum {
    GL_GREATER = 0x204,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LINE_SMOOTH = 0xb20,
    GL_LIGHTING = 0xb50,
    GL_FOG = 0xb60,
    GL_DEPTH_TEST = 0xb71,
    GL_ALPHA_TEST = 0xbc0,
    GL_BLEND = 0xbe2,
    GL_PERSPECTIVE_CORRECTION_HINT = 0xc50,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};
enum { FogEnabled = 1 };

void CGGlobeRenderer::drawTexturedFaces(const SGFaceCenter &center, float radius)
{
    if (m_textures && m_context.m_images->count() && m_projection) {
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.1f);
        if (m_fogMode == FogEnabled)
            glEnable(GL_FOG);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
        glDisable(GL_LIGHTING);
        glEnable(GL_LINE_SMOOTH);
        globeViewX = _Sin(radians(m_projection->pose().heading()), 0);
        globeViewY = _Sin(radians(m_projection->pose().heading()), 1);
        qsort(&faces(m_context)[0], m_context.m_images->count(), sizeof(CGTexturedFace *), compareGlobeLabels);
        float reference = center.x() * globeViewX + center.y() * globeViewY;
        float pitch = _FAtan(squareRoot(m_lightX * m_lightX + m_lightY * m_lightY) / m_lightZ);
        placeShadows(reinterpret_cast<const SGLightVector &>(m_lightX), -m_projection->pose().heading(), pitch);
        SGFacePosition direction = m_projection->direction();
        SGFacePosition eye(center.x() - direction.x() * m_scale, center.y() - direction.y() * m_scale, m_7620 - direction.z() * m_scale);
        eye.m_z = m_7620 + (eye.z() - m_7620) / m_heightScale;
        for (int i = 0; i < m_context.m_images->count(); i++) {
            const SGFacePosition &position = faces(m_context)[i]->m_position;
            float x = globeViewX;
            float y = globeViewY;
            float distance = x * position.x() + y * position.y() - reference;
            if (radius > distance || faces(m_context)[i]->m_isKept) {
                faces(m_context)[i]->setDepth(distance / radius);
                if (faces(m_context)[i]->m_position.z() == 0) {
                    const SGFacePosition &ground = faces(m_context)[i]->m_position;
                    float groundX = ground.x();
                    float groundY = ground.y();
                    float height = 0;
                    if (heightAt(height, SGGlobeVector(groundX, groundY)))
                        faces(m_context)[i]->m_position.m_z = height;
                }
                faces(m_context)[i]->drawFading(reinterpret_cast<CGFaceRenderer *>(m_textures), -m_projection->pose().heading(), tilt(m_projection), eye, center, radius, 1);
                faces(m_context)[i]->drawFading(reinterpret_cast<CGFaceRenderer *>(m_textures), -m_projection->pose().heading(), tilt(m_projection), eye, center, radius, 0);
            }
        }
        glDisable(GL_LINE_SMOOTH);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_BLEND);
        if (m_fogMode == FogEnabled)
            glDisable(GL_FOG);
        glDisable(GL_ALPHA_TEST);
    }
}
