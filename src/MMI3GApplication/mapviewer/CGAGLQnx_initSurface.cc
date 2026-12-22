/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 eglDestroySurface=0x0804c0c4 eglCreatePixmapSurface=0x0804984c eglGetConfigAttrib=0x0804ce54 eglCreateContext=0x080497c0 gf_context_create=0x0804a6a0 gf_surface_free=0x0804a390 gf_surface_get_info=0x08049d38 gf_context_set_surface=0x0804c818 _ZN8CGAGLQnx11initSurfaceEP12CGSurfaceQnx=0x08d08cd4 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZN8CGAGLQnx15recreateSurfaceEP12CGSurfaceQnxi=0x08d085b0 _ZNK8CGAGLQnx10colorDepthEPK12CGSurfaceQnx=0x08d08540 _ZNK8CGAGLQnx11colorFormatEPK12CGSurfaceQnx=0x08d084d4 _ZN14CGRenderTarget4lockEv=0x08d0f5f0 */
#include "CGAGLQnx.h"

namespace NG3D {
int gf_surface_create(gf_surface_t *surface, gf_dev_t device, int width, int height, int format, void *buffer,
                      int flags) __asm__("FUN_09259ad8");
}

enum { SurfaceFlags = 11, AlphaFormat = 8, AlphaFlags = 1 };

extern const char s_0982f0b0[] __asm__("s_0982f0b0");
extern const char s_0982f0d0[] __asm__("s_0982f0d0");
extern const char s_0982f108[] __asm__("s_0982f108");
extern const char s_0982f1ac[] __asm__("s_0982f1ac");
extern const char s_0982f1d8[] __asm__("s_0982f1d8");
extern const char s_0982f218[] __asm__("s_0982f218");
extern const char s_0982f2a8[] __asm__("s_0982f2a8");
extern const char s_0982f2c0[] __asm__("s_0982f2c0");
extern const char s_0982f2e8[] __asm__("s_0982f2e8");
extern const char s_0982f314[] __asm__("s_0982f314");
extern const char s_0982f3b8[] __asm__("s_0982f3b8");
extern const CHBTraceInfo traceInitSurface __asm__("d_09d0c9f4");
extern const CHBTraceInfo traceRecreateSurface __asm__("d_09d0ca0c");

