#include <stddef.h>

#include "blend.h"

void blendArgb8888(gf_surface_t dstSurface, gf_surface_t srcSurface, unsigned opacity, int dstX, int dstY, int srcX,
                   int srcY, int w, int h)
{
    gf_surface_info_t dstInfo[1];
    gf_surface_info_t srcInfo[1];
    int y;
    int x;
    unsigned char *dst;
    unsigned char *src;

    if (dstSurface == NULL || srcSurface == NULL)
        return;
    gf_surface_get_info(dstSurface, dstInfo);
    gf_surface_get_info(srcSurface, srcInfo);
    dst = dstInfo->vaddr;
    src = srcInfo->vaddr;
    if (dstY >= 0 && dstY < dstInfo->h)
        dst += dstInfo->stride * dstY;
    for (y = 0; y < srcInfo->h; y++) {
        if (y >= srcY && y < srcY + h && y + dstY >= 0 && y + dstY < dstInfo->h) {
            for (x = 0; x < srcInfo->w; x++) {
                if (x >= srcX && x < srcX + w) {
                    if (x - srcX + dstX >= 0 && x - srcX + dstX < dstInfo->w) {
                        unsigned char alpha = (float)src[x * 4] * (float)opacity / 255.0;
                        unsigned char dstAlpha = dst[(x - srcX + dstX) * 4];
                        unsigned char outAlpha = blendAlpha(alpha, dstAlpha);
                        unsigned char blue = src[x * 4 + 3];
                        unsigned char green = src[x * 4 + 2];
                        unsigned char red = src[x * 4 + 1];
                        unsigned char dstBlue = dst[(x - srcX + dstX) * 4 + 3];
                        unsigned char dstGreen = dst[(x - srcX + dstX) * 4 + 2];
                        unsigned char dstRed = dst[(x - srcX + dstX) * 4 + 1];

                        blue = blendColor(blue, dstBlue, alpha, dstAlpha, outAlpha);
                        green = blendColor(green, dstGreen, alpha, dstAlpha, outAlpha);
                        red = blendColor(red, dstRed, alpha, dstAlpha, outAlpha);
                        dst[(x - srcX + dstX) * 4 + 3] = blue;
                        dst[(x - srcX + dstX) * 4 + 2] = green;
                        dst[(x - srcX + dstX) * 4 + 1] = red;
                        dst[(x - srcX + dstX) * 4] = outAlpha;
                    } else if (x - srcX + dstX >= dstInfo->w) {
                        break;
                    }
                }
            }
            dst += dstInfo->stride;
        }
        src += srcInfo->stride;
    }
}
