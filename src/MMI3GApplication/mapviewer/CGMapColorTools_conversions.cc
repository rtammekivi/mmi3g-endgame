/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

typedef unsigned char UInt8;
typedef unsigned short UInt16;

extern const UInt8 channel8To6[] __asm__("d_099f691c");
extern const UInt8 channel8To5[] __asm__("d_099f6a1c");
extern const UInt8 channel6To8[] __asm__("d_099f6b1c");
extern const UInt8 channel5To8[] __asm__("d_099f6b5c");
extern const UInt8 channel4To8[] __asm__("d_099f6c70");

enum { Opaque = 255 };

static inline int areValid(const void *source, const void *target)
{
    return source && target;
}

void convertRgb565ToArgb8888(int count, const UInt16 *source, UInt8 *target) __asm__("FUN_0925779c");
void convertRgb565A8ToArgb8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257820");
void convertRgb555ToArgb8888(int count, const UInt16 *source, UInt8 *target) __asm__("FUN_092578a8");
void convertRgb555A8ToArgb8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257920");
void convertRgb565ToRgba4444(int count, const UInt16 *source, UInt8 *target) __asm__("FUN_092579a0");
void convertRgb555ToRgba4444(int count, const UInt16 *source, UInt8 *target) __asm__("FUN_09257a88");
void convertRgb565A8ToRgba4444(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257a10");
void convertRgb555A8ToRgba4444(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257af4");
void convertA8ToArgb8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257b6a");
void convertA8ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257dcc");
void convertRgb565ToAbgr8888(int count, const UInt16 *source, UInt8 *target) __asm__("FUN_09257ba8");
void convertRgb565A8ToAbgr8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257c34");
void convertRgb555ToAbgr8888(int count, const UInt16 *source, UInt8 *target) __asm__("FUN_09257cc4");
void convertRgb555A8ToAbgr8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha) __asm__("FUN_09257d44");
void convertRgba4444ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257e0c");
void convertArgb8888ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257e74");
void convertRgb888ToArgb8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257ebe");
void convertRgb888ToAbgr8888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09257f04");
void convertArgb8888ToRgb555A8(int count, const UInt8 *source, UInt16 *target, UInt8 *alpha) __asm__("FUN_09257f50");
void convertRgb888ToRgb555(int count, const UInt8 *source, UInt16 *target) __asm__("FUN_09257fc0");
void convertBgr888ToRgb565(int count, const UInt8 *source, UInt16 *target) __asm__("FUN_0925801c");
void convertRgb888ToRgb565(int count, const UInt8 *source, UInt16 *target) __asm__("FUN_09258088");
void convertRgb888ToBgr888(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_092580f0");
void convertArgb8888ToArgb4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09258134");
void convertArgb8888ToRgba4444(int width, int height, const UInt8 *source, UInt8 *target, int padding) __asm__("FUN_09258188");
void extractAlpha(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_092581fc");
void fillAlpha(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_0925822a");
void convertRgb888ToArgb4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_09258256");
void convertRgb888ToRgba4444(int count, const UInt8 *source, UInt8 *target) __asm__("FUN_0925829e");
void splitArgb8888(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_092582ee");
void convertRgb565ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09258338");
void convertRgb565A8ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha, UInt8 *targetAlpha) __asm__("FUN_092583c4");
void convertRgb555ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09258464");
void convertRgb555A8ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha, UInt8 *targetAlpha) __asm__("FUN_092584e4");
void convertRgb888ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_09258574");
void convertA8ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha) __asm__("FUN_092585be");

void convertRgb565ToArgb8888(int count, const UInt16 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = channel5To8[*source & 0x1f];
            *target++ = channel6To8[(*source & 0x7e0) >> 5];
            *target++ = channel5To8[(*source++ & 0xf800) >> 11];
            *target++ = Opaque;
        }
    }
}

void convertRgb565A8ToArgb8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = channel5To8[*source & 0x1f];
            *target++ = channel6To8[(*source & 0x7e0) >> 5];
            *target++ = channel5To8[(*source++ & 0xf800) >> 11];
            *target++ = alpha[i];
        }
    }
}

void convertRgb555ToArgb8888(int count, const UInt16 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = channel5To8[*source & 0x1f];
            *target++ = channel5To8[(*source & 0x3e0) >> 5];
            *target++ = channel5To8[(*source++ & 0x7c00) >> 10];
            *target++ = Opaque;
        }
    }
}

