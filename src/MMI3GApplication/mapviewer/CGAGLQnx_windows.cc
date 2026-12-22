/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 eglDestroySurface=0x0804c0c4 gf_surface_free=0x0804a390 gf_surface_attach_by_sid=0x0804ae48 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CGSurfaceQnxC1Ev=0x08d0678c _ZNK12CGSurfaceQnx7isReadyEv=0x08d067f0 _ZN12CGSurfaceQnx13windowSurfaceEi=0x08d06890 _ZN12CGSurfaceQnx19releaseOldestWindowEPv=0x08d068d0 _ZN12CGSurfaceQnx15createGFSurfaceERK10CGWindowIdP7_gf_dev=0x08d06a08 _ZN12CGSurfaceQnx23emptyWindowSurfaceCacheEPv=0x08d07290 _ZN12CGSurfaceQnx19detachWindowSurfaceEPvi=0x08d07404 _ZN15CGWindowSurfaceC1Ev=0x08d0676c _ZN9CGSurfaceC2Ev=0x08d0ddf4 */
#include "CGAGLQnx.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern const char s_0982eb84[] __asm__("s_0982eb84");
extern const char s_0982ec04[] __asm__("s_0982ec04");
extern const char s_0982edb0[] __asm__("s_0982edb0");
extern const CHBTraceInfo traceCreateGFSurface __asm__("d_09d0c928");
extern const CHBTraceInfo traceEmptyCache __asm__("d_09d0c9c4");
extern const CHBTraceInfo traceDetachWindowSurface __asm__("d_09d0c910");

CGSurfaceQnx::CGSurfaceQnx()
    : m_window(0), m_gfSurface(0), m_gfAlphaSurface(0), m_gfContext(0), m_gfAlphaContext(0), m_eglSurface(0),
      m_eglContext(0), m_surfaceId(-1), m_140(0), m_144(0), m_hasZBuffer(0)
{
}

int CGSurfaceQnx::isReady() const
{
    return m_gfSurface && m_eglSurface;
}

CGWindowSurface *CGSurfaceQnx::windowSurface(int id)
{
    for (int i = 0; i < WindowCount; i++) {
        if (m_windows[i].id() == id)
            return &m_windows[i];
    }
    return 0;
}

void CGSurfaceQnx::releaseOldestWindow(EGLDisplay display)
{
    CGWindowSurface &window = m_windows[WindowCount - 1];
    if (window.id() != CGWindowSurface::NoWindow) {
        EGLSurface surface = window.eglSurface();
        memTracker.freeEglSurface(surface);
        if (surface && !eglDestroySurface(display, surface))
            REPORT_EGL_ERROR(203)
        if (window.isOwned()) {
            gf_surface_free(window.surface());
            if (gf_surface_t alphaSurface = window.alphaSurface())
                gf_surface_free(alphaSurface);
        }
    }
    for (int i = WindowCount - 2; i >= 0; i--)
        memcpy(&m_windows[i + 1], &m_windows[i], sizeof(CGWindowSurface));
}

CGWindowSurface *CGSurfaceQnx::createGFSurface(const CGWindowId &window, gf_dev_t device)
{
    CHBTrace trace(&traceCreateGFSurface);
    gf_surface_t surface = 0;
    gf_surface_t alphaSurface = 0;
    int isShared = window.isShared();
    if (isShared) {
        if (window.surfaceId() != -1)
            CHECK_GF(233, gf_surface_attach_by_sid(&surface, device, window.surfaceId()), s_0982eb84)
        if (window.alphaSurfaceId() != -1)
            CHECK_GF(237, gf_surface_attach_by_sid(&alphaSurface, device, window.alphaSurfaceId()), s_0982ec04)
    } else {
        surface = (gf_surface_t)window.surfaceId();
        if (!surface)
            hbAssertFailed(244, s_0982eb70);
    }
    m_windows[0].set(window.id(), surface, alphaSurface, isShared);
    return &m_windows[0];
}

void CGSurfaceQnx::emptyWindowSurfaceCache(EGLDisplay display)
{
    CHBTrace trace(&traceEmptyCache);
    for (int i = WindowCount - 1; i >= 0; i--) {
        CGWindowSurface &window = m_windows[i];
        if (window.id() != CGWindowSurface::NoWindow) {
            EGLSurface surface = window.eglSurface();
            memTracker.freeEglSurface(surface);
            CGGRGraphicLocker::lock();
            if (surface && !eglDestroySurface(display, surface))
                REPORT_EGL_ERROR(378)
            CGGRGraphicLocker::unlock();
            if (window.isOwned()) {
                gf_surface_free(window.surface());
                if (gf_surface_t alphaSurface = window.alphaSurface())
                    gf_surface_free(alphaSurface);
            }
            window.set(CGWindowSurface::NoWindow, 0, 0, 0);
            window.setEglSurface(0);
        }
    }
}

void CGSurfaceQnx::detachWindowSurface(EGLDisplay display, int isDestroyed)
{
    CHBTrace trace(&traceDetachWindowSurface);
    if (!m_window) {
        hbAssertFailed(399, s_0982eb70);
    } else if (isDestroyed && m_window->eglSurface()) {
        trace.info(s_0982edb0);
        EGLSurface surface = m_window->eglSurface();
        CGGRGraphicLocker::lock();
        if (!eglDestroySurface(display, surface))
            REPORT_EGL_ERROR(406)
        CGGRGraphicLocker::unlock();
        m_window->setEglSurface(0);
    }
    m_gfSurface = 0;
    m_gfAlphaSurface = 0;
    m_eglSurface = 0;
    m_window = 0;
}
