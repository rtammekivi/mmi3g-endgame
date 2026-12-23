/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGPRFont.h"

float getCosine(short angle) __asm__("FUN_08cf950c");
float getSine(short angle) __asm__("FUN_08cf94bc");

inline int absolute(int value)
{
    return value < 0 ? -value : value;
}

int CGPRFont::rotateGlyph(unsigned code, CGPRFGlyph &glyph, int angle, int rotation, int isDirectionWanted, int *advance) const
{
    int isChanged = 0;
    if (m_glyphs) {
        int index = findGlyph(code);
        const UInt8 *base = m_glyphs[rotation];
        const UInt8 *entry = base + index * 4 + 4;
        const CGPRFShort *data = reinterpret_cast<const CGPRFShort *>(base + readGlyphOffset(entry));
        glyph.m_position.m_x = *data++;
        glyph.m_position.m_y = *data++;
        glyph.m_width = *data++;
        glyph.m_height = *data++;
        CGPRFFloat directionX(0.0f);
        CGPRFFloat directionY(0.0f);
        int x = *data++;
        int y = *data++;
        switch (glyph.m_quadrant) {
        case 0:
            glyph.m_advanceX = x;
            glyph.m_advanceY = y;
            break;
        case 1:
            glyph.m_advanceX = y;
            glyph.m_advanceY = -x;
            break;
        case 2:
            glyph.m_advanceX = -x;
            glyph.m_advanceY = -y;
            break;
        case 3:
            glyph.m_advanceX = -y;
            glyph.m_advanceY = x;
            break;
        }
        if (isDirectionWanted) {
            glyph.m_data = reinterpret_cast<const char *>(data);
            directionX = CGPRFFloat(x);
            directionY = CGPRFFloat(y);
            int difference = angle - glyph.m_angle;
            if (difference != 0) {
                if (difference < 0)
                    difference += FullCircle;
                CGPRFFloat sine(getSine(difference));
                CGPRFFloat cosine(getCosine(difference));
                CGPRFFloat xCosine(cosine * directionX);
                CGPRFFloat ySine(sine * directionY);
                CGPRFFloat rotatedX(xCosine + ySine);
                CGPRFFloat yCosine(cosine * directionY);
                CGPRFFloat xSine(sine * directionX);
                CGPRFFloat rotatedY(yCosine - xSine);
                directionY = rotatedY;
                directionX = rotatedX;
            }
            if (advance) {
                const UInt8 *plain = *m_glyphs;
                const UInt8 *plainEntry = plain + index * 4 + 4;
                const CGPRFShort *plainData = reinterpret_cast<const CGPRFShort *>(plain + readGlyphOffset(plainEntry));
                plainData += 4;
                *advance = *plainData;
            }
        } else {
            const UInt8 *plain = *m_glyphs;
            const UInt8 *plainEntry = plain + index * 4 + 4;
            const CGPRFShort *plainData = reinterpret_cast<const CGPRFShort *>(plain + readGlyphOffset(plainEntry));
            plainData += 4;
            int length = *plainData;
            if (advance)
                *advance = length;
            glyph.m_data = reinterpret_cast<const char *>(data);
            directionX = CGPRFFloat(length) * CGPRFFloat(getCosine(glyph.m_angle));
            directionY = CGPRFFloat(-length) * CGPRFFloat(getSine(glyph.m_angle));
            int advanceX = directionX.round();
            int advanceY = directionY.round();
            if (angle != glyph.m_angle) {
                directionX = directionX * CGPRFFloat(getCosine(angle));
                directionY = -(directionY * CGPRFFloat(getSine(angle)));
            }
            if (glyph.m_quadrant != 1) {
                if (absolute(advanceX) < (glyph.m_advanceX < 0 ? -glyph.m_advanceX : glyph.m_advanceX)) {
                    glyph.m_advanceX = advanceX;
                    isChanged = 1;
                }
                if (absolute(advanceY) < (glyph.m_advanceY < 0 ? -glyph.m_advanceY : glyph.m_advanceY)) {
                    glyph.m_advanceY = advanceY;
                    isChanged = 1;
                }
            }
            glyph.m_direction.m_x = directionX.value();
            glyph.m_direction.m_y = directionY.value();
        }
        switch (glyph.m_quadrant) {
        case 0:
            if (isDirectionWanted) {
                glyph.m_direction.m_x = directionX.value();
                glyph.m_direction.m_y = directionY.value();
            }
            glyph.m_position.m_y = -glyph.m_height - glyph.m_position.m_y + 1;
            break;
        case 1:
            if (isDirectionWanted) {
                glyph.m_direction.m_x = directionY.value();
                glyph.m_direction.m_y = (-directionX).value();
            }
            glyph.m_position = CScreenPoint(1 - (glyph.m_position.m_y + glyph.m_height), 1 - (glyph.m_position.m_x + glyph.m_width));
            break;
        case 2:
            if (isDirectionWanted) {
                glyph.m_direction.m_x = (-directionX).value();
                glyph.m_direction.m_y = (-directionY).value();
            }
            int left = glyph.m_position.m_x;
            glyph.m_position.m_x = 1 - (left + glyph.m_width);
            break;
        case 3:
            if (isDirectionWanted) {
                glyph.m_direction.m_x = (-directionY).value();
                glyph.m_direction.m_y = directionX.value();
            }
            glyph.m_position = CScreenPoint(glyph.m_position.m_y, glyph.m_position.m_x);
            break;
        }
    }
    return isChanged;
}
