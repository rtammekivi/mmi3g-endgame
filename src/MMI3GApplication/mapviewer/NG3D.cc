/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/browser */
/* asmtree-syms: printf=0x08048fc4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c gf_surface_create=0x0804b548 */
#include "gf.h"
#include "CHBTrace.h"

extern "C" {
int printf(const char *format, ...);
int gf_surface_create(gf_surface_t *surface, gf_dev_t device, int width, int height, gf_format_t format,
                      const gf_palette_t *palette, unsigned flags);
}

enum EEglError {
    EGL_SUCCESS = 0x3000,
    EGL_NOT_INITIALIZED,
    EGL_BAD_ACCESS,
    EGL_BAD_ALLOC,
    EGL_BAD_ATTRIBUTE,
    EGL_BAD_CONFIG,
    EGL_BAD_CONTEXT,
    EGL_BAD_CURRENT_SURFACE,
    EGL_BAD_DISPLAY,
    EGL_BAD_MATCH,
    EGL_BAD_NATIVE_PIXMAP,
    EGL_BAD_NATIVE_WINDOW,
    EGL_BAD_PARAMETER,
    EGL_BAD_SURFACE
};

enum EGlError {
    GL_NO_ERROR,
    GL_INVALID_ENUM = 0x500,
    GL_INVALID_VALUE,
    GL_INVALID_OPERATION,
    GL_STACK_OVERFLOW,
    GL_STACK_UNDERFLOW,
    GL_OUT_OF_MEMORY
};

enum EGfFormat {
    GF_FORMAT_INVALID = 0x0,
    GF_FORMAT_BYTE = 0x8,
    GF_FORMAT_PAL8 = 0x808,
    GF_FORMAT_BGR888 = 0x1018,
    GF_FORMAT_PKLE_RGB565 = 0x1110,
    GF_FORMAT_PKBE_RGB565 = 0x1210,
    GF_FORMAT_PACK_RGB565 = 0x1310,
    GF_FORMAT_BGRA8888 = 0x1420,
    GF_FORMAT_PKLE_ARGB1555 = 0x1510,
    GF_FORMAT_PKBE_ARGB1555 = 0x1610,
    GF_FORMAT_PACK_ARGB1555 = 0x1710,
    GF_FORMAT_PLANAR_YUV_YVU9 = 0x1002088,
    GF_FORMAT_PLANAR_YUV_YV12 = 0x2002088,
    GF_FORMAT_PLANAR_YUV_420 = 0x3002088,
    GF_FORMAT_PKLE_YUV_UYVY = 0x1002110,
    GF_FORMAT_PKBE_YUV_UYVY = 0x1002210,
    GF_FORMAT_PACK_YUV_UYVY = 0x1002310,
    GF_FORMAT_PKLE_YUV_YUY2 = 0x2002110,
    GF_FORMAT_PKBE_YUV_YUY2 = 0x2002210,
    GF_FORMAT_PACK_YUV_YUY2 = 0x2002310,
    GF_FORMAT_PKLE_YUV_YVYU = 0x3002110,
    GF_FORMAT_PKBE_YUV_YVYU = 0x3002210,
    GF_FORMAT_PACK_YUV_YVYU = 0x3002310,
    GF_FORMAT_PKLE_YUV_V422 = 0x4002110,
    GF_FORMAT_PKBE_YUV_V422 = 0x4002210,
    GF_FORMAT_PACK_YUV_V422 = 0x4002310,
};

