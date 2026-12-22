#ifndef BLEND_H
#define BLEND_H

#include "gf.h"

#define blendAlpha(alpha, dstAlpha) ((alpha) + ((255 - (alpha)) / 255.0) * (dstAlpha))

#define blendColor(src, dst, alpha, dstAlpha, outAlpha)                                                  \
    (((float)(src) * (float)(alpha) / 255.0 + (dst) * ((255 - (alpha)) / 255.0) * ((float)(dstAlpha) / 255.0)) / \
     ((outAlpha) / 255.0))

void blendArgb1555(gf_surface_t dstSurface, gf_surface_t dstAlphaSurface, gf_surface_t srcSurface,
    gf_surface_t srcAlphaSurface, unsigned opacity, int dstX, int dstY, int srcX, int srcY, int w, int h)
    __asm__("FUN_0804e85c");
void blendBgra8888(gf_surface_t dstSurface, gf_surface_t srcSurface, unsigned opacity, int dstX, int dstY,
    int srcX, int srcY, int w, int h) __asm__("FUN_0804eb90");
void blendArgb8888(gf_surface_t dstSurface, gf_surface_t srcSurface, unsigned opacity, int dstX, int dstY,
    int srcX, int srcY, int w, int h) __asm__("FUN_0804ee58");
void blendRgba5551(gf_surface_t dstSurface, gf_surface_t dstAlphaSurface, gf_surface_t srcSurface,
    gf_surface_t srcAlphaSurface, unsigned opacity, int dstX, int dstY, int srcX, int srcY, int w, int h)
    __asm__("FUN_0804f120");
void blendArgb8888Alpha(gf_surface_t dstSurface, gf_surface_t dstAlphaSurface, gf_surface_t srcSurface,
    gf_surface_t srcAlphaSurface, unsigned opacity, int dstX, int dstY, int srcX, int srcY, int w, int h)
    __asm__("FUN_0804f444");

#endif
