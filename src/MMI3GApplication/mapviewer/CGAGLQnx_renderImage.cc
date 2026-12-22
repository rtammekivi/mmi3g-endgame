/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: atexit=0x0804bfac _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CGAGLQnx11renderImageEP12CGSurfaceQnxPK7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColori=0x08d09450 _ZN13CGGRImageList6renderEP8CGAGLQnxP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointSB_RK14CGSurfaceColorif=0x08d0ef00 _ZN8CGAGLQnx11renderImageEP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColori=0x08d09450 */
#include "CGAGLQnx.h"

extern "C" int atexit(void (*function)());


void destroyRotationCentre() __asm__("FUN_08d09442");

extern const CHBTraceInfo traceRenderImage __asm__("d_09d0c9e8");
extern CScreenPoint rotationCentre __asm__("d_09d0ca64");
extern char hasRotationCentre __asm__("d_09d0ca54");

void CGAGLQnx::renderImage(CGSurfaceQnx *surface, CGImage *image, const CScreenRect &area,
                           const CScreenPoint &origin, const CGSurfaceColor &color, int isBlended)
{
    CHBTrace trace(&traceRenderImage);
    if (!image)
        return;
    if (!hasRotationCentre) {
        rotationCentre.m_x = 0;
        rotationCentre.m_y = 0;
        hasRotationCentre = 1;
        atexit(destroyRotationCentre);
    }
    imageList.render(this, surface, image, area, origin, rotationCentre, color, isBlended, 0.0f);
}
