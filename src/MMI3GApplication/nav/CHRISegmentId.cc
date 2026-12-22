/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: strncmp=0x0804b0cc strncpy=0x0804b1ac _ZN13CHRISegmentIdC1Eisiicii=0x08213d9a _ZN13CHRISegmentIdC2Eisiicii=0x08213d6c */
#include "CHRISegmentId.h"

extern "C" int strncmp(const char *left, const char *right, unsigned size);
extern "C" char *strncpy(char *to, const char *from, unsigned size);
int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");

extern const char s_hexPrefix[] __asm__("s_0941ea2c");
extern const char s_hexNumber[] __asm__("s_0941ea30");
extern const char s_numbers[] __asm__("s_0941ea34");
extern const char s_separator[] __asm__("s_0941eab8");

void CHRISegmentId::reset()
{
    m_trip = 0;
    m_segment = 0;
    m_entry = -1;
    m_exit = -1;
    m_kind = 0;
    m_level = 0;
    m_extra = 0;
}

CHRISegmentId::CHRISegmentId(int trip, short segment, int entry, int exit, char kind, int level, int extra)
    : m_trip(trip), m_segment(segment), m_entry(entry), m_exit(exit), m_kind(kind), m_level(level), m_extra(extra)
{
}

void CHRISegmentId::unpack(const SPackedSegmentId &packed)
{
    m_trip = packed.m_part[0];
    m_entry = ((short)(packed.m_part[1] >> 16) | (((packed.m_part[3] & 0xff) >> 4) << 16)) - 1;
    m_exit = ((packed.m_part[1] & 0xffff) | ((packed.m_part[3] & 15) << 16)) - 1;
    m_segment = packed.m_part[2] >> 16;
    m_kind = packed.m_part[2] >> 8;
    m_level = packed.m_part[2] & 0xff;
    m_extra = (packed.m_part[3] >> 8) & 0xffff;
}

void CHRISegmentId::parse(const CSegmentText &text)
{
    short count = 0;
    SPackedSegmentId packed;
    packed.m_part[0] = packed.m_part[1] = packed.m_part[2] = packed.m_part[3] = 0;
    if (strncmp(text.text(), s_hexPrefix, 2) == 0) {
        if (text.length() == 34) {
            const char *position = text.text() + 2;
            char number[9];
            number[8] = 0;
            for (int i = 0; i < 4; i++) {
                number[0] = 0;
                strncpy(number, position, 8);
                count += scanText(number, s_hexNumber, &packed.m_part[i]);
                position += 8;
            }
        }
    } else {
        count = scanText(text.text(), s_numbers, &packed.m_part[0], &packed.m_part[1], &packed.m_part[2],
                       &packed.m_part[3]);
    }
    if (count == 4)
        assign(packed);
    else
        reset();
}

void CHRISegmentId::packTo(SPackedSegmentId *packed) const
{
    unsigned entry = m_entry + 1;
    unsigned exit = m_exit + 1;
    packed->m_part[0] = m_trip;
    packed->m_part[1] = (entry << 16) | (exit & 0xffff);
    packed->m_part[2] = ((m_segment & 0xffff) << 16) | ((unsigned char)m_kind << 8) | (m_level & 0xff);
    packed->m_part[3] = ((entry & 0xf0000) >> 12) | ((exit & 0xf0000) >> 16) | ((m_extra & 0xffff) << 8);
}

void CHRISegmentId::print(CSegmentText &text) const
{
    SPackedSegmentId packed;
    pack(&packed);
    text.clear();
    text.appendNumber(packed.m_part[0]);
    text.append(s_separator);
    text.appendNumber(packed.m_part[1]);
    text.append(s_separator);
    text.appendNumber(packed.m_part[2]);
    text.append(s_separator);
    text.appendNumber(packed.m_part[3]);
}

int CHRISegmentId::nodeType() const
{
    int type = 0;
    if (isDirectory()) {
        type = 1;
    } else if (!kind()) {
        if (isTrip())
            type = 2;
        else if (isSpecial())
            type = 4;
        else if (level() == 3)
            type = 6;
        else if (level() == 4)
            type = 8;
        else if (level() == 7)
            type = 10;
    } else if (kind() == 1) {
        if (level() == 3 || level() == 5)
            type = 7;
        else if (level() == 7)
            type = 10;
        else if (level() == 8)
            type = 11;
        else if (level() == 6)
            type = 9;
        else
            type = 5;
    }
    return type;
}
