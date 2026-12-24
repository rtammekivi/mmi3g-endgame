/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x0807e79c */

typedef unsigned char UInt8;
typedef unsigned short UInt16;

enum ColorFormat { Rgb565, Rgb565A8, Rgb555, Rgb555A8, Rgb888, Argb8888, Argb4444, A8, Abgr8888, Bgr888, Bgr565, Rgba4444, Argb8888A8 };

void convertRgb565ToArgb8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_0925779c");
void convertRgb565A8ToArgb8888(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257820");
void convertRgb555ToArgb8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_092578a8");
void convertRgb555A8ToArgb8888(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257920");
void convertRgb565ToRgba4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_092579a0");
void convertRgb565A8ToRgba4444(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257a10");
void convertRgb555ToRgba4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257a88");
void convertRgb555A8ToRgba4444(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257af4");
void convertA8ToArgb8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257b6a");
void convertRgb565ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257ba8");
void convertRgb565A8ToAbgr8888(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257c34");
void convertRgb555ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257cc4");
void convertRgb555A8ToAbgr8888(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257d44");
void convertA8ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257dcc");
void convertRgba4444ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257e0c");
void convertArgb8888ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257e74");
void convertRgb888ToArgb8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257ebe");
void convertRgb888ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257f04");
void convertArgb8888ToRgb555A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09257f50");
void convertRgb888ToRgb555(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257fc0");
void convertBgr888ToRgb565(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_0925801c");
void convertRgb888ToRgb565(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09258088");
void convertRgb888ToBgr888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_092580f0");
void convertArgb8888ToArgb4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09258134");
void convertArgb8888ToRgba4444(int width, int height, const UInt8 *source, UInt8 *target, int padding) __asm__("FUN_09258188");
void extractAlpha(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_092581fc");
void fillAlpha(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_0925822a");
void convertRgb888ToArgb4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09258256");
void convertRgb888ToRgba4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_0925829e");
void splitArgb8888(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_092582ee");
void convertRgb565ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09258338");
void convertRgb565A8ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha, UInt8 *targetAlpha) __asm__("FUN_092583c4");
void convertRgb555ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09258464");
void convertRgb555A8ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, const UInt8 *alpha, UInt8 *targetAlpha) __asm__("FUN_092584e4");
void convertRgb888ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09258574");
void convertA8ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_092585be");
void allocate(int target, int count, UInt8 **colors, UInt8 **alphas) __asm__("FUN_092586bc");
void reportMissingConversion(int target, int source) __asm__("FUN_09258600");
void convertPixels(int target, int source, int width, int height, UInt8 **pixels, UInt8 **alpha, int *isOwned, int padding) __asm__("FUN_0925871c");

void convertPixels(int target, int source, int width, int height, UInt8 **pixels, UInt8 **alpha, int *isOwned, int padding)
{
    int count = width * height;
    if (target == source) {
        return;
    }
    UInt8 *colors = 0;
    UInt8 *alphas = 0;
    switch (target) {
    case Rgb565:
        switch (source) {
        case Rgb565:
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToRgb565(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Rgb565A8:
        switch (source) {
        case Rgb565A8:
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Rgb555:
        switch (source) {
        case Rgb555:
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToRgb555(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = 0;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Rgb555A8:
        switch (source) {
        case Rgb555A8:
            break;
        case Argb8888:
            allocate(target, count, &colors, &alphas);
            convertArgb8888ToRgb555A8(count, *pixels, colors, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Rgb888:
        switch (source) {
        case Rgb888:
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Argb8888:
        switch (source) {
        case Rgb565:
            allocate(target, count, &colors, &alphas);
            convertRgb565ToArgb8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb565A8:
            allocate(target, count, &colors, &alphas);
            convertRgb565A8ToArgb8888(count, *pixels, colors, *alpha);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = 0;
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb555:
            allocate(target, count, &colors, &alphas);
            convertRgb555ToArgb8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb555A8:
            allocate(target, count, &colors, &alphas);
            convertRgb555A8ToArgb8888(count, *pixels, colors, *alpha);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = 0;
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToArgb8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Argb4444:
            reportMissingConversion(target, source);
            break;
        case A8:
            allocate(target, count, &colors, &alphas);
            convertA8ToArgb8888(count, *alpha, colors);
            if (*isOwned == 1) {
                delete[] *alpha;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = 0;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Argb4444:
        switch (source) {
        case Rgb565:
            allocate(target, count, &colors, &alphas);
            convertRgb565ToRgba4444(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb565A8:
            allocate(target, count, &colors, &alphas);
            convertRgb565A8ToRgba4444(count, *pixels, colors, *alpha);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = 0;
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb555:
            allocate(target, count, &colors, &alphas);
            convertRgb555ToRgba4444(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb555A8:
            allocate(target, count, &colors, &alphas);
            convertRgb555A8ToRgba4444(count, *pixels, colors, *alpha);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = 0;
            *isOwned = 1;
            *pixels = colors;
            break;
        case Argb8888:
            allocate(target, count, &colors, &alphas);
            convertArgb8888ToArgb4444(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Argb4444:
            break;
        case A8:
            reportMissingConversion(target, source);
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToArgb4444(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case A8:
        switch (source) {
        case A8:
            break;
        case Argb8888:
            allocate(target, count, &colors, &alphas);
            extractAlpha(count, *pixels, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *pixels = 0;
            *isOwned = 1;
            *alpha = alphas;
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            fillAlpha(count, *pixels, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *pixels = 0;
            *isOwned = 1;
            *alpha = alphas;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Abgr8888:
        switch (source) {
        case Rgb565:
            allocate(target, count, &colors, &alphas);
            convertRgb565ToAbgr8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb565A8:
            allocate(target, count, &colors, &alphas);
            convertRgb565A8ToAbgr8888(count, *pixels, colors, *alpha);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = 0;
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb555:
            allocate(target, count, &colors, &alphas);
            convertRgb555ToAbgr8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb555A8:
            allocate(target, count, &colors, &alphas);
            convertRgb555A8ToAbgr8888(count, *pixels, colors, *alpha);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = 0;
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToAbgr8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Argb8888:
            allocate(target, count, &colors, &alphas);
            convertArgb8888ToAbgr8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Argb4444:
            allocate(target, count, &colors, &alphas);
            convertRgba4444ToAbgr8888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case A8:
            allocate(target, count, &colors, &alphas);
            convertA8ToAbgr8888(count, *alpha, colors);
            if (*isOwned == 1) {
                delete[] *alpha;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = 0;
            break;
        case Abgr8888:
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Bgr565:
        switch (source) {
        case Bgr565:
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertBgr888ToRgb565(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
                *pixels = 0;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Bgr888:
        switch (source) {
        case Bgr888:
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToBgr888(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
                *pixels = 0;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Rgba4444:
        switch (source) {
        case Argb8888:
            allocate(Argb8888, count, &colors, &alphas);
            convertArgb8888ToRgba4444(width, height, *pixels, colors, padding);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        case Rgb888:
            allocate(Argb8888, count, &colors, &alphas);
            convertRgb888ToRgba4444(count, *pixels, colors);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    case Argb8888A8:
        switch (source) {
        case Argb8888:
            allocate(target, count, &colors, &alphas);
            splitArgb8888(count, *pixels, colors, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *alpha = alphas;
            *pixels = colors;
            *isOwned = 1;
            break;
        case Rgb565:
            allocate(target, count, &colors, &alphas);
            convertRgb565ToArgb8888A8(count, *pixels, colors, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        case Rgb565A8:
            allocate(target, count, &colors, &alphas);
            convertRgb565A8ToArgb8888A8(count, *pixels, colors, *alpha, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *static_cast<UInt8 *volatile *>(alpha) = 0;
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        case Rgb555:
            allocate(target, count, &colors, &alphas);
            convertRgb555ToArgb8888A8(count, *pixels, colors, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        case Rgb555A8:
            allocate(target, count, &colors, &alphas);
            convertRgb555A8ToArgb8888A8(count, *pixels, colors, *alpha, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
                delete[] *alpha;
            }
            *static_cast<UInt8 *volatile *>(alpha) = 0;
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        case Rgb888:
            allocate(target, count, &colors, &alphas);
            convertRgb888ToArgb8888A8(count, *pixels, colors, alphas);
            if (*isOwned == 1) {
                delete[] *pixels;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        case A8:
            allocate(target, count, &colors, &alphas);
            convertA8ToArgb8888A8(count, *alpha, colors, alphas);
            if (*isOwned == 1) {
                delete[] *alpha;
            }
            *isOwned = 1;
            *pixels = colors;
            *alpha = alphas;
            break;
        default:
            reportMissingConversion(target, source);
            break;
        }
        break;
    }
}
