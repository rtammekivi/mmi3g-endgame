#include "fpga.h"

#define ONE 0x10000
#define COLOR_FLAT 0
#define COLOR_SMOOTH 1
#define COLOR_ARRAY 2
#define DEPTH(z) ((z) >> 15)
#define MUL(a, b) ((int)((long long)(b) * (a) >> 16))
#define PACK(r, g, b) \
    (((b) > 0xffff ? 0x1f : ((b) & 0xf800) >> 11) | ((g) > 0xffff ? 0x3e0 : ((g) & 0xf800) >> 6) | \
     ((r) > 0xffff ? 0xfc00 : ((r) & 0xf800) >> 1 | 0x8000))
#define EXPAND(value) ((value) * 0x843 & ~0x1f)
#define RED(pixel) EXPAND((pixel) >> 10 & 0x1f)
#define GREEN(pixel) EXPAND(((pixel) & 0x3e0) >> 5)
#define BLUE(pixel) EXPAND((pixel) & 0x1f)
#define FOG(color, fogColor) (MUL(fog, color) + MUL(fogColor, inverse))

void fpga_3d_span_flat_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span)
{
    unsigned short *dst = (unsigned short *)(y * rend->surface->stride + x * 2 + (int)rend->surface->vidptr);
    unsigned short pixel = PACK(span->red, span->green, span->blue);

    while (width--)
        *dst++ = pixel;
}

void fpga_3d_span_basic_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span)
{
    disp_surface_t *surface = rend->surface;
    unsigned short *dst = (unsigned short *)(y * surface->stride + x * 2 + (int)surface->vidptr);
    unsigned short *depth;
    int z, zStep;

    if (rend->smooth) {
        int red = span->red;
        int redStep = span->redStep;
        int green = span->green;
        int greenStep = span->greenStep;
        int blue = span->blue;
        int blueStep = span->blueStep;

        if (rend->depthTest) {
            z = span->z;
            zStep = span->zStep;
            depth = &rend->target->depth[y * surface->width + x];
            while (width--) {
                if ((unsigned)DEPTH(z) < *depth) {
                    *depth = DEPTH(z);
                    *dst = PACK(red, green, blue);
                }
                dst++;
                depth++;
                z += zStep;
                red += redStep;
                green += greenStep;
                blue += blueStep;
            }
        } else {
            while (width--) {
                *dst = PACK(red, green, blue);
                dst++;
                red += redStep;
                green += greenStep;
                blue += blueStep;
            }
        }
    } else {
        unsigned short pixel = PACK(span->red, span->green, span->blue);

        if (rend->depthTest) {
            z = span->z;
            zStep = span->zStep;
            depth = &rend->target->depth[y * surface->width + x];
            while (width--) {
                if ((unsigned)DEPTH(z) < *depth) {
                    *depth = DEPTH(z);
                    *dst = pixel;
                }
                dst++;
                depth++;
                z += zStep;
            }
        } else {
            while (width--)
                *dst++ = pixel;
        }
    }
}

void fpga_3d_span_aa_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span)
{
    disp_surface_t *surface = rend->surface;
    int z = span->z;
    int zStep = span->zStep;
    int red = span->red;
    int green = span->green;
    int blue = span->blue;
    int alpha = span->alpha;
    int r, g, b;
    int dstRed, dstGreen, dstBlue;
    const int *coverage = (const int *)span->coverage;
    int cover;
    int depthTest;
    unsigned short *depth;
    unsigned short *dst;

    depthTest = rend->depthTest;
    dst = (unsigned short *)(y * surface->stride + x * 2 + (int)surface->vidptr);
    cover = coverage ? *coverage++ : ONE;
    if (depthTest)
        depth = &rend->target->depth[y * surface->width + x];
    while (width--) {
        int factor = alpha;

        if (depthTest) {
            if ((unsigned)DEPTH(z) >= *depth)
                goto next;
            *depth = DEPTH(z);
        }
        {
            unsigned short pixel = *dst;
            int inverse;

            dstRed = RED(pixel);
            dstGreen = GREEN(pixel);
            dstBlue = BLUE(pixel);
            factor = MUL(cover, factor);
            inverse = ONE - factor;
            r = MUL(red, factor) + MUL(dstRed, inverse);
            if (r > ONE)
                r = ONE;
            g = MUL(green, factor) + MUL(dstGreen, inverse);
            if (g > ONE)
                g = ONE;
            b = MUL(blue, factor) + MUL(dstBlue, inverse);
            if (b > ONE)
                b = ONE;
            *dst = PACK(r, g, b);
        }
    next:
        dst++;
        depth++;
        z += zStep;
        if (coverage)
            cover = *coverage++;
    }
}

void fpga_3d_span_tex_fog_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span)
{
    disp_surface_t *surface = rend->surface;
    int z, zStep;
    int fog = span->fog;
    int fogStep = span->fogStep;
    int inverse;
    int fogRed = rend->fogRed;
    int fogGreen = rend->fogGreen;
    int fogBlue = rend->fogBlue;
    int fogged = rend->fog;
    int red = span->red;
    int redStep = span->redStep;
    int green = span->green;
    int greenStep = span->greenStep;
    int blue = span->blue;
    int blueStep = span->blueStep;
    const int *colors;
    int mode;
    unsigned short *dst;
    int smooth = rend->smooth;

    colors = (const int *)span->colors;
    dst = (unsigned short *)(y * surface->stride + x * 2 + (int)surface->vidptr);
    if (colors) {
        red = colors[0];
        green = colors[1];
        blue = colors[2];
        colors += 4;
        mode = COLOR_ARRAY;
    } else if (smooth) {
        mode = COLOR_SMOOTH;
    } else {
        mode = COLOR_FLAT;
    }
    if (rend->depthTest) {
        unsigned short *depth;

        z = span->z;
        zStep = span->zStep;
        depth = &rend->target->depth[y * surface->width + x];
        while (width--) {
            if ((unsigned)DEPTH(z) < *depth) {
                *depth = DEPTH(z);
                if (fogged) {
                    if (fog < 0) {
                        *dst = PACK(fogRed, fogGreen, fogBlue);
                    } else if (fog < ONE) {
                        inverse = ONE - fog;
                        *dst = PACK(FOG(red, fogRed), FOG(green, fogGreen), FOG(blue, fogBlue));
                    } else {
                        *dst = PACK(red, green, blue);
                    }
                } else {
                    *dst = PACK(red, green, blue);
                }
            }
            depth++;
            dst++;
            z += zStep;
            fog += fogStep;
            switch (mode) {
            case COLOR_ARRAY:
                red = colors[0];
                green = colors[1];
                blue = colors[2];
                colors += 4;
                break;
            case COLOR_SMOOTH:
                red += redStep;
                green += greenStep;
                blue += blueStep;
                break;
            }
        }
    } else {
        while (width--) {
            if (fogged) {
                if (fog <= 0) {
                    *dst = PACK(fogRed, fogGreen, fogBlue);
                } else if (fog < ONE) {
                    inverse = ONE - fog;
                    *dst = PACK(FOG(red, fogRed), FOG(green, fogGreen), FOG(blue, fogBlue));
                } else {
                    *dst = PACK(red, green, blue);
                }
            } else {
                *dst = PACK(red, green, blue);
            }
            dst++;
            fog += fogStep;
            switch (mode) {
            case COLOR_ARRAY:
                red = colors[0];
                green = colors[1];
                blue = colors[2];
                colors += 4;
                break;
            case COLOR_SMOOTH:
                red += redStep;
                green += greenStep;
                blue += blueStep;
                break;
            }
        }
    }
}