extern const CHBTraceInfo traceSurfaceCreate __asm__("d_09d83734");
extern const char s_EGL_SUCCESS[] __asm__("s_099f6d64");
extern const char s_EGL_NOT_INITIALIZED[] __asm__("s_099f6d70");
extern const char s_EGL_BAD_ACCESS[] __asm__("s_099f6d84");
extern const char s_EGL_BAD_ALLOC[] __asm__("s_099f6d94");
extern const char s_EGL_BAD_ATTRIBUTE[] __asm__("s_099f6da4");
extern const char s_EGL_BAD_CONTEXT[] __asm__("s_099f6db8");
extern const char s_EGL_BAD_CONFIG[] __asm__("s_099f6dc8");
extern const char s_EGL_BAD_CURRENT_SURFACE[] __asm__("s_099f6dd8");
extern const char s_EGL_BAD_DISPLAY[] __asm__("s_099f6df0");
extern const char s_EGL_BAD_SURFACE[] __asm__("s_099f6e00");
extern const char s_EGL_BAD_MATCH[] __asm__("s_099f6e10");
extern const char s_EGL_BAD_PARAMETER[] __asm__("s_099f6e20");
extern const char s_EGL_BAD_NATIVE_PIXMAP[] __asm__("s_099f6e34");
extern const char s_EGL_BAD_NATIVE_WINDOW[] __asm__("s_099f6e4c");
extern const char s_retval[] __asm__("s_099f6e64");
extern const char s_unknownEglReturnValue[] __asm__("s_099f6e70");
extern const char s_gfSurfaceCreateFailedGfx[] __asm__("s_099f6e8c");
extern const char s_GF_FORMAT_INVALID[] __asm__("s_099f6f28");
extern const char s_GF_FORMAT_BYTE[] __asm__("s_099f6f3c");
extern const char s_GF_FORMAT_PAL8[] __asm__("s_099f6f18");
extern const char s_GF_FORMAT_BGR888[] __asm__("s_099f6f4c");
extern const char s_GF_FORMAT_PKLE_RGB565[] __asm__("s_099f6f60");
extern const char s_GF_FORMAT_PKBE_RGB565[] __asm__("s_099f6f00");
extern const char s_GF_FORMAT_PACK_RGB565[] __asm__("s_099f6f90");
extern const char s_GF_FORMAT_BGRA8888[] __asm__("s_099f6fa8");
extern const char s_GF_FORMAT_PKLE_ARGB1555[] __asm__("s_099f6f78");
extern const char s_GF_FORMAT_PKBE_ARGB1555[] __asm__("s_099f6fd4");
extern const char s_GF_FORMAT_PACK_ARGB1555[] __asm__("s_099f6fbc");
extern const char s_GF_FORMAT_PLANAR_YUV_YVU9[] __asm__("s_099f6fec");
extern const char s_GF_FORMAT_PLANAR_YUV_YV12[] __asm__("s_099f7024");
extern const char s_GF_FORMAT_PLANAR_YUV_420[] __asm__("s_099f7008");
extern const char s_GF_FORMAT_PKLE_YUV_UYVY[] __asm__("s_099f6ee8");
extern const char s_GF_FORMAT_PKBE_YUV_UYVY[] __asm__("s_099f7040");
extern const char s_GF_FORMAT_PACK_YUV_UYVY[] __asm__("s_099f7058");
extern const char s_GF_FORMAT_PKLE_YUV_YUY2[] __asm__("s_099f7088");
extern const char s_GF_FORMAT_PKBE_YUV_YUY2[] __asm__("s_099f7070");
extern const char s_GF_FORMAT_PACK_YUV_YUY2[] __asm__("s_099f70a0");
extern const char s_GF_FORMAT_PKLE_YUV_YVYU[] __asm__("s_099f70d0");
extern const char s_GF_FORMAT_PKBE_YUV_YVYU[] __asm__("s_099f70e8");
extern const char s_GF_FORMAT_PACK_YUV_YVYU[] __asm__("s_099f70b8");
extern const char s_GF_FORMAT_PKLE_YUV_V422[] __asm__("s_099f7118");
extern const char s_GF_FORMAT_PKBE_YUV_V422[] __asm__("s_099f7100");
extern const char s_GF_FORMAT_PACK_YUV_V422[] __asm__("s_099f7130");
extern const char s_unknownGfFormat[] __asm__("s_099f7148");
extern const char s_noError[] __asm__("s_099f7488");
extern const char s_invalidEnum[] __asm__("s_099f7468");
extern const char s_invalidValue[] __asm__("s_099f7478");
extern const char s_invalidOperation[] __asm__("s_099f7454");
extern const char s_stackOverflow[] __asm__("s_099f74a4");
extern const char s_stackUnderflow[] __asm__("s_099f7494");
extern const char s_outOfMemory[] __asm__("s_099f74b4");
extern const char s_unknown[] __asm__("s_099f74c4");

