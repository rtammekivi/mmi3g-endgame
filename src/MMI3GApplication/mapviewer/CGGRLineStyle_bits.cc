/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#include "CGGRLineStyle.h"

enum { GL_UNSIGNED_BYTE = 0x1401, GL_RGB = 0x1907, GL_RGBA = 0x1908 };

struct SGGRLineColor {
    unsigned char m_blue;
    unsigned char m_green;
    unsigned char m_red;
    unsigned char m_alpha;
};

struct SGGRLineBitmap {
    unsigned m_bits;
    int m_4;
    SGGRLineColor m_colors[2];
};

static inline int isSet(int id)
{
    return id != -1;
}

static inline int isEqual(const CGNameColor &color, CGNameColor other)
{
    return (const unsigned &)color == (const unsigned &)other;
}

static inline void swap(CGNameColor &color, CGNameColor &other)
{
    CGNameColor previous = color;
    color = other;
    other = previous;
}

void CGGRLineStyle::updateLine(int line, SGMapLineStyle &style, const SGMapLineStyle &previous)
{
    if (!style.m_width) {
        style.m_width = -1;
        CGNameColor color = style.m_colors[0];
        style.m_colors[0] = style.m_colors[1];
        style.m_colors[1] = color;
    }
    if (isEqual(style.m_colors[0], style.m_colors[1]))
        style.m_width = -1;
    if (!isSet(style.m_width)) {
        if (m_textures[line])
            m_isLoaded[line] = 0;
    } else if (style.m_width != previous.m_width || (const int &)style.m_colors[0] != (const int &)previous.m_colors[0] || (const int &)style.m_colors[1] != (const int &)previous.m_colors[1] || style.m_borderWidth != previous.m_borderWidth) {
        m_isLoaded[line] = 0;
    }
}

void CGGRLineStyle::loadBits(int index)
{
    const SGGRLineBitmap &bitmap = (const SGGRLineBitmap &)line(index);
    int hasAlpha = 0;
    int size;
    if (bitmap.m_colors[0].m_alpha != 255 || bitmap.m_colors[1].m_alpha != bitmap.m_colors[0].m_alpha) {
        hasAlpha = 1;
        size = 4;
    } else {
        size = 3;
    }
    unsigned char pixels[128];
    unsigned bits = bitmap.m_bits;
    for (unsigned i = 0; i < 32; i++) {
        const SGGRLineColor &color = bitmap.m_colors[bits & 1];
        unsigned char *target = pixels + i * size;
        target[0] = color.m_red;
        target[1] = color.m_green;
        target[2] = color.m_blue;
        if (hasAlpha)
            target[3] = color.m_alpha;
        bits >>= 1;
    }
    int format = hasAlpha ? GL_RGBA : GL_RGB;
    m_textures[index]->load(32, 1, pixels, format, format, GL_UNSIGNED_BYTE);
}
