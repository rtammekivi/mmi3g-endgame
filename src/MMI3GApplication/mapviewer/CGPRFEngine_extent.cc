/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFEngine.h"

void CGPRFEngine::getExtent(const int *text, unsigned length, CScreenRect &extent, CScreenPoint *overhang, int *ascent) const
{
    if (int isInvalid = !m_font || !text)
        return;
    extent.setWidth(0);
    int bottom = -10000;
    CGPRFGlyph glyph;
    int top = 10000;
    int highest = 0;
    for (unsigned i = 0; i < length && text[i]; i++) {
        int isLast = 0;
        if (i >= length - 1 || !text[i + 1])
            isLast = 1;
        m_font->createGlyph(static_cast<UInt16>(text[i]), glyph, 0, 1, 0, 0);
        int end = glyph.m_height + glyph.m_position.m_y - 1;
        if (end > highest)
            highest = end;
        if (i == 0 && glyph.m_position.m_x < 0)
            extent.setWidth(-glyph.m_position.m_x);
        int previous = extent.m_size.m_width;
        int width;
        if (isLast) {
            width = glyph.m_position.m_x;
            width += glyph.width();
            width += previous;
        } else {
            width = static_cast<int>(glyph.m_direction.m_x) + previous;
        }
        extent.setWidth(width);
        if (glyph.m_position.m_y < top)
            top = glyph.m_position.m_y;
        int lowest = glyph.height() + glyph.m_position.m_y - 1;
        if (bottom < lowest)
            bottom = lowest;
    }
    if (ascent)
        *ascent = highest;
    CScreenPoint position(0, top);
    extent.setPosition(position);
    extent.setHeight(bottom - top + 1);
    if (overhang) {
        int next = static_cast<int>(glyph.m_direction.m_x) + extent.m_size.m_width;
        int end = glyph.m_position.m_x;
        end += glyph.width();
        overhang->m_x = next - end;
        overhang->m_y = 0;
    }
    switch (m_horizontal) {
    case AlignCenter:
        position.m_x = extent.m_position.m_x;
        position.m_x -= extent.m_size.m_width / 2;
        position.m_y = extent.m_position.m_y;
        extent.setPosition(position);
        break;
    case AlignRight:
        position.m_x = extent.m_position.m_x - extent.m_size.m_width;
        position.m_y = extent.m_position.m_y;
        extent.setPosition(position);
        break;
    }
    switch (m_vertical) {
    case AlignMiddle: {
        int x = extent.m_position.m_x;
        int y = extent.m_position.m_y - ((bottom + top) >> 1);
        position.m_x = x;
        position.m_y = y;
        extent.setPosition(position);
        break;
    }
    case AlignBottom: {
        int x = extent.m_position.m_x;
        int y = extent.m_position.m_y + bottom;
        position.m_x = x;
        position.m_y = y;
        extent.setPosition(position);
        break;
    }
    }
}

void CGPRFEngine::getExtent(const CHBString &text, CScreenRect &extent, CScreenPoint *overhang) const
{
    if (!m_font)
        return;
    int isWide = !isSingleByte(text);
    const UInt8 *data = isWide ? 0 : reinterpret_cast<const UInt8 *>(text.c_str());
    if (!isWide) {
        if (!data)
            return;
    }
    extent.setWidth(0);
    CGPRFGlyph glyph; int top = 10000; int bottom = -10000; unsigned i = 0;
    for (; i < static_cast<unsigned>(text.length()); i++) {
        m_font->createGlyph(static_cast<UInt16>(static_cast<const int &>(isWide ? text.charAt(i) : data[i])), glyph, 0, 1, 0, 0);
        int previous = extent.m_size.m_width;
        int width;
        if (i == static_cast<unsigned>(text.length()) - 1) {
            width = glyph.m_position.m_x;
            width += glyph.width();
            width += previous;
        } else {
            width = static_cast<int>(glyph.m_direction.m_x) + previous;
        }
        extent.setWidth(width);
        if (glyph.m_position.m_y < top)
            top = glyph.m_position.m_y;
        int lowest = glyph.height() + glyph.m_position.m_y - 1;
        if (bottom < lowest)
            bottom = lowest;
    }
    CScreenPoint position(0, top);
    extent.setPosition(position);
    extent.setHeight(bottom - top + 1);
    if (overhang) {
        int next = static_cast<int>(glyph.m_direction.m_x) + extent.m_size.m_width;
        int end = glyph.m_position.m_x;
        end += glyph.width();
        overhang->m_x = next - end;
        overhang->m_y = 0;
    }
    switch (m_horizontal) {
    case AlignCenter:
        position.m_x = extent.m_position.m_x;
        position.m_x -= extent.m_size.m_width / 2;
        position.m_y = extent.m_position.m_y;
        extent.setPosition(position);
        break;
    case AlignRight:
        position.m_x = extent.m_position.m_x - extent.m_size.m_width;
        position.m_y = extent.m_position.m_y;
        extent.setPosition(position);
        break;
    }
    switch (m_vertical) {
    case AlignMiddle: {
        int x = extent.m_position.m_x;
        int y = extent.m_position.m_y - ((bottom + top) >> 1);
        position.m_x = x;
        position.m_y = y;
        extent.setPosition(position);
        break;
    }
    case AlignBottom: {
        int x = extent.m_position.m_x;
        int y = extent.m_position.m_y + bottom;
        position.m_x = x;
        position.m_y = y;
        extent.setPosition(position);
        break;
    }
    }
}
