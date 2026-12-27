/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: fprintf=0x0804a7f0 _ZTV19CGMapStyleColorLine=0x099f05c8 _ZTV19CGMapStyleAlphaLine=0x099f05d8 _Z10copyAlphasRK15CGMapStyleImagePh=0x08d1eb7c _Z10copyPixelsRK15CGMapStyleImageiPPhS3_=0x08d1ee90 _Z10copyRgb888RK15CGMapStyleImagePPhii=0x08d1e364 _Z12copyColors16RK15CGMapStyleImagePh=0x08d1eab0 _Z12copyColors24RK15CGMapStyleImagePh=0x08d1ec64 _Z12copyColors32RK15CGMapStyleImagePh=0x08d1ed44 _Z18createImageTextureRK15CGMapStyleImageiPPhi=0x08d1e94c _Z18insertImageTextureRK15CGMapStyleImageiPhiijji=0x08d1e9c0 _ZN19CGMapStyleAlphaLineD1Ev=0x092449cc _ZN19CGMapStyleColorLineD1Ev=0x09244980 _ZN19CGMapStyleImageLineC2Ev=0x09244838 _ZN21CGMapStyleImageReaderC1ERK15CGMapStyleImageiiiiii=0x092446ec _ZN21CGMapStyleImageReaderD1Ev=0x092445f8 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGMapStyleImagePixels.h"
#define CHBSTRING_CAPACITY_CTOR
#include "CHBString.h"

struct HBFile;

extern HBFile hbStderr[] __asm__("d_09a61720");
extern const unsigned char fiveBitLevels[] __asm__("d_099f6b5c");
extern const char s_09831e40[] __asm__("s_09831e40");
extern const char s_09831e7c[] __asm__("s_09831e7c");
extern const char s_09831e94[] __asm__("s_09831e94");
extern const char s_09831eb4[] __asm__("s_09831eb4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbAssertMessage(int line, const char *file, const char *message) __asm__("FUN_0807eea8");
extern "C" int fprintf(HBFile *file, const char *format, ...);

void copyRgb888(const CGMapStyleImage &image, unsigned char **pixels, int format, int padding)
{
    int offset = 0;
    if (!*pixels)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleColorLine colors;
    colors.resize(image.width(), 0);
    while (reader.read(&colors, 0, 0)) {
        const unsigned *color = colors.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            switch (format) {
            case 1:
                (*pixels)[offset + 2] = fiveBitLevels[*color & 0x1f];
                (*pixels)[offset + 1] = fiveBitLevels[(int)(*color & 0x7e0) >> 5];
                (*pixels)[offset] = fiveBitLevels[(int)(*color & 0xf800) >> 11];
                offset += 3;
                break;
            case 2:
            case 3:
            case 4:
                (*pixels)[offset + 2] = fiveBitLevels[*color & 0x1f];
                (*pixels)[offset + 1] = fiveBitLevels[(int)(*color & 0x3e0) >> 5];
                (*pixels)[offset] = fiveBitLevels[*color >> 10 & 0x1f];
                offset += 3;
                break;
            case 5:
            case 6:
            case 7:
                (*pixels)[offset + 2] = *color;
                (*pixels)[offset + 1] = *color >> 8;
                (*pixels)[offset] = *color >> 16;
                offset += 3;
                break;
            }
        }
        offset += padding;
    }
}

