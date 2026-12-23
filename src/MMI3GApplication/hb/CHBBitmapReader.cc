/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBBitmapReader.h"

int CHBBitmapReader::read(CHBBitmapLine *colors, CHBBitmapLine *alphas, unsigned opaque)
{
    if (m_window.m_lines == 0)
        return 0;
    if (m_colorStream) {
        unsigned rest = m_window.m_width;
        m_colorStream->skip(m_window.m_left);
        if (colors) {
            unsigned count = m_window.m_width;
            if (count > colors->m_capacity)
                count = colors->m_capacity;
            m_colorStream->read(colors->m_data, count);
            rest -= count;
            colors->m_format = m_colorFormat;
        }
        m_colorStream->skip(m_window.m_right + rest);
    }
    if (m_alphaStream) {
        m_alphaStream->skip(m_window.m_left);
        unsigned rest = m_window.m_width;
        if (alphas) {
            unsigned count = rest;
            if (count > alphas->m_capacity)
                count = alphas->m_capacity;
            m_alphaStream->read(alphas->m_data, count, opaque);
            rest -= count;
            alphas->m_format = AlphaFormat;
        }
        m_alphaStream->skip(m_window.m_right + rest);
    }
    m_window.m_lines--;
    return 1;
}

unsigned CHBBitmapWindow::set(const CHBBitmapImplementation &bitmap, unsigned top, unsigned left, unsigned right,
                              int lines)
{
    unsigned width = bitmap.size().m_width;
    unsigned height = bitmap.size().m_height;
    if (top > height)
        top = height;
    if (left > width)
        left = width;
    if (left + right > width)
        right = width - left;
    m_left = left;
    m_right = right;
    m_lines = height - top;
    m_width = width - left - right;
    if (lines >= 0 && static_cast<unsigned>(lines) < m_lines)
        m_lines = lines;
    return bitmap.size().m_width * top;
}

void CHBBitmapReader::open(CHBBitmapImplementation &bitmap, unsigned top, unsigned left, unsigned right, int lines,
                           int hasColor, int hasAlpha)
{
    unsigned position = m_window.set(bitmap, top, left, right, lines);
    if (hasColor) {
        m_colorStream = bitmap.createColorStream();
        if (m_colorStream)
            m_colorStream->skip(position);
    }
    if (hasAlpha) {
        m_alphaStream = bitmap.createAlphaStream();
        if (m_alphaStream)
            m_alphaStream->skip(position);
    }
}

inline void copyPixels(const unsigned *first, const unsigned *last, unsigned *target)
{
    while (first != last)
        *target++ = *first++;
}

void CHBBitmapLine::reserve(unsigned capacity, int isKept)
{
    if (capacity > m_capacity) {
        unsigned *old = m_data;
        unsigned *data = new unsigned[capacity];
        m_capacity = capacity;
        if (isKept)
            copyPixels(m_data, m_end, data);
        if (old)
            delete[] old;
        m_data = data;
        m_end = data + m_length;
    }
}
