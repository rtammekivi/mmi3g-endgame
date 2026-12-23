/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c s_lineCoverage=0x09a0f19c */

#include "CGGRLineRasterizer.h"

extern "C" int absolute(int value) __asm__("FUN_0804cdac");

extern const unsigned char s_lineCoverage[] __asm__("s_lineCoverage");

static inline unsigned coverageAt(int distance)
{
    return s_lineCoverage[distance < 0 ? -distance >> 12 : distance >> 12];
}

static inline void blend(unsigned *pixel, unsigned color, unsigned alpha)
{
    unsigned mixedGreen = color & 0xff00ff00;
    unsigned alphaGreen = *pixel & 0xff00ff00;
    mixedGreen = (((mixedGreen - alphaGreen) * (alpha >> 3)) >> 5) + alphaGreen & 0xff00ff00;
    unsigned mixedBlue = ((((color & 0x00ff00ff) - (*pixel & 0x00ff00ff)) * alpha) >> 8) + (*pixel & 0x00ff00ff) & 0x00ff00ff;
    *pixel = mixedGreen | mixedBlue;
}

int CGGRLineRasterizer::drawWideLine(const CGGRFixedPoint &from, const CGGRFixedPoint &to)
{
    int dx = to.m_x - from.m_x;
    int dy = to.m_y - from.m_y;
    int isFlat = absolute(dx) > absolute(dy);
    if (dx == 0 && dy == 0)
        return isFlat;
    unsigned *position = m_pixels + from.m_y * m_stride + from.m_x;
    int length;
    int height;
    int along;
    int across;
    if (isFlat) {
        length = absolute(dx);
        height = absolute(dy);
        along = dx < 0 ? -1 : 1;
        across = dy < 0 ? -m_stride : m_stride;
    } else {
        length = absolute(dy);
        height = absolute(dx);
        along = dy < 0 ? -m_stride : m_stride;
        across = dx < 0 ? -1 : 1;
    }
    int straight = 2 * height;
    int diagonal = 2 * (height - length);
    int scale;
    if (straight + height > length)
        scale = 0x8000 / (length - (length >> 3) + (height >> 1));
    else
        scale = 0x8000 / (length + (height >> 3));
    int error = 2 * height - length;
    int edge = length * scale;
    int count = length;
    int halfWidth = m_width >> 1;
    int offset = 0;
    do {
        unsigned color = m_color;
        unsigned *lower = position;
        int i = halfWidth;
        int center = offset * scale;
        unsigned *upper = position;
        while (i--) {
            *upper = color;
            *lower = color;
            upper += across;
            lower -= across;
        }
        blend(upper, color, coverageAt(edge - center));
        blend(lower, color, coverageAt(center + edge));
        if (error < 0) {
            offset = error + length;
            error += straight;
        } else {
            offset = error - length;
            position += across;
            error += diagonal;
        }
        position += along;
    } while (--count);
    return isFlat;
}

int CGGRLineRasterizer::drawThinLine(const CGGRFixedPoint &from, const CGGRFixedPoint &to)
{
    int dx = to.m_x - from.m_x;
    int dy = to.m_y - from.m_y;
    int isFlat = absolute(dx) > absolute(dy);
    if (dx == 0 && dy == 0)
        return isFlat;
    unsigned *position = m_pixels + from.m_y * m_stride + from.m_x;
    int length;
    int height;
    int along;
    int across;
    if (isFlat) {
        length = absolute(dx);
        height = absolute(dy);
        along = dx < 0 ? -1 : 1;
        across = dy < 0 ? -m_stride : m_stride;
    } else {
        length = absolute(dy);
        height = absolute(dx);
        along = dy < 0 ? -m_stride : m_stride;
        across = dx < 0 ? -1 : 1;
    }
    int straight = 2 * height;
    int diagonal = 2 * (height - length);
    int scale;
    if (straight + height > length)
        scale = 0x8000 / (length - (length >> 3) + (height >> 1));
    else
        scale = 0x8000 / (length + (height >> 3));
    int error = 2 * height - length;
    int edge = length * scale;

    int offset = 0;
    int count = length;
    do {
        unsigned color = m_color;
        int center = offset * scale;
        blend(position, color, coverageAt(center));
        blend(position + across, color, coverageAt(edge - center));
        blend(position - across, color, coverageAt(center + edge));
        if (error < 0) {
            offset = error + length;
            error += straight;
        } else {
            offset = error - length;
            error += diagonal;
            position += across;
        }
        position += along;
    } while (--count);
    return isFlat;
}
