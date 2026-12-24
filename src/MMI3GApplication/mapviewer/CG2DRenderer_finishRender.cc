/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CHBListIP11CG2DOverlayEixEi=0x09308258 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZNK8CGAGLQnx10colorDepthEPK12CGSurfaceQnx=0x08d08540 */
#include "CG2DRenderer.h"
#include "CGAGLQnx.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFinishRender __asm__("d_09d8a378");
extern const char textStop[] __asm__("s_09a0cdbc");
extern const char textCrosshair[] __asm__("s_09a0cddc");

void setOrthogonalProjection(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_08cf927c");

extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
extern "C" void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
extern "C" void glDisable(unsigned capability) __asm__("FUN_08049ff4");
extern "C" void glClear(unsigned buffers) __asm__("FUN_0804c47c");
extern "C" void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
extern "C" void glShadeModel(unsigned mode) __asm__("FUN_0804c930");
extern "C" void glLightfv(unsigned light, unsigned name, const float *values) __asm__("FUN_0804b254");
extern "C" void glLightModelfv(unsigned name, const float *values) __asm__("FUN_0804cc94");
extern "C" void glFinish() __asm__("FUN_080498d8");

enum {
    GL_DEPTH_BUFFER_BIT = 0x100,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LIGHTING = 0xb50,
    GL_LIGHT_MODEL_AMBIENT = 0xb53,
    GL_NORMALIZE = 0xba1,
    GL_AMBIENT = 0x1200,
    GL_DIFFUSE = 0x1201,
    GL_POSITION = 0x1203,
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702,
    GL_SMOOTH = 0x1d01,
    GL_LIGHT0 = 0x4000
};

enum { JobRedrawDelay = 7, OverlayRedrawDelay = 20, HighlightRedrawDelay = 25 };

struct SG2DJobs {
    int isEmpty() const __asm__("FUN_0931de68");

    int m_0[275];
};

struct SG2DFactory {
    int m_0[67];
    SG2DJobs m_jobs;
    int m_1368;
};

static inline int isInside(const CScreenRect &area, const CScreenRect &outer)
{
    return outer.x() <= area.x() && outer.y() <= area.y() && outer.right() >= area.right() && outer.bottom() >= area.bottom();
}

void CG2DRenderer::finishRender()
{
    CHBTrace trace(&traceFinishRender);
    if (!m_3536) {
        int isCovered = 0;
        m_buffer.lock(m_tileMutex);
        {
            const CG2DTransform &shown = m_3540;
            CScreenRect screen(CScreenPoint((int)(m_view.x() - shown.x()), (int)(m_view.y() - shown.y())), m_context.surface()->size());
            if (isInside(screen, m_updateRect))
                isCovered = 1;
        }
        m_buffer.unlock(m_tileMutex);
        m_coverage = isCovered * 2;
        if (!m_3532) {
            if (!isCovered)
                m_3532 = 1;
        }
        if (m_styles) {
            if (m_styles->m_520) {
                if (m_4056) {
                    if (!((const SG2DFactory *)m_context.m_factory)->m_1368)
                        m_3532 = 0;
                } else {
                    m_3532 = 1;
                }
            }
            m_4056 = m_styles->m_520;
        }
        if (m_3532) {
            trace.info(textStop);
            m_buffer.clear();
        } else if (!((const SG2DFactory *)m_context.m_factory)->m_jobs.isEmpty()) {
            m_redrawDelay = JobRedrawDelay;
        }
        copyBufferToScreen(m_3540);
        if (!renderHighlight())
            m_redrawDelay = HighlightRedrawDelay;
        m_context.surface()->m_target.lock();
        m_context.graphics()->makeCurrent(m_context.surface());
        if (m_painter->m_hasTextures)
            m_painter->setViewport(0, m_context.surface()->visibleSize().height() - m_context.surface()->size().height(), m_context.surface()->size().width(), m_context.surface()->size().height());
        m_painter->setMatrixMode(GL_PROJECTION);
        m_painter->loadIdentity();
        setOrthogonalProjection(0, m_context.surface()->size().width(), m_context.surface()->size().height(), 0, -1.0f, 1.0f);
        m_painter->setMatrixMode(GL_MODELVIEW);
        m_painter->loadIdentity();
        m_context.surface()->m_target.unlock();
        m_context.surface()->m_target.lock();
        glMatrixMode(GL_TEXTURE);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        glEnable(GL_NORMALIZE);
        renderTemporaryIcons(m_styles);
        int isAnimated = 0;
        m_mutex.lock();
        int count = m_overlays.count();
        for (int i = 0; i < count; i++) {
            CG2DOverlay *overlay = m_overlays[i];
            if (overlay) {
                const int &isChanged = overlay->draw(m_3540, m_context.graphics(), m_context.surface());
                isAnimated = isAnimated || isChanged;
            }
        }
        m_mutex.unlock();
        if (isAnimated)
            m_redrawDelay = OverlayRedrawDelay;
        m_context.surface()->m_target.unlock();
        if (m_styles && m_styles->m_isLightVisible) {
            trace.info(textCrosshair);
            {
                SGGlobeVector offset(m_styles->m_lightPosition.x(), -(float)m_styles->m_lightPosition.y());
                m_light.place(offset, 0, 1.0, 0);
            }
            m_context.surface()->m_target.lock();
            CGSurfaceQnx *surface = m_context.surface();
            EGLContext context = surface->m_eglContext;
            memTracker.addContext(context, m_context.graphics()->colorDepth(surface));
            glClear(GL_DEPTH_BUFFER_BIT);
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
            glScalef(1.0f, -1.0f, 0.1f);
            m_light.draw(0, m_styles->m_style, m_816);
            glPopMatrix();
            glDisable(GL_LIGHTING);
            m_context.surface()->m_target.unlock();
        }
        if (m_context.graphics()->clientVersion() == 3 || m_context.graphics()->clientVersion() == 0) {
            m_context.surface()->m_target.lock();
            glFinish();
            m_context.surface()->m_target.unlock();
        }
        m_3536 = 1;
    }
}
