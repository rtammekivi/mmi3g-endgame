/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN8CGAGLQnx11renderImageEP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColori=0x08d09450 _ZN8CGAGLQnx12renderShadowEP14CGImageFactoryP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColor=0x08d09d9c _ZNK7CGImage4dataERPhS1_iRi=0x08d0f258 */
#include "CGAGLQnx.h"
#include "CGShadowImages.h"

enum { ShadowRadius = 2, ShadowSamples = 25 };

void CGAGLQnx::renderShadow(CGImageFactory *factory, CGSurfaceQnx *surface, CGImage *image, const CScreenRect &area,
                            const CScreenPoint &origin, const CGSurfaceColor &color)
{
    if (!image)
        return;
    CGImage *shadow = image->shadow();
    if (!shadow) {
        int width = image->width();
        int height = image->height();
        unsigned char *pixels = 0;
        unsigned char *alpha = 0;
        int isOwned = 0;
        image->data(pixels, alpha, AlphaImage, isOwned);
        if (pixels)
            hbAssertFailed(1421, s_0982eb70);
        int shadowWidth = width + 2 * ShadowRadius;
        int shadowHeight = height + 2 * ShadowRadius;
        unsigned char *shadowPixels = new unsigned char[shadowWidth * shadowHeight];
        for (int y = -ShadowRadius; y < height + ShadowRadius; y++) {
            int top = ATLEASTZERO(y - ShadowRadius);
            int bottom = y + ShadowRadius < height ? y + ShadowRadius : height - 1;
            for (int x = -ShadowRadius; x < width + ShadowRadius; x++) {
                int left = ATLEASTZERO(x - ShadowRadius);
                int right = x + ShadowRadius < width ? x + ShadowRadius : width - 1;
                int sum = 0;
                for (int row = top; row <= bottom; row++) {
                    for (int column = left; column <= right; column++)
                        sum += alpha[column + row * width];
                }
                sum = color.alpha() * sum / (ShadowSamples * 255);
                shadowPixels[x + ShadowRadius + (y + ShadowRadius) * shadowWidth] = sum;
            }
        }
        if (isOwned)
            shadow = factory->createImage(shadowWidth, shadowHeight, AlphaImage, shadowPixels);
        image->setShadow(shadow);
        delete[] alpha;
        delete[] shadowPixels;
    }
    if (shadow) {
        CScreenPoint offset(-ShadowRadius, -ShadowRadius);
        CScreenRect shadowArea(area.origin() + offset, CScreenSize(area.size().width() + 2 * ShadowRadius,
                                                                   area.size().height() + 2 * ShadowRadius));
        renderImage(surface, shadow, shadowArea, origin, color, 1);
    }
}
