/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 __get_errno_ptr=0x0804acc0 eglGetError=0x0804b644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 _ZN13CGGRImageList6renderEP8CGAGLQnxP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointSB_RK14CGSurfaceColorif=0x08d0ef00 _ZN13CGGRImageList7releaseEP7CGImage=0x08d0eeb4 _ZN11CScreenRectC1ERKS_=0x08121ba0 */
#include "CGGRImage.h"
#include "CGAGLQnx.h"

extern const CHBTraceInfo traceRender __asm__("d_09d0cb2c");

void CGGRImageList::release(CGImage *image)
{
    if (image) {
        CGMutexLock lock(&imageMutex);
        if (image->isLoaded())
            image->release();
    }
}

void CGGRImageList::render(CGAGLQnx *graphics, CGSurfaceQnx *surface, CGImage *image, const CScreenRect &area,
                           const CScreenPoint &origin, const CScreenPoint &centre, const CGSurfaceColor &color,
                           int isBlended, float rotation)
{
    CHBTrace trace(&traceRender);
    if (image) {
        CScreenRect target(area);
        if (!target.m_size.m_width) {
            target.m_size.m_width = image->width();
            target.normalize();
        }
        if (!target.m_size.m_height) {
            target.m_size.m_height = image->height();
            target.normalize();
        }
        if (target.m_size.m_width && target.m_size.m_height) {
            CGMutexLock lock(&imageMutex);
            load(image, graphics, surface);
            image->render(graphics, surface, target, origin, centre, color, isBlended, rotation);
        }
    }
}
