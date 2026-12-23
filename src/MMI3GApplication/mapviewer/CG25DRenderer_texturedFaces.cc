/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIP14CGTexturedFaceEixEi=0x092e4228 _ZN11CGFaceOrderC1ERKS_=0x092ad08c _ZN11CGFaceOrderC1ERK13SGGlobeVector=0x092ad074 */
#include "CG25DRenderer.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glDepthFunc(unsigned function) __asm__("FUN_0804bdd0");
extern "C" void glAlphaFunc(unsigned function, float reference) __asm__("FUN_080494e8");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
void setTextureEnvironment(int target, int name, int value) __asm__("FUN_08cf92a4");

enum {
    GL_LEQUAL = 0x203,
    GL_GREATER = 0x204,
    GL_LINE_SMOOTH = 0xb20,
    GL_LIGHTING = 0xb50,
    GL_DEPTH_TEST = 0xb71,
    GL_ALPHA_TEST = 0xbc0,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_MODULATE = 0x2100,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_COLOR_ARRAY = 0x8076,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern const CHBTraceInfo traceRenderTexturedFaces __asm__("d_09d8a2ec");
extern int screenFaceDepth __asm__("d_09a5f688");

template <> CGTexturedFace *&CHBList<CGTexturedFace *>::operator[](int index);

typedef CHBList<CGTexturedFace *> CGTexturedFaceList;

class CGFaceOrder {
public:
    explicit CGFaceOrder(const SGGlobeVector &direction);
    CGFaceOrder(const CGFaceOrder &other);

private:
    float m_x;
    float m_y;
};

void sortFaces(CGTexturedFaceList &faces, const CGFaceOrder &order) __asm__("FUN_092fb988");
void placeShadows(const SGLightVector &light, float yaw, float pitch) __asm__("FUN_092acea0");

static inline CGTexturedFaceList &faces(const SGGlobeContext &context)
{
    return reinterpret_cast<CGTexturedFaceList &>(*context.m_images);
}

static inline double radians(double degrees)
{
    return degrees * 3.14159265358979323846 / 180;
}

void CG25DRenderer::drawTexturedFaces()
{
    CHBTrace trace(&traceRenderTexturedFaces);
    if (m_textures && m_context.m_images->count()) {
        SGLightVector light;
        light = m_lightPosition;
        placeShadows(light, -m_projection.pose().heading(), -m_skyScale);
        m_textures->removeListeners();
        const double *matrix = m_projection.matrix();
        double scale = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
        float nearest = scale > 0 ? m_projection.height() / scale : 0;
        SGGlobeVector direction(_Sin(radians(m_projection.pose().heading()), 0), _Sin(radians(m_projection.pose().heading()), 1));
        CGFaceOrder order(direction);
        sortFaces(faces(m_context), order);
        SGGlobePosition center = m_projection.pose().center();
        float reference = center.m_x * direction.x() + center.m_y * direction.y();
        for (int i = 0; i < m_context.m_images->count(); i++) {
            const SGFacePosition &position = faces(m_context)[i]->m_position;
            float x = direction.x();
            float y = direction.y();
            float distance = x * position.x() + y * position.y() - reference;
            if (nearest > distance || faces(m_context)[i]->m_isKept) {
                faces(m_context)[i]->setDepth(distance / nearest);
                faces(m_context)[i]->drawOn(m_faceRenderer);
            }
        }
        glEnable(GL_DEPTH_TEST);
        glDepthMask(0);
        glDepthFunc(GL_LEQUAL);
        glDisable(GL_LIGHTING);
        glAlphaFunc(GL_GREATER, 0.001f);
        glEnable(GL_ALPHA_TEST);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glEnable(GL_LINE_SMOOTH);
        setTextureEnvironment(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        m_faceRenderer->drawFaces();
        m_faceRenderer->drawScreenFaces(screenFaceDepth * 0.001f);
        glDisable(GL_LINE_SMOOTH);
        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_BLEND);
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_DEPTH_TEST);
        glDepthMask(1);
    }
}
