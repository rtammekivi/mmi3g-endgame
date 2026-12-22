#include <stddef.h>

#include "blend.h"

void blendArgb8888Alpha(gf_surface_t dstSurface, gf_surface_t dstAlphaSurface, gf_surface_t srcSurface,
                        gf_surface_t srcAlphaSurface, unsigned opacity, int dstX, int dstY, int srcX, int srcY, int w,
                        int h)
{
    gf_surface_info_t dstInfo[1];
    gf_surface_info_t srcInfo[1];
    gf_surface_info_t dstAlphaInfo[1];
    gf_surface_info_t srcAlphaInfo[1];
    int y;
    int x;
    unsigned char *dst;
    unsigned char *src;
    unsigned char *dstAlphas;
    unsigned char *srcAlphas;

    if (dstSurface == NULL || dstAlphaSurface == NULL || srcSurface == NULL || srcAlphaSurface == NULL)
        return;
    gf_surface_get_info(dstSurface, dstInfo);
    gf_surface_get_info(srcSurface, srcInfo);
    gf_surface_get_info(dstAlphaSurface, dstAlphaInfo);
    gf_surface_get_info(srcAlphaSurface, srcAlphaInfo);
    dst = dstInfo->vaddr;
    src = srcInfo->vaddr;
    dstAlphas = dstAlphaInfo->vaddr;
    srcAlphas = srcAlphaInfo->vaddr;
    if (dstY >= 0 && dstY < dstInfo->h) {
        dst += dstInfo->stride * dstY;
        dstAlphas += dstAlphaInfo->stride * dstY;
    }
    for (y = 0; y < srcInfo->h; y++) {
        if (y >= srcY && y < srcY + h && y + dstY >= 0 && y + dstY < dstInfo->h) {
            for (x = 0; x < srcInfo->w; x++) {
                if (x >= srcX && x < srcX + w) {
                    if (x - srcX + dstX >= 0 && x - srcX + dstX < dstInfo->w) {
                        unsigned char alpha = (float)srcAlphas[x] * (float)opacity / 255.0;
                        unsigned char dstAlpha = dstAlphas[x - srcX + dstX];
                        unsigned char outAlpha;
                        unsigned char blue;
                        unsigned char green;
                        unsigned char red;
                        unsigned char dstBlue;
                        unsigned char dstGreen;
                        unsigned char dstRed;

                        outAlpha = dstAlphas[x - srcX + dstX] = blendAlpha(alpha, dstAlpha);
                        blue = src[x * 4 + 3];
                        green = src[x * 4 + 2];
                        red = src[x * 4 + 1];
                        dstBlue = dst[(x - srcX + dstX) * 4 + 3];
                        dstGreen = dst[(x - srcX + dstX) * 4 + 2];
                        dstRed = dst[(x - srcX + dstX) * 4 + 1];
                        blue = blendColor(blue, dstBlue, alpha, dstAlpha, outAlpha);
                        green = blendColor(green, dstGreen, alpha, dstAlpha, outAlpha);
                        red = blendColor(red, dstRed, alpha, dstAlpha, outAlpha);
                        dst[(x - srcX + dstX) * 4 + 3] = blue;
                        dst[(x - srcX + dstX) * 4 + 2] = green;
                        dst[(x - srcX + dstX) * 4 + 1] = red;
                        dst[(x - srcX + dstX) * 4] = 255;
                    } else if (x - srcX + dstX >= dstInfo->w) {
                        break;
                    }
                }
            }
            dst += dstInfo->stride / 2;
            dstAlphas += dstAlphaInfo->stride;
        }
        src += srcInfo->stride / 2;
        srcAlphas += srcAlphaInfo->stride;
    }
}
