/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN7CHBListIP14CGTexturedFaceEixEi=0x092e4228 _ZN11CGFaceOrderC1ERKS_=0x092ad08c _ZN11CGFaceOrderC1ERK13SGGlobeVector=0x092ad074 */
#include "CG25DRenderer2.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
void toMatrix(const double *affine, float *matrix) __asm__("FUN_09259994");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

#include "CGTexturedFaceList.h"

extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadMatrixf(const float *matrix) __asm__("FUN_0804ada0");
extern "C" void glMultMatrixf(const float *matrix) __asm__("FUN_08049ea4");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
extern "C" void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");

enum {
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_BLEND = 0xbe2,
    GL_PERSPECTIVE_CORRECTION_HINT = 0xc50,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

void CG25DRenderer2::drawTexturedFaces()
{
    if (!m_textures || !m_context.m_images->count())
        return;
    m_textures->removeListeners();
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(m_perspectiveMatrix);
    glMatrixMode(GL_MODELVIEW);
    float view[16];
    toMatrix(m_camera.viewMatrix(), view);
    const double *matrix = m_camera.viewMatrix();
    view[10] = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    glMultMatrixf(view);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    SGGlobeVector direction(_Sin(radians(m_camera.pose().heading()), 0), _Sin(radians(m_camera.pose().heading()), 1));
    CGFaceOrder order(direction);
    sortFaces(faces(m_context), order);
    SGGlobePosition center = m_camera.pose().center();
    float reference = center.m_x * direction.x() + center.m_y * direction.y();
    const double *scales = m_camera.viewMatrix();
    double scale = sqrt(scales[0] * scales[0] + scales[3] * scales[3]);
    float nearest = scale > 0 ? m_camera.height() / scale : 0;
    if (nearest > 0) {
        for (int i = 0; i < m_context.m_images->count(); i++) {
            const SGFacePosition &position = faces(m_context)[i]->m_position;
            float x = direction.x();
            float y = direction.y();
            float distance = x * position.x() + y * position.y() - reference;
            faces(m_context)[i]->setDepth(distance / nearest);
            faces(m_context)[i]->m_scale = 1.0 / scale;
            CGTexturedFace *shadow = faces(m_context)[i];
            shadow->draw(m_textures, -m_camera.pose().heading(), m_skyScale, 1);
            CGTexturedFace *face = faces(m_context)[i];
            face->draw(m_textures, -m_camera.pose().heading(), m_skyScale, 0);
        }
    }
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
}
