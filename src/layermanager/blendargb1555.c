#include <stddef.h>

#include "blend.h"

void blendArgb1555(gf_surface_t dstSurface, gf_surface_t dstAlphaSurface, gf_surface_t srcSurface,
                   gf_surface_t srcAlphaSurface, unsigned opacity, int dstX, int dstY, int srcX, int srcY, int w,
                   int h)
{
    gf_surface_info_t dstInfo[1];
    gf_surface_info_t srcInfo[1];
    gf_surface_info_t dstAlphaInfo[1];
    gf_surface_info_t srcAlphaInfo[1];
    int y;
    int x;
    unsigned short *dst;
    unsigned short *src;
    unsigned char *dstAlphas;
    short opaque = 0x8000;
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
        dst += dstInfo->stride / 2 * dstY;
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
                        unsigned char red;
                        unsigned char green;
                        unsigned char blue;
                        unsigned char dstRed;
                        unsigned char dstGreen;
                        unsigned char dstBlue;

                        outAlpha = dstAlphas[x - srcX + dstX] = blendAlpha(alpha, dstAlpha);
                        red = (src[x] >> 10) & 31;
                        green = (src[x] >> 5) & 31;
                        blue = src[x] & 31;
                        dstRed = (dst[x - srcX + dstX] >> 10) & 31;
                        dstGreen = (dst[x - srcX + dstX] >> 5) & 31;
                        dstBlue = dst[x - srcX + dstX] & 31;
                        dstRed = blendColor(red, dstRed, alpha, dstAlpha, outAlpha);
                        dstGreen = blendColor(green, dstGreen, alpha, dstAlpha, outAlpha);
                        dstBlue = blendColor(blue, dstBlue, alpha, dstAlpha, outAlpha);
                        dst[x - srcX + dstX] = (dstRed << 10) | (dstGreen << 5) | dstBlue | opaque;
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
