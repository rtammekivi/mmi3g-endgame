/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 eglGetError=0x0804b644 eglMakeCurrent=0x0804ca48 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CGAGLQnx11makeCurrentEP12CGSurfaceQnx=0x08d08be4 _ZNK8CGAGLQnx10colorDepthEPK12CGSurfaceQnx=0x08d08540 _ZNK8CGAGLQnx11colorFormatEPK12CGSurfaceQnx=0x08d084d4 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CGAGLQnx.h"

enum { GL_RGB = 0x1907 };

enum { GF_FORMAT_PKLE_RGB565 = 0x1110, GF_FORMAT_PKLE_ARGB1555 = 0x1510 };

class CGOpenGLConfiguration {
public:
    static CGOpenGLConfiguration &instance() __asm__("FUN_08d0d4dc");
    const int &value(const CHBString &name) const __asm__("FUN_08d0d7cc");
};

extern const char s_0982f074[] __asm__("s_0982f074");
extern const char s_0982f08c[] __asm__("s_0982f08c");
extern const CHBTraceInfo traceGetColorDepth __asm__("d_09d0c9d0");
extern const CHBTraceInfo traceMakeCurrent __asm__("d_09d0ca18");

int CGAGLQnx::colorFormat(const CGSurfaceQnx *surface) const
{
    if (surface->m_colorDepth == 16) {
        int format = CGOpenGLConfiguration::instance().value(s_0982f074);
        if (format == GL_RGB)
            return GF_FORMAT_PKLE_RGB565;
        return GF_FORMAT_PKLE_ARGB1555;
    }
    return m_displayFormat.m_format;
}

int CGAGLQnx::colorDepth(const CGSurfaceQnx *surface) const
{
    CHBTrace trace(&traceGetColorDepth);
    int format = colorFormat(surface);
    int depth = format & 63;
    if (int isUnexpected = (depth != 16) & (depth != 32))
        trace.warning(s_0982f08c, depth, format);
    return depth;
}

void CGAGLQnx::makeCurrent(CGSurfaceQnx *surface)
{
    CHBTrace trace(&traceMakeCurrent);
    if (!eglMakeCurrent(m_display, surface->m_eglSurface, surface->m_eglSurface, surface->m_eglContext))
        REPORT_EGL_ERROR(802)
    memTracker.addContext(surface->m_eglContext, colorDepth(surface));
}
