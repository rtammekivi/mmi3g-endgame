#include "fpga.h"

#define GL_ZERO 0
#define GL_ONE 1
#define GL_NEVER 0x200
#define GL_LESS 0x201
#define GL_EQUAL 0x202
#define GL_LEQUAL 0x203
#define GL_GREATER 0x204
#define GL_NOTEQUAL 0x205
#define GL_GEQUAL 0x206
#define GL_ALWAYS 0x207
#define GL_SRC_COLOR 0x300
#define GL_ONE_MINUS_SRC_COLOR 0x301
#define GL_SRC_ALPHA 0x302
#define GL_ONE_MINUS_SRC_ALPHA 0x303
#define GL_DST_ALPHA 0x304
#define GL_ONE_MINUS_DST_ALPHA 0x305
#define GL_DST_COLOR 0x306
#define GL_ONE_MINUS_DST_COLOR 0x307
#define GL_SRC_ALPHA_SATURATE 0x308
#define GL_CLEAR 0x1500
#define GL_AND 0x1501
#define GL_AND_REVERSE 0x1502
#define GL_COPY 0x1503
#define GL_AND_INVERTED 0x1504
#define GL_XOR 0x1506
#define GL_OR 0x1507
#define GL_NOR 0x1508
#define GL_EQUIV 0x1509
#define GL_INVERT 0x150a
#define GL_OR_REVERSE 0x150b
#define GL_COPY_INVERTED 0x150c
#define GL_OR_INVERTED 0x150d
#define GL_NAND 0x150e
#define GL_SET 0x150f
#define GL_REPLACE 0x1e01
#define GL_INCR 0x1e02
#define GL_DECR 0x1e03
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

