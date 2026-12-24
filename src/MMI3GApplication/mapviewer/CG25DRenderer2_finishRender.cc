/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CGRenderTarget4lockEv=0x08d0f5f0 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN8CGAGLQnx4blitEP12CGSurfaceQnxRK11CScreenRectS1_RK12CScreenPoint=0x08d07b9c _ZN9CGAGLBase11setViewportEP9CGSurfaceRK11CScreenRect=0x08d0e1b4 */
#include "CG25DRenderer2.h"
#include "CHBTrace.h"

extern "C" void glMatrixMode(unsigned mode) __asm__("FUN_0804a0d4");
extern "C" void glLoadIdentity() __asm__("FUN_0804b3f8");
extern "C" int glGetError() __asm__("FUN_0804b28c");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");

extern const CHBTraceInfo traceFinishRender __asm__("d_09d8a21c");
extern const char textNamingError[] __asm__("s_09a0c0b0");
extern const char textCarsorError[] __asm__("s_09a0c0d8");

enum {
    GL_MODELVIEW = 0x1700,
    GL_PROJECTION = 0x1701,
    GL_TEXTURE = 0x1702
};

enum { OverlayRedrawDelay = 20 };

static inline CScreenPoint difference(const CScreenPoint &a, const CScreenPoint &b)
{
    return CScreenPoint(a.x() - b.x(), a.y() - b.y());
}

static inline bool isHidden(const CScreenRect &visible)
{
    return !visible.size().width() || !visible.size().height();
}

void CG25DRenderer2::finishRender()
{
    CHBTrace trace(&traceFinishRender);
    if (!m_isFinished) {
        beginScreen();
        glMatrixMode(GL_TEXTURE);
        glLoadIdentity();
        m_painter->setMatrixMode(GL_MODELVIEW);
        drawMarkers(m_styles);
        m_painter->setMatrixMode(GL_PROJECTION);
        m_painter->pushMatrix();
        m_painter->setMatrixMode(GL_MODELVIEW);
        m_painter->pushMatrix();
        m_highlight.draw();
        drawGroups();
        if (m_context.m_images->count())
            drawTexturedFaces();
        m_painter->setMatrixMode(GL_PROJECTION);
        m_painter->popMatrix();
        m_painter->setMatrixMode(GL_MODELVIEW);
        m_painter->popMatrix();
        renderTemporaryIcons((m_isFinished = 1, m_styles));
        if (drawOverlays())
            m_redrawDelay = OverlayRedrawDelay;
        else
            m_redrawDelay = 0;
        int error = glGetError();
        if (error)
            trace.error(textNamingError, glErrorName(error));
        if (m_styles && m_styles->m_hasCarsor && m_viewCenter.y() > m_skyHeight) {
            if (m_target.m_kind == Offscreen && (m_target.m_surface || (hbAssertFailed(1150, fileCG25DRenderer2), 0)) && m_target.m_surface->size().width() > 1 && m_target.m_surface->size().height() > 1) {
                CScreenPoint half(m_target.m_surface->size().width() / 2, m_target.m_surface->size().height() / 2);
                CScreenRect area(difference(m_viewCenter, half), m_target.m_surface->size());
                if (!isHidden(area & CScreenRect(nullScreenPoint, m_buffer->size()))) {
                    m_context.graphics()->blit(m_buffer, area, m_target.m_surface, nullScreenPoint);
                    draw3DCarsor(m_styles, 0, 0, 0);
                    CScreenPoint origin(0, 0);
                    CScreenRect source(origin, m_target.m_surface->size());
                    const CScreenPoint &center = m_viewCenter;
                    CScreenPoint position = difference(center, half);
                    m_context.graphics()->blit(m_target.m_surface, source, m_buffer, position);
                }
            } else {
                draw3DCarsor(m_styles, 0, 0, 0);
            }
        }
        error = glGetError();
        if (error)
            trace.error(textCarsorError, glErrorName(error));
        m_context.graphics()->makeUncurrent();
        m_context.surface()->m_target.unlock();
    }
}
