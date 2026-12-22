/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFont.h"

extern const char s_file[] __asm__("s_0982e4dc");

void CGPRFGlyphReader::moveTo(int x, int y)
{
    if (x < 0)
        hbAssertFailed(856, s_file);
    if (y < 0)
        hbAssertFailed(857, s_file);
    int stride = (m_glyph->m_width + 1) >> 1;
    switch (m_glyph->m_quadrant) {
    case 0:
        m_data = m_glyph->m_data + stride * y + (x >> 1);
        m_isLow = x & 1;
        break;
    case 1:
        m_isLow = (m_glyph->m_width - y - 1) & 1;
        m_data = m_glyph->m_data + ((m_glyph->m_width - y - 1) >> 1) + stride * x;
        break;
    case 2:
        m_data = m_glyph->m_data + stride * (m_glyph->m_height - y - 1);
        m_data += (m_glyph->m_width - x - 1) >> 1;
        m_isLow = ((m_glyph->m_width + x) ^ 1) & 1;
        break;
    case 3:
        m_data = m_glyph->m_data + stride * (m_glyph->m_height - x - 1) + (y >> 1);
        m_isLow = y & 1;
        break;
    }
}

int CGPRFGlyphReader::getPixel() const
{
    if (!m_data)
        return 0;
    if (m_isLow)
        return *m_data & 15;
    return (*m_data & 240) >> 4;
}

void CGPRFGlyphReader::advance()
{
    if (!m_data)
        return;
    switch (m_glyph->m_quadrant) {
    case 0:
        if (m_isLow) {
            m_data++;
            m_isLow = 0;
        } else {
            m_isLow = 1;
        }
        break;
    case 1:
        m_data += (m_glyph->m_width + 1) >> 1;
        break;
    case 2:
        if (m_isLow) {
            m_isLow = 0;
        } else {
            m_data--;
            m_isLow = 1;
        }
        break;
    case 3:
        m_data -= (m_glyph->m_width + 1) >> 1;
        break;
    }
}

bool CGPRFont::overlaps(const CGPRFGlyph &first, const CGPRFGlyph &second, int isExact) const
{
    int left = first.m_position.m_x;
    if (left < second.m_position.m_x)
        left = second.m_position.m_x;
    int right = first.m_position.m_x + first.width();
    int otherRight = second.m_position.m_x + second.width();
    if (otherRight < right)
        right = otherRight;
    int width = right - left;
    int top = first.m_position.m_y;
    if (top < second.m_position.m_y)
        top = second.m_position.m_y;
    int bottom = first.m_position.m_y + first.height();
    int otherBottom = second.m_position.m_y + second.height();
    if (otherBottom < bottom)
        bottom = otherBottom;
    int height = bottom - top;
    if (height <= 0)
        return false;
    if (!first.m_angle) {
        int isUpright = !second.m_angle;
        int isTouching = !width;
        if (isUpright & isTouching)
            return true;
    }
    if (width <= 0)
        return false;
    if (!isExact)
        return true;
    if (m_bitsPerPixel != 4)
        hbAssertFailed(288, s_file);
    do {
        CGPRFGlyphReader firstReader(first);
        CGPRFGlyphReader secondReader(second);
        firstReader.moveTo(left - first.m_position.m_x, top - first.m_position.m_y);
        int secondY = second.m_position.m_y;
        secondReader.moveTo(left - second.m_position.m_x, top - secondY);
        int x = width;
        do {
            if (firstReader.getPixel() && secondReader.getPixel())
                return true;
            firstReader.advance();
            secondReader.advance();
        } while (--x);
        top++;
    } while (--height);
    return false;
}