inline int maximum(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

void CGAGLQnx::initSurface(CGSurfaceQnx *surface)
{
    CHBTrace trace(&traceInitSurface);
    surface->m_surfaceId = -1;
    if (!surface->m_size.width() || !surface->m_size.height())
        surface->m_size = CGSurfaceSize(1, 1);
    int format = colorFormat(surface);
    if (m_buffer) {
        m_displayFormat.m_flags = SurfaceFlags;
        CHECK_GF(616,
                 NG3D::gf_surface_create(&surface->m_gfSurface, m_device, surface->m_size.width(),
                                         surface->m_size.height(), format, 0, m_displayFormat.m_flags),
                 s_0982f218)
    } else {
        CHECK_GF(623,
                 NG3D::gf_surface_create(&surface->m_gfSurface, m_device, surface->m_size.width(),
                                         surface->m_size.height(), format, m_buffer, m_displayFormat.m_flags),
                 s_0982f218)
        memTracker.addContext(0, colorDepth(surface));
        memTracker.addSurface(surface->m_gfSurface, surface->m_size.width(), surface->m_size.height());
        trace.info(s_0982f2a8, surface->m_gfSurface);
    }
    EGLConfig config;
    if (colorDepth(surface) == 32 || m_mode != PbufferMode)
        config = surface->m_hasZBuffer ? CGGlobalGFInitialization::getZBufferConfig() : m_config;
    else
        config = pbufferConfig();
    CGGRGraphicLocker::lock();
    surface->m_eglSurface = eglCreatePixmapSurface(m_display, config, surface->m_gfSurface, 0);
    if (!surface->m_eglSurface) {
        gf_surface_info_t info;
        gf_surface_get_info(surface->m_gfSurface, &info);
        trace.error(s_0982ec94, m_display, config, surface->m_gfSurface);
        trace.error(s_0982ecd8, info.w, info.h, info.format);
        REPORT_EGL_ERROR(646)
    }
    int depthSize;
    int stencilSize;
    if (!eglGetConfigAttrib(m_display, config, EGL_DEPTH_SIZE, &depthSize))
        REPORT_EGL_ERROR(649)
    if (!eglGetConfigAttrib(m_display, config, EGL_STENCIL_SIZE, &stencilSize))
        REPORT_EGL_ERROR(651)
    memTracker.addContext(0, depthSize + stencilSize);
    memTracker.addEglSurface(surface->m_eglSurface, surface->m_visibleSize.width(), surface->m_visibleSize.height());
    surface->readBufferSize();
    if (surface != sharedSurface)
        surface->m_eglContext = eglCreateContext(m_display, config, sharedSurface->m_eglContext, 0);
    else
        surface->m_eglContext = eglCreateContext(m_display, config, 0, 0);
    CGGRGraphicLocker::unlock();
    if (!surface->m_eglContext)
        REPORT_EGL_ERROR(673)
    CHECK_GF(676, gf_context_create(&surface->m_gfContext), s_0982f2c0)
    CHECK_GF(678, gf_context_set_surface(surface->m_gfContext, surface->m_gfSurface), s_0982f1d8)
    surface->m_target.set(m_display, surface->m_eglSurface, surface->m_eglContext);
    surface->m_visibleSize = surface->m_size;
    CHECK_GF(682, gf_context_create(&surface->m_gfAlphaContext), s_0982f2e8)
    if (surface->m_hasAlphaSurface) {
        CHECK_GF(685,
                 NG3D::gf_surface_create(&surface->m_gfAlphaSurface, m_device, surface->m_size.width(),
                                         surface->m_size.height(), AlphaFormat, 0, AlphaFlags),
                 s_0982f314)
        CHECK_GF(686, gf_context_set_surface(surface->m_gfAlphaContext, surface->m_gfAlphaSurface), s_0982f3b8)
    }
    surface->m_target.lock();
    makeCurrent(surface);
    initState();
    makeUncurrent();
    surface->m_target.unlock();
}

void CGAGLQnx::recreateSurface(CGSurfaceQnx *surface, int isGrowing)
{
    CHBTrace trace(&traceRecreateSurface);
    if (isGrowing)
        surface->m_visibleSize = CGSurfaceSize(maximum(surface->m_visibleSize.width(), surface->m_size.width()),
                                               maximum(surface->m_visibleSize.height(), surface->m_size.height()));
    else
        surface->m_visibleSize = surface->m_size;
    if (!surface->m_eglContext)
        REPORT_EGL_ERROR(872)
    EGLSurface eglSurface = surface->m_eglSurface;
    gf_surface_t gfSurface = surface->m_gfSurface;
    int format = colorFormat(surface);
    trace.info(s_0982f0b0, surface, m_device);
    memTracker.freeSurface(gfSurface);
    if (gfSurface)
        gf_surface_free(gfSurface);
    CGGRGraphicLocker::lock();
    memTracker.freeEglSurface(eglSurface);
    if (eglSurface && !eglDestroySurface(m_display, eglSurface))
        REPORT_EGL_ERROR(889)
    CGGRGraphicLocker::unlock();
    void *const buffer = m_buffer;
    if (buffer) {
        m_displayFormat.m_flags = SurfaceFlags;
        trace.info(s_0982f0d0, &surface->m_gfSurface, surface->m_visibleSize.width(), surface->m_visibleSize.height(),
                   m_displayFormat.m_format, m_displayFormat.m_flags);
        CHECK_GF(905,
                 NG3D::gf_surface_create(&surface->m_gfSurface, m_device, surface->m_visibleSize.width(),
                                         surface->m_visibleSize.height(), format, 0, m_displayFormat.m_flags),
                 s_0982f108)
    } else {
        trace.info(s_0982f1ac, &surface->m_gfSurface, surface->m_visibleSize.width(), surface->m_visibleSize.height(),
                   m_displayFormat.m_format, m_displayFormat.m_flags);
        CHECK_GF(926,
                 NG3D::gf_surface_create(&surface->m_gfSurface, m_device, surface->m_visibleSize.width(),
                                         surface->m_visibleSize.height(), format, buffer, m_displayFormat.m_flags),
                 s_0982f108)
    }
    memTracker.addContext(0, colorDepth(surface));
    memTracker.addSurface(surface->m_gfSurface, surface->m_visibleSize.width(), surface->m_visibleSize.height());
    CGGRGraphicLocker::lock();
    EGLConfig config = surface->m_hasZBuffer ? CGGlobalGFInitialization::getZBufferConfig() : m_config;
    if (surface->m_gfSurface) {
        surface->m_eglSurface = eglCreatePixmapSurface(m_display, config, surface->m_gfSurface, 0);
        if (!surface->m_eglSurface) {
            gf_surface_info_t info;
            gf_surface_get_info(surface->m_gfSurface, &info);
            trace.error(s_0982ec94, m_display, config, surface->m_gfSurface);
            trace.error(s_0982ecd8, info.w, info.h, info.format);
            REPORT_EGL_ERROR(950)
        }
    } else {
        surface->m_eglSurface = 0;
    }
    int depthSize;
    int stencilSize;
    if (!eglGetConfigAttrib(m_display, config, EGL_DEPTH_SIZE, &depthSize))
        REPORT_EGL_ERROR(959)
    if (!eglGetConfigAttrib(m_display, config, EGL_STENCIL_SIZE, &stencilSize))
        REPORT_EGL_ERROR(961)
    memTracker.addContext(0, depthSize + stencilSize);
    memTracker.addEglSurface(surface->m_eglSurface, surface->m_visibleSize.width(), surface->m_visibleSize.height());
    if (surface->m_gfSurface) {
        CHECK_GF(969, gf_context_set_surface(surface->m_gfContext, surface->m_gfSurface), s_0982f1d8)
        surface->readBufferSize();
    }
    surface->m_target.set(m_display, surface->m_eglSurface, surface->m_eglContext);
    CGGRGraphicLocker::unlock();
}
