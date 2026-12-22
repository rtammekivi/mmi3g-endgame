/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFEngine.h"

int CGPRFEngine::arrange(const int *text, CGPRFGlyph *glyphs, const CScreenRect &area, unsigned flags, int length) const
{
    int isInvalid;
    if (!glyphs || (isInvalid = !m_font || !text))
        return 0;
    int count = 0;
    CScreenPoint first(0x7fffffff, 0x7fffffff);
    CScreenPoint last(0x80000000, 0x80000000);
    int x = 0;
    CGPRFGlyph *glyph = glyphs;
    int isMore;
    while (isMore = text[count] && count < length) {
        glyph->m_code = text[count];
        m_font->createGlyph(glyph->m_code, *glyph, 0, 1, 0, 0);
        CScreenPoint origin(x, 0);
        glyph->m_origin = origin;
        glyph->m_position += origin;
        if (glyph->m_position.m_x < first.m_x)
            first.m_x = glyph->m_position.m_x;
        if (glyph->m_position.m_y < first.m_y)
            first.m_y = glyph->m_position.m_y;
        if (glyph->m_position.m_x + glyph->m_width > last.m_x)
            last.m_x = glyph->m_position.m_x + glyph->m_width;
        if (glyph->m_position.m_y + glyph->m_height > last.m_y)
            last.m_y = glyph->m_position.m_y + glyph->m_height;
        x += static_cast<int>(glyph->m_direction.m_x);
        count++;
        glyph++;
    }
    last -= CScreenPoint(1, 1);
    return arrange(glyphs, count, area, first, last, flags);
}

int CGPRFEngine::arrange(const CHBString &text, CGPRFGlyph *glyphs, const CScreenRect &area, unsigned flags) const
{
    if (!glyphs || !m_font)
        return 0;
    int count = 0;
    CScreenPoint first(0x7fffffff, 0x7fffffff);
    CScreenPoint last(0x80000000, 0x80000000);
    int x = 0;
    CGPRFGlyph *glyph = glyphs;
    while (count < static_cast<unsigned>(text.length())) {
        glyph->m_code = text.charAt(count);
        m_font->createGlyph(glyph->m_code, *glyph, 0, 1, 0, 0);
        CScreenPoint origin(x, 0);
        glyph->m_origin = origin;
        glyph->m_position += origin;
        if (glyph->m_position.m_x < first.m_x)
            first.m_x = glyph->m_position.m_x;
        if (glyph->m_position.m_y < first.m_y)
            first.m_y = glyph->m_position.m_y;
        if (glyph->m_position.m_x + glyph->m_width > last.m_x)
            last.m_x = glyph->m_position.m_x + glyph->m_width;
        if (glyph->m_position.m_y + glyph->m_height > last.m_y)
            last.m_y = glyph->m_position.m_y + glyph->m_height;
        x += static_cast<int>(glyph->m_direction.m_x);
        count++;
        glyph++;
    }
    last -= CScreenPoint(1, 1);
    return arrange(glyphs, count, area, first, last, flags);
}
