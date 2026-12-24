/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListIP14CGTexturedFaceEixEi=0x092e4228 _ZN11CGFaceOrderC1ERK13SGGlobeVector=0x092ad074 */
#include "CG3DRenderer.h"
#include "CGTexturedFaceList.h"
#include "CGTextureManager.h"
#include "CHBTrace.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");

extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glDepthMask(unsigned char isEnabled) __asm__("FUN_0804a064");
extern "C" void glDepthFunc(unsigned function) __asm__("FUN_0804bdd0");
extern "C" void glAlphaFunc(unsigned function, float reference) __asm__("FUN_080494e8");
extern "C" void glPolygonOffset(float factor, float units) __asm__("FUN_0804a710");
extern "C" void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
extern "C" void glDisableClientState(unsigned array) __asm__("FUN_0804c658");
void placeShadows(const SGLightVector &light, float yaw, float pitch) __asm__("FUN_092acea0");

extern const CHBTraceInfo traceCG3DRendererTexturedFaces __asm__("d_09d89ff8");
extern const char textDirection[] __asm__("s_09a0ad30");
extern const char textOrthoView[] __asm__("s_09a0ad48");
extern const char textPitch[] __asm__("s_09a0ad6c");
extern const char textFaceCount[] __asm__("s_09a0ad8c");
extern int screenFaceDepth __asm__("d_09a5f678");

enum {
    GL_LEQUAL = 0x203,
    GL_GREATER = 0x204,
    GL_LINE_SMOOTH = 0xb20,
    GL_LIGHTING = 0xb50,
    GL_DEPTH_TEST = 0xb71,
    GL_ALPHA_TEST = 0xbc0,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_POLYGON_OFFSET_FILL = 0x8037,
    GL_COLOR_ARRAY = 0x8076,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

struct SGFaceLight {
    SGFaceLight(float x, float y, float z, float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }

    float m_values[4];
};

struct SGFaceWindow {
    float depth() const { return m_depth; }

    float m_x;
    float m_y;
    float m_z;
    float m_depth;
};

class CGFaceView : public CGFaceRenderer {
public:
    SGFaceWindow windowPosition(const SGFacePosition &position) const __asm__("FUN_092adefc");
    void begin(const CG3DCamera &camera, const SGGlobeDevice &device, int isOrthographic, float scale) __asm__("FUN_092af280");
    void setView(CGTextureManager *textures, float depth, float yaw, float pitch, float radius, const SGFacePosition &eye, const SGFaceCenter &center,
        const SGFaceLight &light, unsigned screenFaceCount, unsigned faceCount, float referenceDepth) __asm__("FUN_092ad4c4");
};

class CGTerrainFace : public CGTexturedFace {
public:
    int updateHeight(CGGlobeListener *listener, CGGlobeTunnels *tunnels) __asm__("FUN_092acfc4");
};

struct SG3DFaceStyle {
    int m_0[611];
    float m_screenFaceDepth;
    int m_isDepthTested;
    int m_isAlwaysVisible;
};

static inline short heading(const CG3DCamera *camera)
{
    return reinterpret_cast<const CGGlobeCamera *>(camera)->pose().heading();
}

static inline double degreesToRadians(float degrees)
{
    return degrees / 57.29577951308232;
}

int CG3DRenderer::drawTexturedFaces(const SGFaceCenter &center, float radius, float depth)
{
    CHBTrace trace(&traceCG3DRendererTexturedFaces);
    int isDrawn = 0;
    if (m_textures && m_context.m_images->count() && m_projection) {
        isDrawn = 1;
        m_mutex.lock();
        m_isDrawing = m_4524;
        m_textures->removeListeners();
        SGGlobeVector direction(_Sin(degreesToRadians(heading(m_projection)), 0), _Sin(degreesToRadians(heading(m_projection)), 1));
        trace.info(textDirection, direction.x(), direction.y());
        CGFaceOrder order(direction);
        sortFaces(faces(m_context), order);
        float reference = center.x() * direction.x() + center.y() * direction.y();
        placeShadows(reinterpret_cast<const SGLightVector &>(m_lightX), -heading(m_projection), -tilt(m_projection));
        SGFacePosition view = reinterpret_cast<const CGGlobeCamera *>(m_projection)->direction();
        SGFacePosition eye(center.x() - view.x() * m_mapScale, center.y() - view.y() * m_mapScale, m_height - view.z() * m_mapScale);
        eye.m_z = m_height + (eye.z() - m_height) / heightScale();
        static_cast<CGFaceView *>(m_faceRenderer)->begin(*m_projection, *m_context.m_device, m_isPerspective, m_scaledHeight * heightScale());
        trace.info(textOrthoView, m_isPerspective, m_height);
        SGFacePosition ground(center.x(), center.y(), m_height * m_heightScale);
        SGFaceWindow window = static_cast<CGFaceView *>(m_faceRenderer)->windowPosition(ground);
        trace.info(textPitch, tilt(m_projection), window.depth());
        static_cast<CGFaceView *>(m_faceRenderer)->setView(m_textures, depth, -heading(m_projection), tilt(m_projection), radius, eye, center,
            SGFaceLight(m_lightX, m_lightY, m_lightZ, m_lightW), m_context.m_images->count() * 2, m_context.m_images->count() * 2, window.m_depth);
        trace.info(textFaceCount, m_context.m_images->count());
        for (int i = 0; i < m_context.m_images->count(); i++) {
            const SGFacePosition &position = faces(m_context)[i]->m_position;
            float x = direction.x();
            float y = direction.y();
            float distance = x * position.x() + y * position.y() - reference;
            if (radius > distance || faces(m_context)[i]->m_isKept) {
                faces(m_context)[i]->setDepth(distance / radius);
                if (static_cast<CGTerrainFace *>(faces(m_context)[i])->updateHeight(this, m_tunnels))
                    faces(m_context)[i]->drawOn(m_faceRenderer);
            }
        }
        m_mutex.unlock();
        if (m_isPerspective == 1) {
            glDisable(GL_DEPTH_TEST);
        } else if (!reinterpret_cast<const SG3DFaceStyle *>(m_styles->m_style)->m_isAlwaysVisible) {
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LEQUAL);
        } else {
            glDisable(GL_DEPTH_TEST);
        }
        glDepthMask(0);
        glDisable(GL_LIGHTING);
        glAlphaFunc(GL_GREATER, 0.001f);
        glEnable(GL_ALPHA_TEST);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glEnable(GL_LINE_SMOOTH);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        glPolygonOffset(-1.0f, -5.0f);
        glEnable(GL_POLYGON_OFFSET_FILL);
        m_faceRenderer->drawFaces();
        glDisable(GL_POLYGON_OFFSET_FILL);
        float depthScale = 0.001f;
        if (m_styles) {
            const SG3DFaceStyle *style = reinterpret_cast<const SG3DFaceStyle *>(m_styles->m_style);
            depthScale = style->m_screenFaceDepth;
            if (!style->m_isDepthTested)
                glDisable(GL_DEPTH_TEST);
        }
        m_faceRenderer->drawScreenFaces(depthScale * screenFaceDepth);
        glDepthMask(1);
        glDisable(GL_LINE_SMOOTH);
        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_BLEND);
        glDisable(GL_ALPHA_TEST);
        glDisable(GL_DEPTH_TEST);
    }
    return isDrawn;
}