void fpga_3d_span_complex_x555(rend_ctx_t *rend, int x, int y, int width, span_t *span)
{
    disp_surface_t *surface = rend->surface;
    int smooth = rend->smooth;
    unsigned alphaFunc = rend->alphaFunc;
    unsigned blendSrc = rend->blendSrc;
    unsigned blendDst = rend->blendDst;
    int alphaRef = rend->alphaRef;
    int srcRed, srcGreen, srcBlue;
    int factor;
    int dstRed, dstGreen, dstBlue, dstAlpha;
    int factorRed, factorGreen, factorBlue;
    unsigned short *depth;
    unsigned short *stencil;
    int depthValue;
    int depthPass;
    int stencilPass;
    int depthWrite = rend->depthWrite;
    unsigned depthFunc;
    unsigned stencilFunc;
    unsigned stencilRef;
    unsigned stencilMask;
    int stencilMasked;
    unsigned stencilFail;
    unsigned stencilZFail;
    unsigned stencilZPass;
    int stencilTest = rend->stencilTest;
    int depthTest = rend->depthTest;
    int alphaTest = rend->alphaTest;
    int blend = rend->blend;
    int logicOp;
    int readPixel;
    unsigned logicOpMode;
    int constant;
    int z = span->z;
    int zStep = span->zStep;
    int red = span->red;
    int redStep = span->redStep;
    int green = span->green;
    int greenStep = span->greenStep;
    int blue = span->blue;
    int blueStep = span->blueStep;
    int alpha = span->alpha;
    int alphaStep = span->alphaStep;
    int fog = span->fog;
    int fogStep = span->fogStep;
    int fogged = rend->fog;
    int r, g, b, a;
    int fogRed = rend->fogRed;
    int fogGreen = rend->fogGreen;
    int fogBlue = rend->fogBlue;
    int colorMasked = rend->colorMasked;
    unsigned colorMask = rend->colorMask;
    int mode;
    const int *colors = (const int *)span->colors;
    const int *coverage = (const int *)span->coverage;
    int cover;
    int smoothLines = rend->smoothLines;
    unsigned short *dst;
    unsigned short pixel;
    unsigned short old;

    dst = (unsigned short *)(y * surface->stride + x * 2 + (int)surface->vidptr);
    if (smoothLines && coverage) {
        cover = *coverage++;
    } else {
        smoothLines = 0;
        cover = ONE;
    }
    if (colors) {
        red = colors[0];
        green = colors[1];
        blue = colors[2];
        alpha = colors[3];
        colors += 4;
        mode = COLOR_ARRAY;
        constant = 0;
    } else if (smooth) {
        mode = COLOR_SMOOTH;
        constant = 0;
    } else {
        mode = COLOR_FLAT;
        constant = 1;
    }
    if (!blend) {
        if (!smooth)
            pixel = PACK(span->red, span->green, span->blue);
    }
    if (fogged)
        constant = 0;
    logicOp = 0;
    if (rend->logicOp) {
        logicOpMode = rend->logicOpMode;
        logicOp = 1;
        switch (logicOpMode) {
        case GL_COPY:
            logicOp = 0;
            break;
        case GL_CLEAR:
            pixel = 0x8000;
            logicOp = 0;
            blend = 0;
            constant = 1;
            break;
        case GL_SET:
            pixel = 0xffff;
            logicOp = 0;
            constant = 1;
            break;
        }
        if (logicOpMode == GL_COPY_INVERTED)
            readPixel = 0;
        else
            readPixel = 1;
    }
    if (depthTest) {
        depthFunc = rend->depthFunc;
        depth = &rend->target->depth[y * surface->width + x];
    } else {
        depthPass = 1;
    }
    if (stencilTest) {
        stencilFunc = rend->stencilFunc;
        stencil = &rend->target->stencil[y * surface->width + x];
        stencilRef = rend->stencilRef;
        stencilMask = rend->stencilMask;
        stencilMasked = stencilRef & stencilMask;
        stencilFail = rend->stencilFail;
        stencilZFail = rend->stencilZFail;
        stencilZPass = rend->stencilZPass;
    } else {
        stencilPass = 1;
    }
    while (width--) {
        if (fogged) {
            if (fog <= 0) {
                r = fogRed;
                g = fogGreen;
                b = fogBlue;
            } else if (fog < ONE) {
                int inverse = ONE - fog;

                r = FOG(red, fogRed);
                g = FOG(green, fogGreen);
                b = FOG(blue, fogBlue);
            } else {
                r = red;
                g = green;
                b = blue;
            }
        } else {
            r = red;
            g = green;
            b = blue;
        }
        a = alpha;
        if (alphaTest) {
            switch (alphaFunc) {
            case GL_NEVER:
                goto next;
            case GL_LESS:
                if (alpha < alphaRef)
                    break;
                goto next;
            case GL_EQUAL:
                if (alpha == alphaRef)
                    break;
                goto next;
            case GL_LEQUAL:
                if (alpha <= alphaRef)
                    break;
                goto next;
            case GL_GREATER:
                if (alpha > alphaRef)
                    break;
                goto next;
            case GL_NOTEQUAL:
                if (alpha != alphaRef)
                    break;
                goto next;
            case GL_GEQUAL:
                if (alpha >= alphaRef)
                    break;
                goto next;
            }
        }
        if (depthTest) {
            switch (depthFunc) {
            case GL_NEVER:
                depthPass = 0;
                break;
            case GL_LESS:
                depthValue = DEPTH(z);
                if ((unsigned)depthValue >= *depth)
                    depthPass = 0;
                else
                    depthPass = 1;
                break;
            case GL_EQUAL:
                depthValue = DEPTH(z);
                if ((unsigned)depthValue == *depth) {
                    depthPass = 1;
                    break;
                }
                depthPass = 0;
                break;
            case GL_NOTEQUAL:
                depthValue = DEPTH(z);
                if ((unsigned)depthValue != *depth)
                    depthPass = 1;
                else
                    depthPass = 0;
                break;
            case GL_LEQUAL:
                depthValue = DEPTH(z);
                if ((unsigned)depthValue <= *depth)
                    depthPass = 1;
                else
                    depthPass = 0;
                break;
            case GL_GREATER:
                depthValue = DEPTH(z);
                if ((unsigned)depthValue > *depth) {
                    depthPass = 1;
                    break;
                }
                depthPass = 0;
                break;
            case GL_ALWAYS:
                depthValue = DEPTH(z);
                depthPass = 1;
                break;
            case GL_GEQUAL:
                depthValue = DEPTH(z);
                if ((unsigned)depthValue >= *depth) {
                    depthPass = 1;
                    break;
                }
                depthPass = 0;
                break;
            }
            if (depthPass) {
                if (depthWrite)
                    *depth = depthValue;
            }
            if (!stencilTest && !depthPass)
                goto next;
        }
        if (stencilTest) {
            unsigned operation;

            switch (stencilFunc) {
            case GL_NOTEQUAL:
                if ((unsigned)stencilMasked != (*stencil & stencilMask))
                    stencilPass = 1;
                else
                    stencilPass = 0;
                break;
            case GL_LEQUAL:
                stencilPass = 1;
                if ((unsigned)stencilMasked > (*stencil & stencilMask))
                    stencilPass = 0;
                break;
            case GL_LESS:
                if ((unsigned)stencilMasked < (*stencil & stencilMask))
                    stencilPass = 1;
                else
                    stencilPass = 0;
                break;
            case GL_GEQUAL:
                if ((unsigned)stencilMasked >= (*stencil & stencilMask))
                    stencilPass = 1;
                else
                    stencilPass = 0;
                break;
            case GL_ALWAYS:
                stencilPass = 1;
                break;
            case GL_NEVER:
                stencilPass = 0;
                break;
            case GL_GREATER:
                if ((unsigned)stencilMasked > (*stencil & stencilMask))
                    stencilPass = 1;
                else
                    stencilPass = 0;
                break;
            case GL_EQUAL:
                if ((unsigned)stencilMasked == (*stencil & stencilMask)) {
                    stencilPass = 1;
                    break;
                }
                stencilPass = 0;
                break;
            }
            if (stencilPass) {
                if (depthPass)
                    operation = stencilZPass;
                else
                    operation = stencilZFail;
            } else
                operation = stencilFail;
            switch (operation) {
            case GL_ZERO:
                *stencil = 0;
                break;
            case GL_REPLACE:
                *stencil = stencilRef;
                break;
            case GL_INCR:
                *stencil = *stencil + 1;
                break;
            case GL_DECR:
                *stencil = *stencil - 1;
                break;
            case GL_INVERT:
                *stencil = ~*stencil;
                break;
            }
            stencil++;
            if (!(stencilPass & depthPass))
                goto next;
        }
        if (blend) {
            int outRed, outGreen, outBlue;

            old = *dst;
            dstRed = RED(old);
            dstGreen = GREEN(old);
            dstBlue = BLUE(old);
            dstAlpha = ONE;
            if (cover != ONE)
                a = MUL(cover, alpha);
            switch (blendSrc) {
            case GL_ZERO:
                srcRed = srcGreen = srcBlue = 0;
                break;
            case GL_SRC_ALPHA:
                srcBlue = srcRed = srcGreen = a;
                break;
            case GL_SRC_ALPHA_SATURATE:
                srcGreen = srcBlue = srcRed = a < ONE - dstAlpha ? a : ONE - dstAlpha;
                break;
            case GL_SRC_COLOR:
                srcRed = r;
                srcGreen = g;
                srcBlue = b;
                break;
            case GL_DST_ALPHA:
                factor = dstAlpha;
                srcRed = factor;
                srcBlue = srcRed;
                srcGreen = srcRed;
                break;
            case GL_DST_COLOR:
                srcRed = dstRed;
                srcGreen = dstGreen;
                srcBlue = dstBlue;
                break;
            case GL_ONE_MINUS_SRC_ALPHA:
                factor = ONE - a;
                srcRed = factor;
                srcBlue = srcRed;
                srcGreen = srcRed;
                break;
            default:
                srcRed = srcGreen = srcBlue = ONE;
                break;
            case GL_ONE_MINUS_DST_ALPHA:
                srcGreen = srcRed = srcBlue = ONE - dstAlpha;
                break;
            case GL_ONE_MINUS_DST_COLOR:
                srcRed = ONE - dstRed;
                srcGreen = ONE - dstGreen;
                srcBlue = ONE - dstBlue;
                break;
            case GL_ONE_MINUS_SRC_COLOR:
                srcRed = ONE - r;
                srcGreen = ONE - g;
                srcBlue = ONE - b;
                break;
            }
            switch (blendDst) {
            case GL_ZERO:
                factorRed = factorGreen = factorBlue = 0;
                break;
            case GL_SRC_COLOR:
                factorRed = r;
                factorGreen = g;
                factorBlue = b;
                break;
            default:
                factorBlue = factorRed = factorGreen = ONE;
                break;
            case GL_ONE_MINUS_SRC_COLOR:
                factorRed = ONE - r;
                factorGreen = ONE - g;
                factorBlue = ONE - b;
                break;
            case GL_SRC_ALPHA:
                factorBlue = factorRed = factorGreen = a;
                break;
            case GL_ONE_MINUS_SRC_ALPHA:
                factorBlue = factorRed = factorGreen = ONE - a;
                break;
            case GL_DST_ALPHA:
                factorBlue = factorRed = factorGreen = dstAlpha;
                break;
            case GL_ONE_MINUS_DST_ALPHA:
                factorRed = ONE - dstAlpha;
                factorGreen = ONE - dstAlpha;
                factorBlue = ONE - dstAlpha;
                break;
            case GL_DST_COLOR:
                factorRed = dstRed;
                factorGreen = dstGreen;
                factorBlue = dstBlue;
                break;
            case GL_ONE_MINUS_DST_COLOR:
                factorRed = ONE - dstRed;
                factorGreen = ONE - dstGreen;
                factorBlue = ONE - dstBlue;
                break;
            case GL_SRC_ALPHA_SATURATE:
                factor = a < ONE - dstAlpha ? a : ONE - dstAlpha;
                factorRed = factor;
                factorGreen = factor;
                factorBlue = factor;
                break;
            }
            outRed = MUL(r, srcRed) + MUL(dstRed, factorRed);
            if (outRed > ONE)
                outRed = ONE;
            outGreen = MUL(g, srcGreen) + MUL(dstGreen, factorGreen);
            if (outGreen > ONE)
                outGreen = ONE;
            outBlue = MUL(b, srcBlue) + MUL(dstBlue, factorBlue);
            if (outBlue > ONE)
                outBlue = ONE;
            if (colorMasked) {
                if (colorMask) {
                    unsigned value = PACK(outRed, outGreen, outBlue);


                    *dst = value & colorMask | old & ~colorMask;
                }
            } else {
                *dst = PACK(outRed, outGreen, outBlue);
            }
        } else if (logicOp) {
            if (colorMasked) {
                old = *dst;
                if (!constant)
                    pixel = PACK(r, g, b);
                switch (logicOpMode) {
                case GL_AND:
                    *dst = pixel & old & colorMask | old & ~colorMask;
                    break;
                case GL_AND_REVERSE:
                    *dst = pixel & ~old & colorMask | old & ~colorMask;
                    break;
                case GL_AND_INVERTED:
                    *dst = ~pixel & old & colorMask | old & ~colorMask;
                    break;
                case GL_XOR:
                    *dst = pixel ^ old & colorMask | old & ~colorMask;
                    break;
                case GL_INVERT:
                    *dst = ~old & colorMask | old & ~colorMask;
                    break;
                case GL_EQUIV:
                    *dst = ~(pixel ^ old) & colorMask | old & ~colorMask;
                    break;
                case GL_OR:
                    *dst = pixel | old & colorMask | old & ~colorMask;
                    break;
                case GL_NOR:
                    *dst = ~(pixel | old) & colorMask | old & ~colorMask;
                    break;
                case GL_OR_REVERSE:
                    *dst = pixel | ~old & colorMask | old & ~colorMask;
                    break;
                case GL_NAND:
                    *dst = ~(pixel & old) & colorMask | old & ~colorMask;
                    break;
                case GL_COPY_INVERTED:
                    *dst = ~pixel & colorMask | old & ~colorMask;
                    break;
                case GL_OR_INVERTED:
                    *dst = ~pixel | old & colorMask | old & ~colorMask;
                    break;
                }
            } else {
                if (readPixel)
                    old = *dst;
                if (!constant)
                    pixel = PACK(r, g, b);
                switch (logicOpMode) {
                case GL_OR:
                    *dst = pixel | old;
                    break;
                case GL_AND_REVERSE:
                    *dst = pixel & ~old;
                    break;
                case GL_XOR:
                    *dst = pixel ^ old;
                    break;
                case GL_NOR:
                    *dst = ~(pixel | old);
                    break;
                case GL_EQUIV:
                    *dst = ~(pixel ^ old);
                    break;
                case GL_INVERT:
                    *dst = ~old;
                    break;
                case GL_OR_INVERTED:
                    *dst = ~pixel | old;
                    break;
                case GL_COPY_INVERTED:
                    *dst = ~pixel;
                    break;
                case GL_OR_REVERSE:
                    *dst = pixel | ~old;
                    break;
                case GL_NAND:
                    *dst = ~(pixel & old);
                    break;
                case GL_AND:
                    *dst = pixel & old;
                    break;
                case GL_AND_INVERTED:
                    *dst = ~pixel & old;
                    break;
                }
            }
        } else if (colorMasked) {
            if (!colorMask)
                goto next;
            old = *dst;
            if (constant) {
                *dst = pixel & colorMask | old & ~colorMask;
            } else {
                unsigned value = PACK(r, g, b);

                *dst = value & colorMask | old & ~colorMask;
            }
        } else {
            if (constant)
                *dst = pixel;
            else
                *dst = PACK(r, g, b);
        }
    next:
        dst++;
        switch (mode) {
        case COLOR_ARRAY:
            red = colors[0];
            green = colors[1];
            blue = colors[2];
            alpha = colors[3];
            colors += 4;
            break;
        case COLOR_SMOOTH:
            red += redStep;
            green += greenStep;
            blue += blueStep;
            alpha += alphaStep;
            break;
        }
        fog += fogStep;
        depth++;
        z += zStep;
        if (smoothLines) {
            cover = *coverage;
            coverage++;
        }
    }
}