void copyRgba8888(const CGMapStyleImage &image, unsigned char **pixels, int format, int padding)
{
    unsigned char *out = *pixels;
    if (!out)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleColorLine colors;
    CGMapStyleAlphaLine alphas;
    int opacity = 0;
    colors.resize(image.width(), 0);
    alphas.resize(image.width(), 0);
    while (reader.read(&colors, &alphas, -1)) {
        const unsigned *color = colors.data();
        const unsigned *alpha = alphas.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            switch (format) {
            case 1:
            case 12:
                if (alpha && image.hasAlpha() == 1) {
                    if (!(*alpha >> 31))
                        opacity = (unsigned char)*alpha;
                } else {
                    opacity = 255;
                }
                *out++ = fiveBitLevels[*color & 0x1f];
                *out++ = fiveBitLevels[(int)(*color & 0x7e0) >> 5];
                *out++ = fiveBitLevels[(int)(*color & 0xf800) >> 11];
                *out++ = opacity;
                break;
            case 2:
            case 3:
            case 4:
                if (alpha && image.hasAlpha() == 1) {
                    if (!(*alpha >> 31))
                        opacity = (unsigned char)*alpha;
                } else {
                    opacity = 255;
                }
                *out++ = fiveBitLevels[*color & 0x1f];
                *out++ = fiveBitLevels[(int)(*color & 0x3e0) >> 5];
                *out++ = fiveBitLevels[*color >> 10 & 0x1f];
                *out++ = opacity;
                break;
            case 5:
            case 6:
            case 7:
                if (alpha && image.hasAlpha() == 1) {
                    if (!(*alpha >> 31))
                        opacity = (unsigned char)*alpha;
                } else {
                    opacity = 255;
                }
                out[2] = *color;
                out[1] = *color >> 8;
                out[0] = *color >> 16;
                out += 3;
                *out++ = opacity;
                break;
            }
            color++;
            if (alpha)
                alpha++;
        }
        out += padding;
    }
}

void copyRgba4444(const CGMapStyleImage &image, unsigned char **pixels, int format, int padding)
{
    unsigned char *out = *pixels;
    if (!out)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleColorLine colors;
    CGMapStyleAlphaLine alphas;
    colors.resize(image.width(), 0);
    alphas.resize(image.width(), 0);
    while (reader.read(&colors, &alphas, -1)) {
        const unsigned *color = colors.data();
        const unsigned *alpha = alphas.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            switch (format) {
            case 1: {
                int opacity = 0;
                if (alpha && image.hasAlpha() == 1) {
                    if (!(*alpha >> 31))
                        opacity = (unsigned char)*alpha >> 4;
                } else {
                    opacity = 15;
                }
                if (opacity) {
                    out[1] = (int)(*color & 0xf000) >> 8 | (int)(*color & 0x780) >> 7;
                    int low = (unsigned char)(*color >> 1 << 4);
                    low |= opacity;
                    out[0] = low;
                } else {
                    out[0] &= 240;
                }
                out += 2;
                break;
            }
            case 2:
            case 3:
            case 4: {
                int opacity = 0;
                if (alpha && image.hasAlpha() == 1) {
                    if (!(*alpha >> 31))
                        opacity = (unsigned char)*alpha >> 4;
                } else {
                    opacity = 15;
                }
                if (opacity) {
                    out[1] = (int)(*color & 0x7800) >> 7 | (int)(*color & 0x3c0) >> 6;
                    int low = (unsigned char)(*color >> 1 << 4);
                    low |= opacity;
                    out[0] = low;
                } else {
                    out[0] &= 240;
                }
                out += 2;
                break;
            }
            case 5:
            case 6:
            case 7: {
                int opacity = 0;
                if (alpha && image.hasAlpha() == 1) {
                    if (!(*alpha >> 31))
                        opacity = (unsigned char)*alpha >> 4;
                } else {
                    opacity = 15;
                }
                if (opacity) {
                    out[1] = (int)(*color & 0xf00000) >> 16 | (int)(*color & 0xf000) >> 12;
                    out[0] = (*color & 240) | opacity;
                } else {
                    out[0] &= 240;
                }
                out += 2;
                break;
            }
            }
            color++;
            if (alpha)
                alpha++;
        }
        out += padding;
    }
}

void createImageTexture(const CGMapStyleImage &image, int target, unsigned char **pixels, int format)
{
    switch (target) {
    case 8:
        copyRgba4444(image, pixels, format, (image.width() & 1) * 2);
        break;
    case 0:
        copyRgb888(image, pixels, format, 0);
        break;
    case 1:
        copyRgba8888(image, pixels, format, 0);
        break;
    default:
        fprintf(hbStderr, s_09831e40);
        break;
    }
}