struct SAffine {
    double m_a;
    double m_b;
    double m_c;
    double m_d;
    double m_e;
    double m_f;
};

namespace NG3D {
const char *eglErrorName(int error) __asm__("FUN_092598bc");
void toMatrix(const SAffine &affine, float *matrix) __asm__("FUN_09259994");
int gf_surface_create(gf_surface_t *surface, gf_dev_t device, int width, int height, gf_format_t format,
                      const gf_palette_t *palette, unsigned flags) __asm__("FUN_09259ad8");
const char *gfFormatName(gf_format_t format) __asm__("FUN_09259b74");
const char *glErrorName(int error) __asm__("FUN_0925a0ac");
}

const char *NG3D::eglErrorName(int error)
{
    switch (error) {
    case EGL_SUCCESS:
        return s_EGL_SUCCESS;
    case EGL_NOT_INITIALIZED:
        return s_EGL_NOT_INITIALIZED;
    case EGL_BAD_ACCESS:
        return s_EGL_BAD_ACCESS;
    case EGL_BAD_ALLOC:
        return s_EGL_BAD_ALLOC;
    case EGL_BAD_ATTRIBUTE:
        return s_EGL_BAD_ATTRIBUTE;
    case EGL_BAD_CONTEXT:
        return s_EGL_BAD_CONTEXT;
    case EGL_BAD_CONFIG:
        return s_EGL_BAD_CONFIG;
    case EGL_BAD_CURRENT_SURFACE:
        return s_EGL_BAD_CURRENT_SURFACE;
    case EGL_BAD_DISPLAY:
        return s_EGL_BAD_DISPLAY;
    case EGL_BAD_SURFACE:
        return s_EGL_BAD_SURFACE;
    case EGL_BAD_MATCH:
        return s_EGL_BAD_MATCH;
    case EGL_BAD_PARAMETER:
        return s_EGL_BAD_PARAMETER;
    case EGL_BAD_NATIVE_PIXMAP:
        return s_EGL_BAD_NATIVE_PIXMAP;
    case EGL_BAD_NATIVE_WINDOW:
        return s_EGL_BAD_NATIVE_WINDOW;
    }
    printf(s_retval, error);
    return s_unknownEglReturnValue;
}

void NG3D::toMatrix(const SAffine &affine, float *matrix)
{
    *matrix++ = affine.m_a;
    *matrix++ = affine.m_d;
    *matrix++ = 0;
    *matrix++ = 0;
    *matrix++ = affine.m_b;
    *matrix++ = affine.m_e;
    *matrix++ = 0;
    *matrix++ = 0;
    *matrix++ = 0;
    *matrix++ = 0;
    *matrix++ = 1;
    *matrix++ = 0;
    *matrix++ = affine.m_c;
    *matrix++ = affine.m_f;
    *matrix++ = 0;
    *matrix = 1;
}

int NG3D::gf_surface_create(gf_surface_t *surface, gf_dev_t device, int width, int height, gf_format_t format,
                            const gf_palette_t *palette, unsigned flags)
{
    int result = ::gf_surface_create(surface, device, width, height, format, palette, flags);
    if (result) {
        CHBTrace trace(&traceSurfaceCreate);
        trace.error(s_gfSurfaceCreateFailedGfx, device, width, height, format, palette, flags, result);
        if (surface)
            *surface = 0;
    }
    return result;
}

