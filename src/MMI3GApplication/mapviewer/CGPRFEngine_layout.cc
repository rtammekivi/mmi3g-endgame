/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFEngine.h"

bool CGPRFEngine::layout(const CScreenPoint &position, const int *text, unsigned length, CGPRFGlyph *glyphs) const
{
    CGPRFGlyph *glyph = glyphs;
    int isInvalid;
    if (!glyph || (isInvalid = !m_font || !text))
        return false;
    int top = 1000;
    int left = 1000;
    int bottom = -1000;
    int width = 0;
    unsigned i = 0;
    int isMore;
    while (text[i] && (isMore = length == 0 || i < length)) {
        glyph->m_code = text[i];
        m_font->createGlyph(glyph->m_code, *glyph, 0, 1, 0, 0);
        if (glyph->m_position.m_y < top)
            top = glyph->m_position.m_y;
        if (width == 0)
            left = glyph->m_position.m_x;
        int end = glyph->m_position.m_y + glyph->m_height - 1;
        if (end > bottom)
            bottom = end;
        i++;
        int isEnd;
        if (!text[i] || (isEnd = length != 0 && i >= length)) {
            int right = glyph->m_position.m_x;
            right += glyph->m_width;
            width += right;
        } else
            width += static_cast<int>(glyph->m_direction.m_x);
        glyph++;
    }
    int y = position.m_y;
    int x = position.m_x;
    switch (static_cast<unsigned>(m_horizontal)) {
    case AlignCenter:
        x -= width >> 1;
        break;
    case AlignLeft:
        x -= left;
        break;
    case AlignRight:
        x -= width;
        break;
    }
    switch (static_cast<unsigned>(m_vertical)) {
    case AlignMiddle:
        y -= (bottom + top) >> 1;
        break;
    case AlignTop:
        y -= top;
        break;
    case AlignBottom:
        y += bottom;
        break;
    }
    glyph = glyphs;
    unsigned count = i;
    int isValid;
    for (i = 0; isValid = i < count && glyph; i++) {
        glyph->m_origin.m_x = x;
        glyph->m_origin.m_y = y;
        glyph->m_position += CScreenPoint(x, y);
        x += static_cast<int>(glyph->m_direction.m_x);
        glyph++;
    }
    return true;
}

bool CGPRFEngine::layout(const CScreenPoint &position, const CHBString &text, CGPRFGlyph *glyphs) const
{
    if (!glyphs || !m_font)
        return false;
    int isWide = !isSingleByte(text);
    const UInt8 *data = isWide ? 0 : reinterpret_cast<const UInt8 *>(text.c_str());
    if (!isWide) {
        if (!data)
            return false;
    }
    int top = 1000;
    int left = 1000;
    int bottom = -1000;
    int width = 0;
    int length = text.length();
    CGPRFGlyph *glyph = glyphs;
    int i;
    int isMore;
    for (i = 0; isMore = i < length && glyph; glyph++) {
        glyph->m_code = isWide ? text.charAt(i) : data[i];
        m_font->createGlyph(glyph->m_code, *glyph, 0, 1, 0, 0);
        if (glyph->m_position.m_y < top)
            top = glyph->m_position.m_y;
        if (width == 0)
            left = glyph->m_position.m_x;
        int end = glyph->m_position.m_y + glyph->m_height - 1;
        if (end > bottom)
            bottom = end;
        i++;
        if (i < length)
            width += static_cast<int>(glyph->m_direction.m_x);
        else
        {
            int right = glyph->m_position.m_x;
            right += glyph->m_width;
            width += right;
        }
    }
    int y = position.m_y;
    int x = position.m_x;
    switch (static_cast<unsigned>(m_horizontal)) {
    case AlignCenter:
        x -= width >> 1;
        break;
    case AlignLeft:
        x -= left;
        break;
    case AlignRight:
        x -= width;
        break;
    }
    switch (static_cast<unsigned>(m_vertical)) {
    case AlignMiddle:
        y -= (bottom + top) >> 1;
        break;
    case AlignTop:
        y -= top;
        break;
    case AlignBottom:
        y -= bottom;
        break;
    }
    glyph = glyphs;
    for (i = 0; isMore = i < length && glyph; i++) {
        glyph->m_origin = CScreenPoint(x, y);
        glyph->m_position.m_x += x;
        glyph->m_position.m_y += y;
        x += static_cast<int>(glyph->m_direction.m_x);
        glyph++;
    }
    return true;
}

bool CGPRFEngine::layoutRotated(const CScreenPoint &position, const int *text, CGPRFGlyph *glyphs, int angle, CScreenRect *bounds, CGPRFObstacle *obstacle, int layer, int) const
{
    int isInvalid;
    if (!glyphs || (isInvalid = !m_font || !text))
        return false;
    CGPRFDirection origin(position);
    CScreenPoint low(10000, 10000);
    CScreenPoint high(-10000, -10000);
    int i = 0;
    CGPRFGlyph *glyph = glyphs;
    while (text[i]) {
        glyph->m_code = text[i];
        m_font->createGlyph(glyph->m_code, *glyph, angle, 1, 0, 0);
        glyph->m_origin.m_x = static_cast<int>(origin.m_x);
        glyph->m_origin.m_y = static_cast<int>(origin.m_y);
        glyph->m_position += glyph->m_origin;
        origin.m_x += glyph->m_direction.m_x;
        origin.m_y += *&glyph->m_direction.m_y;
        int glyphRight = glyph->right() - 1;
        int glyphBottom = glyph->bottom() - 1;
        if (bounds) {
            if (glyph->left() < low.m_x)
                low.m_x = glyph->left();
            if (glyph->top() < low.m_y)
                low.m_y = glyph->top();
            if (glyphRight > high.m_x)
                high.m_x = glyphRight;
            if (glyphBottom > high.m_y)
                high.m_y = glyphBottom;
        }
        if (obstacle && obstacle->test(glyph->left(), glyph->top(), glyph->right(), glyph->bottom(), layer, -1, -1, 0, 0, 0) == CGPRFObstacle::Blocked)
            return false;
        i++;
        glyph++;
    }
    if (bounds)
        *bounds = CScreenRect(low, CScreenSize(high.m_x - low.m_x + 1, high.m_y - low.m_y + 1)) & m_area;
    return true;
}
