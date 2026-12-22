/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop */

#include "xacTrace.h"
#include "xacVectors.h"

extern const char s_badCoordinate[] __asm__("s_09432ad0");

void xacReadCoordinate(const char *block, unsigned offset, SXacPoint *point) __asm__("FUN_082727e8");

void xacReadCoordinate(const char *block, unsigned offset, SXacPoint *point)
{
    const char *data = block + offset;
    unsigned flags;
    unsigned kind;
    int x;
    int y;
    signed char type = 0;

    flags = XAC_BE16(*(const short *)data);
    data += 2;
    kind = flags & 0xc000;
    if (kind == 0x8000) {
        if (flags >> 13 & 1) {
            x = flags & 15;
            x = x << 8 | (unsigned char)*data++;
            x = x << 8 | (unsigned char)*data++;
            x = x << 8 | (unsigned char)*data++;
            x -= 0x8000000;
            y = (flags & 240) << 4;
            y |= (unsigned char)*data++;
            y = y << 8 | (unsigned char)*data++;
            y = y << 8 | (unsigned char)*data++;
            y -= 0x8000000;
        } else {
            x = (flags & 15) << 16;
            x += XAC_BE16(*(const short *)data);
            data += 2;
            x -= 0x80000;
            y = (flags & 240) << 12;
            y += XAC_BE16(*(const short *)data);
            data += 2;
            y -= 0x80000;
        }
        if (flags >> 12 & 1) {
            if ((flags & 0xf00) == 0xf00) {
                unsigned count = XAC_BE16(*(const short *)data);
                data += 2;
                data += count * 2;
            } else {
                data += (flags >> 8 & 15) * 2;
            }
            type = (XAC_BE16(*(const short *)data) >> 8 & 31) - 16;
        }
    } else if (kind == 0xc000) {
        xacTrace(s_badCoordinate, block, offset);
        return;
    } else {
        x = (flags & 0x7fff) - 0x4000;
        y = XAC_BE16(*(const short *)data) - 0x8000;
    }
    point->m_x = x + XAC_BE32(((const SXacVectorBlock *)block)->m_originX);
    point->m_y = y + XAC_BE32(((const SXacVectorBlock *)block)->m_originY);
    point->m_flags = 0;
    point->m_type = type;
    point->m_value = XAC_BE16(((const SXacVectorBlock *)block)->m_layer);
}