void convertRgb555A8ToArgb8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            unsigned pixel = *source++;
            *target++ = channel5To8[pixel & 0x1f];
            *target++ = channel5To8[(pixel & 0x3e0) >> 5];
            *target++ = channel5To8[(pixel & 0x7c00) >> 10];
            *target++ = alpha[i];
        }
    }
}

void convertRgb565ToRgba4444(int count, const UInt16 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[1] = (*source & 0xf000) >> 8 | (*source & 0x780) >> 7;
            target[0] = (*source++ & 0x1e) >> 1 << 4 | 0xf;
            target += 2;
        }
    }
}

void convertRgb555ToRgba4444(int count, const UInt16 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[1] = (*source & 0x7800) >> 7 | (*source & 0x3c0) >> 6;
            target[0] = (*source++ & 0x1e) >> 1 << 4 | 0xf;
            target += 2;
        }
    }
}

void convertRgb565A8ToRgba4444(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            target[1] = (*source & 0xf000) >> 8 | (*source & 0x780) >> 7;
            target[0] = (*source++ & 0x1e) >> 1 << 4 | alpha[i] >> 4;
            target += 2;
        }
    }
}

void convertRgb555A8ToRgba4444(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            target[1] = (*source & 0x7800) >> 7 | (*source & 0x3c0) >> 6;
            target[0] = (*source++ & 0x1e) >> 1 << 4 | alpha[i] >> 4;
            target += 2;
        }
    }
}

void convertA8ToArgb8888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = Opaque;
            *target++ = Opaque;
            *target++ = Opaque;
            *target++ = *source++;
        }
    }
}

void convertA8ToAbgr8888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = Opaque;
            *target++ = Opaque;
            *target++ = Opaque;
            *target++ = *source++;
        }
    }
}

void convertRgb565ToAbgr8888(int count, const UInt16 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[2] = channel5To8[*source & 0x1f];
            target[1] = channel6To8[(*source & 0x7e0) >> 5];
            target[0] = channel5To8[(*source++ & 0xf800) >> 11];
            target += 3;
            *target++ = Opaque;
        }
    }
}

void convertRgb565A8ToAbgr8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            target[2] = channel5To8[*source & 0x1f];
            target[1] = channel6To8[(*source & 0x7e0) >> 5];
            target[0] = channel5To8[(*source++ & 0xf800) >> 11];
            target += 3;
            *target++ = alpha[i];
        }
    }
}

void convertRgb555ToAbgr8888(int count, const UInt16 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[2] = channel5To8[*source & 0x1f];
            target[1] = channel5To8[(*source & 0x3e0) >> 5];
            target[0] = channel5To8[(*source++ & 0x7c00) >> 10];
            target += 3;
            *target++ = Opaque;
        }
    }
}

void convertRgb555A8ToAbgr8888(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        const UInt16 *pixels = source;
        for (int i = 0; i < count; i++) {
            unsigned pixel = *pixels++;
            target[2] = channel5To8[pixel & 0x1f];
            target[1] = channel5To8[(pixel & 0x3e0) >> 5];
            target[0] = channel5To8[(pixel & 0x7c00) >> 10];
            target += 3;
            *target++ = alpha[i];
        }
    }
}

void convertRgba4444ToAbgr8888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = channel4To8[source[1] >> 4];
            *target++ = channel4To8[source[1] & 0xf];
            *target++ = channel4To8[source[0] >> 4];
            *target++ = channel4To8[source[0] & 0xf];
            source += 2;
        }
    }
}

void convertArgb8888ToAbgr8888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[2] = source[0];
            target[1] = source[1];
            target[0] = source[2];
            target[3] = source[3];
            source += 4;
            target += 4;
        }
    }
}

void convertRgb888ToArgb8888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = source[0];
            *target++ = source[1];
            *target++ = source[2];
            *target++ = Opaque;
            source += 3;
        }
    }
}

void convertRgb888ToAbgr8888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[2] = source[0];
            target[1] = source[1];
            target[0] = source[2];
            target[3] = Opaque;
            source += 3;
            target += 4;
        }
    }
}

void convertArgb8888ToRgb555A8(int count, const UInt8 *source, UInt16 *target, UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = channel8To5[source[0]] | channel8To5[source[1]] << 5 | channel8To5[source[2]] << 10;
            *alpha++ = source[3];
            source += 4;
        }
    }
}

void convertRgb888ToRgb555(int count, const UInt8 *source, UInt16 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = static_cast<UInt16>(channel8To5[source[0]]) | static_cast<UInt16>(channel8To5[source[1]] << 5) | static_cast<UInt16>(channel8To5[source[2]] << 10);
            source += 3;
        }
    }
}

