/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 eglDestroySurface=0x0804c0c4 eglCreatePixmapSurface=0x0804984c eglGetConfigAttrib=0x0804ce54 gf_surface_free=0x0804a390 gf_surface_get_info=0x08049d38 gf_context_set_surface=0x0804c818 _ZN12CGSurfaceQnx13windowSurfaceEi=0x08d06890 _ZN12CGSurfaceQnx15createGFSurfaceERK10CGWindowIdP7_gf_dev=0x08d06a08 _ZN12CGSurfaceQnx16createEGLSurfaceEPvP15CGWindowSurfaceRK10CGWindowId=0x08d06ca4 _ZN12CGSurfaceQnx19attachWindowSurfaceEPvP7_gf_devRK10CGWindowId=0x08d06f38 _ZN12CGSurfaceQnx19releaseOldestWindowEPv=0x08d068d0 */
#include "CGAGLQnx.h"

enum { EGL_DEPTH_SIZE = 0x3025, EGL_STENCIL_SIZE = 0x3026 };

struct gf_surface_info_t {
    unsigned sid;
    unsigned w;
    unsigned h;
    unsigned stride;
    unsigned format;
    unsigned reserved[12];
};

extern "C" {
EGLSurface eglCreatePixmapSurface(EGLDisplay display, EGLConfig config, gf_surface_t pixmap, const int *attributes);
int eglGetConfigAttrib(EGLDisplay display, EGLConfig config, int attribute, int *value);
int gf_surface_get_info(gf_surface_t surface, gf_surface_info_t *info);
}

extern const char s_0982ec94[] __asm__("s_0982ec94");
extern const char s_0982ecd8[] __asm__("s_0982ecd8");
extern const char s_0982ecfc[] __asm__("s_0982ecfc");
extern const char s_0982ed38[] __asm__("s_0982ed38");
extern const char s_0982ed48[] __asm__("s_0982ed48");
extern const char s_0982ed78[] __asm__("s_0982ed78");
extern const CHBTraceInfo traceCreateEGLSurface __asm__("d_09d0c91c");
extern const CHBTraceInfo traceAttachWindowSurface __asm__("d_09d0c9dc");

void CGSurfaceQnx::createEGLSurface(EGLDisplay display, CGWindowSurface *window, const CGWindowId &id)
{
    CHBTrace trace(&traceCreateEGLSurface);
    EGLConfig config = m_148 ? CGGlobalGFInitialization::getZBufferConfig() : CGGlobalGFInitialization::getConfig();
    EGLSurface surface = 0;
    if (gf_surface_t pixmap = window->surface())
        surface = eglCreatePixmapSurface(display, config, pixmap, 0);
    if (!surface) {
        gf_surface_info_t info;
        gf_surface_get_info(window->surface(), &info);
        trace.error(s_0982ec94, display, config, m_gfSurface);
        trace.error(s_0982ecd8, info.w, info.h, info.stride);
        REPORT_EGL_ERROR(275)
    }
    int depthSize;
    int stencilSize;
    if (!eglGetConfigAttrib(display, config, EGL_DEPTH_SIZE, &depthSize))
        REPORT_EGL_ERROR(279)
    if (!eglGetConfigAttrib(display, config, EGL_STENCIL_SIZE, &stencilSize))
        REPORT_EGL_ERROR(281)
    memTracker.addContext(0, depthSize + stencilSize);
    memTracker.addEglSurface(surface, id.size().width(), id.size().height());
    window->setEglSurface(surface);
}

void CGSurfaceQnx::attachWindowSurface(EGLDisplay display, gf_dev_t device, const CGWindowId &window)
{
    CHBTrace trace(&traceAttachWindowSurface);
    trace.info(s_0982ecfc, window.surfaceId(), window.alphaSurfaceId());
    CGGRGraphicLocker::lock();
    if (m_surfaceId == -1) {
        memTracker.freeEglSurface(m_eglSurface);
        if (m_eglSurface && !eglDestroySurface(display, m_eglSurface))
            REPORT_EGL_ERROR(305)
        memTracker.freeSurface(m_gfSurface);
        gf_surface_free(m_gfSurface);
        if (m_gfAlphaSurface)
            gf_surface_free(m_gfAlphaSurface);
        m_surfaceId = 0;
    }
    if (!window.isValid()) {
        trace.info(s_0982ed38);
        m_gfSurface = 0;
        m_gfAlphaSurface = 0;
        m_eglSurface = 0;
    } else {
        if (m_window)
            hbAssertFailed(324, s_0982eb70);
        m_window = windowSurface(window.id());
        if (!m_window) {
            releaseOldestWindow(display);
            m_window = createGFSurface(window, device);
        }
        CGWindowSurface *const current = m_window;
        if (!current->eglSurface())
            createEGLSurface(display, current, window);
        const CGWindowSurface *const attached = m_window;
        m_gfSurface = attached->surface();
        m_gfAlphaSurface = attached->alphaSurface();
        m_eglSurface = attached->eglSurface();
        readBufferSize();
        if (m_gfSurface)
            CHECK_GF(348, gf_context_set_surface(m_gfContext, m_gfSurface), s_0982ed48)
        if (m_gfAlphaSurface)
            CHECK_GF(352, gf_context_set_surface(m_gfAlphaContext, m_gfAlphaSurface), s_0982ed78)
    }
    CGGRGraphicLocker::unlock();
    m_target.set(display, m_eglSurface, m_eglContext);
    m_size = window.surfaceSize();
    m_visibleSize = window.size();
}
