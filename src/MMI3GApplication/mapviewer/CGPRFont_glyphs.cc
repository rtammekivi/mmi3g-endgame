/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFont.h"

extern const char s_file[] __asm__("s_0982e4dc");

UInt16 CGPRFont::findGlyph(unsigned code) const
{
    if (m_glyphIndexes) {
        if (code >= m_firstCode && code <= m_lastCode)
            return m_glyphIndexes[code - m_firstCode];
    } else if (m_entries) {
        UInt16 low = 0;
        UInt16 high = m_entryAmount;
        do {
            UInt16 middle = low + ((high - low) >> 1);
            const UInt8 *entry = m_entries + middle * 4;
            UInt16 entryCode = (entry[0] << 8) | entry[1];
            if (entryCode == code) {
                entry += 2;
                return (entry[0] << 8) | entry[1];
            }
            if (entryCode < code)
                low = middle + 1;
            else
                high = middle - 1;
        } while (low <= high);
    }
    return m_defaultGlyph;
}

UInt16 CGPRFont::getAngle(int angle) const
{
    if (!m_isRotated)
        hbAssertFailed(229, s_file);
    UInt8 rotation = m_rotations[angle];
    return (rotation & 63) * m_rotationStep + ((rotation & 192) >> 6) * QuarterCircle;
}

void CGPRFont::getBaseline(unsigned code, CScreenPoint &baseline) const
{
    if (!m_glyphs)
        return;
    int index = findGlyph(code);
    const UInt8 *base = *m_glyphs;
    const UInt8 *entry = base + index * 4 + 4;
    const CGPRFShort *data = reinterpret_cast<const CGPRFShort *>(base + readGlyphOffset(entry));
    int x = *data++;
    int top = *data++;
    data++;
    int height = *data;
    baseline.m_x = -x;
    baseline.m_y = ~(-height - top);
}

int CGPRFont::getRotation(int angle, UInt8 &quadrant) const
{
    if (!m_isRotated)
        hbAssertFailed(662, s_file);
    if (angle >= FullCircle)
        angle %= FullCircle;
    else
        while (angle < 0)
            angle += FullCircle;
    int rotation = m_rotations[angle];
    int index = rotation & 63;
    quadrant = (rotation & 192) >> 6;
    return index;
}

bool CGPRFont::loadGlyph(CGPRFGlyph &glyph) const
{
    if (!m_glyphs)
        return false;
    int index = findGlyph(glyph.m_code);
    const UInt8 *base = *m_glyphs;
    const UInt8 *entry = base + index * 4 + 4;
    const CGPRFShort *data = reinterpret_cast<const CGPRFShort *>(base + readGlyphOffset(entry));
    glyph.m_position.m_x = *data++;
    glyph.m_position.m_y = *data++;
    glyph.m_width = *data++;
    glyph.m_height = *data++;
    glyph.m_advanceX = *data++;
    glyph.m_advanceY = *data++;
    return true;
}

void CGPRFGlyph::getExtent(int &left, int &top, int &right, int &bottom) const
{
    const CScreenPoint &origin = m_origin;
    left = origin.m_x - m_width;
    int x = origin.m_x;
    right = x + m_width;
    top = origin.m_y - m_height;
    bottom = origin.m_y + m_height;
}

void CGPRFont::getBounds(unsigned code, CScreenRect &bounds) const
{
    if (!m_glyphs)
        return;
    int index = findGlyph(code);
    const UInt8 *base = *m_glyphs;
    const UInt8 *entry = base + index * 4 + 4;
    const CGPRFShort *data = reinterpret_cast<const CGPRFShort *>(base + readGlyphOffset(entry));
    int left = *data++;
    int top = *data++;
    int width = *data++;
    int height = *data++;
    bounds = CScreenRect(CScreenPoint(left, top), CScreenSize(width, height));
}

bool CGPRFont::placeGlyph(CGPRFGlyph &glyph) const
{
    if (!m_isRotated)
        hbAssertFailed(365, s_file);
    int rotation = m_rotations[glyph.m_angle] & 63;
    int index = findGlyph(glyph.m_code);
    if (!m_glyphs)
        return false;
    const UInt8 *base = m_glyphs[rotation];
    const UInt8 *entry = base + index * 4 + 4;
    const CGPRFShort *data = reinterpret_cast<const CGPRFShort *>(base + readGlyphOffset(entry));
    if (glyph.m_quadrant != (m_rotations[glyph.m_angle] & 192) >> 6)
        hbAssertFailed(372, s_file);
    int left = *data++;
    int top = *data++;
    glyph.m_width = *data++;
    glyph.m_height = *data++;
    data += 2;
    glyph.m_data = reinterpret_cast<const char *>(data);
    switch (glyph.m_quadrant) {
    case 0: {
        const CScreenPoint &origin = glyph.m_origin;
        glyph.m_position = CScreenPoint(origin.m_x + left, origin.m_y - top - glyph.m_height + 1);
        break;
    }
    case 1: {
        const CScreenPoint &origin = glyph.m_origin;
        glyph.m_position = CScreenPoint(origin.m_x - top - glyph.m_height + 1, origin.m_y - left - glyph.m_width + 1);
        break;
    }
    case 2: {
        const CScreenPoint &origin = glyph.m_origin;
        glyph.m_position = CScreenPoint(origin.m_x - left - glyph.m_width + 1, origin.m_y + top);
        break;
    }
    case 3: {
        const CScreenPoint &origin = glyph.m_origin;
        glyph.m_position = CScreenPoint(origin.m_x + top, origin.m_y + left);
        break;
    }
    }
    return true;
}