void convertBgr888ToRgb565(int count, const UInt8 *source, UInt16 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = static_cast<UInt16>(channel8To5[source[2]]) | static_cast<UInt16>(channel8To6[source[1]] << 5) | static_cast<UInt16>(channel8To5[source[0]] << 11);
            source += 3;
        }
    }
}

void convertRgb888ToRgb565(int count, const UInt8 *source, UInt16 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = static_cast<UInt16>(channel8To5[source[0]]) | static_cast<UInt16>(channel8To6[source[1]] << 5) | static_cast<UInt16>(channel8To5[source[2]] << 11);
            source += 3;
        }
    }
}

void convertRgb888ToBgr888(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[2] = source[0];
            target[1] = source[1];
            target[0] = source[2];
            source += 3;
            target += 3;
        }
    }
}

void convertArgb8888ToArgb4444(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = source[0] >> 4 | (source[1] & 0xf0);
            *target++ = source[2] >> 4 | (source[3] & 0xf0);
            source += 4;
        }
    }
}

void convertArgb8888ToRgba4444(int width, int height, const UInt8 *source, UInt8 *target, int padding)
{
    if (areValid(source, target)) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                *target++ = source[3] >> 4 | (source[0] & 0xf0);
                *target++ = source[1] >> 4 | (source[2] & 0xf0);
                source += 4;
            }
            target += padding;
        }
    }
}

void extractAlpha(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            source += 3;
            target[i] = *source++;
        }
    }
}

void fillAlpha(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            target[i] = Opaque;
        }
    }
}

void convertRgb888ToArgb4444(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = source[0] >> 4 | (source[1] & 0xf0);
            *target++ = source[2] >> 4 | 0xf;
            source += 3;
        }
    }
}

void convertRgb888ToRgba4444(int count, const UInt8 *source, UInt8 *target)
{
    if (areValid(source, target)) {
        for (int i = 0; i < count; i++) {
            *target++ = (source[2] & 0xf0) | 0xf;
            *target++ = source[0] >> 4 | (source[1] & 0xf0);
            source += 3;
        }
    }
}

void splitArgb8888(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = source[0];
            *target++ = source[1];
            *target = source[2];
            target += 2;
            *alpha++ = source[3];
            source += 4;
        }
    }
}

void convertRgb565ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = channel5To8[*source & 0x1f];
            *target++ = channel6To8[(*source & 0x7e0) >> 5];
            *target = channel5To8[(*source++ & 0xf800) >> 11];
            target += 2;
            *alpha++ = Opaque;
        }
    }
}

void convertRgb565A8ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha, UInt8 *targetAlpha)
{
    if (areValid(source, target) && areValid(alpha, targetAlpha)) {
        for (int i = 0; i < count; i++) {
            *target++ = channel5To8[source[i] & 0x1f];
            *target++ = channel6To8[(source[i] & 0x7e0) >> 5];
            *target = channel5To8[(source[i] & 0xf800) >> 11];
            target += 2;
            source++;
            *targetAlpha++ = alpha[i];
        }
    }
}

void convertRgb555ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = channel5To8[*source & 0x1f];
            *target++ = channel5To8[(*source & 0x3e0) >> 5];
            *target = channel5To8[(*source++ & 0x7c00) >> 10];
            target += 2;
            *alpha++ = Opaque;
        }
    }
}

void convertRgb555A8ToArgb8888A8(int count, const UInt16 *source, UInt8 *target, const UInt8 *alpha, UInt8 *targetAlpha)
{
    if (areValid(source, target) && areValid(alpha, targetAlpha)) {
        const UInt16 *pixels = source;
        for (int i = 0; i < count; i++) {
            unsigned pixel = *pixels++;
            *target++ = channel5To8[pixel & 0x1f];
            *target++ = channel5To8[(pixel & 0x3e0) >> 5];
            *target = channel5To8[(pixel & 0x7c00) >> 10];
            target += 2;
            *targetAlpha++ = alpha[i];
        }
    }
}

void convertRgb888ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = source[0];
            *target++ = source[1];
            *target = source[2];
            target += 2;
            *alpha++ = Opaque;
            source += 3;
        }
    }
}

void convertA8ToArgb8888A8(int count, const UInt8 *source, UInt8 *target, UInt8 *alpha)
{
    if (areValid(source, target) && alpha) {
        for (int i = 0; i < count; i++) {
            *target++ = Opaque;
            *target++ = Opaque;
            *target = Opaque;
            target += 2;
            *alpha++ = source[i];
        }
    }
}