const char *NG3D::gfFormatName(gf_format_t format)
{
    const char *name;
    switch (static_cast<int>(format)) {
    case GF_FORMAT_INVALID:
        name = s_GF_FORMAT_INVALID;
        break;
    case GF_FORMAT_BYTE:
        name = s_GF_FORMAT_BYTE;
        break;
    case GF_FORMAT_PAL8:
        name = s_GF_FORMAT_PAL8;
        break;
    case GF_FORMAT_BGR888:
        name = s_GF_FORMAT_BGR888;
        break;
    case GF_FORMAT_PKLE_RGB565:
        name = s_GF_FORMAT_PKLE_RGB565;
        break;
    case GF_FORMAT_PKBE_RGB565:
        name = s_GF_FORMAT_PKBE_RGB565;
        break;
    case GF_FORMAT_PACK_RGB565:
        name = s_GF_FORMAT_PACK_RGB565;
        break;
    case GF_FORMAT_BGRA8888:
        name = s_GF_FORMAT_BGRA8888;
        break;
    case GF_FORMAT_PKLE_ARGB1555:
        name = s_GF_FORMAT_PKLE_ARGB1555;
        break;
    case GF_FORMAT_PKBE_ARGB1555:
        name = s_GF_FORMAT_PKBE_ARGB1555;
        break;
    case GF_FORMAT_PACK_ARGB1555:
        name = s_GF_FORMAT_PACK_ARGB1555;
        break;
    case GF_FORMAT_PLANAR_YUV_YVU9:
        name = s_GF_FORMAT_PLANAR_YUV_YVU9;
        break;
    case GF_FORMAT_PLANAR_YUV_YV12:
        name = s_GF_FORMAT_PLANAR_YUV_YV12;
        break;
    case GF_FORMAT_PLANAR_YUV_420:
        name = s_GF_FORMAT_PLANAR_YUV_420;
        break;
    case GF_FORMAT_PKLE_YUV_UYVY:
        name = s_GF_FORMAT_PKLE_YUV_UYVY;
        break;
    case GF_FORMAT_PKBE_YUV_UYVY:
        name = s_GF_FORMAT_PKBE_YUV_UYVY;
        break;
    case GF_FORMAT_PACK_YUV_UYVY:
        name = s_GF_FORMAT_PACK_YUV_UYVY;
        break;
    case GF_FORMAT_PKLE_YUV_YUY2:
        name = s_GF_FORMAT_PKLE_YUV_YUY2;
        break;
    case GF_FORMAT_PKBE_YUV_YUY2:
        name = s_GF_FORMAT_PKBE_YUV_YUY2;
        break;
    case GF_FORMAT_PACK_YUV_YUY2:
        name = s_GF_FORMAT_PACK_YUV_YUY2;
        break;
    case GF_FORMAT_PKLE_YUV_YVYU:
        name = s_GF_FORMAT_PKLE_YUV_YVYU;
        break;
    case GF_FORMAT_PKBE_YUV_YVYU:
        name = s_GF_FORMAT_PKBE_YUV_YVYU;
        break;
    case GF_FORMAT_PACK_YUV_YVYU:
        name = s_GF_FORMAT_PACK_YUV_YVYU;
        break;
    case GF_FORMAT_PKLE_YUV_V422:
        name = s_GF_FORMAT_PKLE_YUV_V422;
        break;
    case GF_FORMAT_PKBE_YUV_V422:
        name = s_GF_FORMAT_PKBE_YUV_V422;
        break;
    case GF_FORMAT_PACK_YUV_V422:
        name = s_GF_FORMAT_PACK_YUV_V422;
        break;
    default:
        name = s_unknownGfFormat;
        break;
    }
    return name;
}

const char *NG3D::glErrorName(int error)
{
    switch (error) {
    case GL_NO_ERROR:
        return s_noError;
    case GL_INVALID_ENUM:
        return s_invalidEnum;
    case GL_INVALID_VALUE:
        return s_invalidValue;
    case GL_INVALID_OPERATION:
        return s_invalidOperation;
    case GL_STACK_OVERFLOW:
        return s_stackOverflow;
    case GL_STACK_UNDERFLOW:
        return s_stackUnderflow;
    case GL_OUT_OF_MEMORY:
        return s_outOfMemory;
    default:
        return s_unknown;
    }
}