void insertImageTexture(const CGMapStyleImage &image, int target, unsigned char *pixels, int x, int y,
                        unsigned stride, unsigned height, int format)
{
    if (int isOutside = x < 0 || y < 0)
        hbAssertFailed(232, s_09831e7c);
    if (pixels && x + image.size().m_width <= stride && y + image.size().m_height <= height) {
        if (target == 1) {
            pixels += (y * stride + x) * 4;
            copyRgba8888(image, &pixels, format, (stride - image.width()) * 4);
        } else if (target == 8) {
            pixels += (y * stride + x) * 2;
            copyRgba4444(image, &pixels, format, (stride - image.width() + (image.width() & 1)) * 2);
        } else {
            hbAssertFailed(252, s_09831e7c);
        }
    } else {
        hbAssertFailed(257, s_09831e7c);
    }
}

void copyColors16(const CGMapStyleImage &image, unsigned char *pixels)
{
    if (!pixels)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleColorLine colors;
    colors.resize(image.width(), 0);
    while (reader.read(&colors, 0, 0)) {
        const unsigned *color = colors.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            *pixels++ = *color;
            *pixels++ = (int)(*color & 0xff00) >> 8;
            color++;
        }
    }
}

void copyAlphas(const CGMapStyleImage &image, unsigned char *alphas)
{
    if (!alphas)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleAlphaLine line;
    line.resize(image.width(), 0);
    while (reader.read(0, &line, -1)) {
        const unsigned *alpha = line.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            if (*alpha >> 31)
                *alphas = 0;
            else
                *alphas = *alpha;
            alphas++;
            alpha++;
        }
    }
}

void copyColors24(const CGMapStyleImage &image, unsigned char *pixels)
{
    if (!pixels)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleColorLine colors;
    colors.resize(image.width(), 0);
    while (reader.read(&colors, 0, 0)) {
        const unsigned *color = colors.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            *pixels++ = *color;
            *pixels++ = (int)(*color & 0xff00) >> 8;
            *pixels++ = (int)(*color & 0xff0000) >> 16;
            color++;
        }
    }
}

void copyColors32(const CGMapStyleImage &image, unsigned char *pixels)
{
    if (!pixels)
        return;
    CGMapStyleImageReader reader(image, 0, 0, 0, image.height(), 1, 1);
    CGMapStyleColorLine colors;
    CGMapStyleAlphaLine alphas;
    colors.resize(image.width(), 0);
    alphas.resize(image.width(), 0);
    while (reader.read(&colors, &alphas, -1)) {
        const unsigned *color = colors.data();
        const unsigned *alpha = alphas.data();
        for (int i = image.width() - 1; i >= 0; i--) {
            pixels[0] = *color;
            pixels[1] = (int)(*color & 0xff00) >> 8;
            pixels[2] = (int)(*color & 0xff0000) >> 16;
            if (*alpha >> 31 || !image.hasAlpha())
                pixels[3] = 0;
            else
                pixels[3] = *alpha;
            pixels += 4;
            color++;
            alpha++;
        }
    }
}

void copyPixels(const CGMapStyleImage &image, int format, unsigned char **pixels, unsigned char **alphas)
{
    switch (format) {
    case 5:
        if (*pixels)
            copyColors24(image, *pixels);
        break;
    case 6:
    case 7:
        if (*pixels)
            copyColors32(image, *pixels);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
        if (!image.hasAlpha()) {
            if (*pixels)
                copyColors16(image, *pixels);
        } else {
            if (*pixels && *alphas) {
                copyColors16(image, *pixels);
                copyAlphas(image, *alphas);
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        fprintf(hbStderr, s_09831e94);
        break;
    default: {
        CHBString message(256u);
        message.format(s_09831eb4);
        hbAssertMessage(485, s_09831e7c, message.c_str());
        break;
    }
    }
}
