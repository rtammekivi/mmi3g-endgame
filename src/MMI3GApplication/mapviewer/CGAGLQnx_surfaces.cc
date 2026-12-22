/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV8CGAGLQnx=0x0982eb3c memset=0x0804b7cc printf=0x08048fc4 eglGetError=0x0804b644 eglDestroySurface=0x0804c0c4 eglDestroyContext=0x0804a438 eglBindTexImage=0x0804ce70 eglCreatePbufferSurface=0x0804a828 gf_surface_free=0x0804a390 gf_context_free=0x0804c7fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CGAGLQnxC1Ev=0x08d0753c _ZN8CGAGLQnx11bindSurfaceEP12CGSurfaceQnx=0x08d075e0 _ZN8CGAGLQnx18initPBufferSurfaceEP12CGSurfaceQnxPKS0_=0x08d07798 _ZN8CGAGLQnx7cleanupEP12CGSurfaceQnx=0x08d078dc _ZN13CGSurfacePairC1Ev=0x08d06758 _ZN9CGAGLBaseC2Ev=0x08d0e4c8 */
#include "CGAGLQnx.h"

extern "C" void *memset(void *data, int value, unsigned size);
extern const char s_0982edc4[] __asm__("s_0982edc4");
extern const CHBTraceInfo traceCGAGLQnx __asm__("d_09d0ca3c");
extern const CHBTraceInfo traceInitPBufferSurface __asm__("d_09d0c9b8");
extern const CHBTraceInfo traceCleanup __asm__("d_09d0ca48");
extern bool hasPbufferSize __asm__("d_09d0ca5c");
extern int pbufferAttributes[5] __asm__("d_09a5aeb4");
void copyPixmapToPbuffer(int *visibleSize, EGLDisplay display, EGLSurface surface, EGLContext context)
    __asm__("FUN_08d0f5b4");

CGAGLQnx::CGAGLQnx() : m_48(0), m_52(0), m_56(0), m_display(0), m_device(0), m_76(0)
{
    memset(m_80, 0, sizeof(m_80));
    CHBTrace trace(&traceCGAGLQnx);
    trace.info(s_0982edc4);
}

void CGAGLQnx::bindSurface(CGSurfaceQnx *surface)
{
    if (!eglBindTexImage(m_display, surface->m_eglSurface, EGL_BACK_BUFFER))
        REPORT_EGL_ERROR(520)
}

int CGAGLQnx::initPBufferSurface(CGSurfaceQnx *surface, const CGSurfaceQnx *const shared)
{
    CHBTrace trace(&traceInitPBufferSurface);
    CGGRGraphicLocker::lock();
    EGLConfig config = pbufferConfig();
    if (!hasPbufferSize) {
        pbufferAttributes[1] = surface->m_size.width();
        pbufferAttributes[3] = surface->m_size.height();
        hasPbufferSize = true;
    }
    surface->m_eglSurface = eglCreatePbufferSurface(m_display, config, pbufferAttributes);
    if (!surface->m_eglSurface)
        REPORT_EGL_ERROR(564)
    CGGRGraphicLocker::unlock();
    surface->m_eglContext = shared->m_eglContext;
    copyPixmapToPbuffer(surface->m_8, m_display, surface->m_eglSurface, surface->m_eglContext);
    surface->m_surfaceId = 0;
    surface->m_gfAlphaContext = 0;
    surface->m_gfSurface = 0;
    surface->m_gfAlphaSurface = 0;
    surface->m_gfContext = 0;
    surface->m_visibleSize = surface->m_size;
    return 1;
}

void CGAGLQnx::cleanup(CGSurfaceQnx *surface)
{
    CHBTrace trace(&traceCleanup);
    int isPbuffer = surface->m_gfSurface == 0;
    if (surface->m_surfaceId == -1) {
        memTracker.freeSurface(surface->m_gfSurface);
        gf_surface_free(surface->m_gfSurface);
    }
    if (!isPbuffer) {
        gf_context_free(surface->m_gfContext);
        gf_context_free(surface->m_gfAlphaContext);
    }
    CGGRGraphicLocker::lock();
    memTracker.freeEglSurface(surface->m_eglSurface);
    if (surface->m_eglSurface && !eglDestroySurface(m_display, surface->m_eglSurface))
        REPORT_EGL_ERROR(730)
    if (!isPbuffer)
        eglDestroyContext(m_display, surface->m_eglContext);
    CGGRGraphicLocker::unlock();
    surface->m_visibleSize = CGSurfaceSize(0, 0);
    surface->m_size = CGSurfaceSize(0, 0);
}
