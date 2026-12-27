/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbContentPointIterator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceGetBits __asm__("d_099f54a4");
extern const char s_false[] __asm__("s_099f5008");
extern const char s_bitsError[] __asm__("s_099f5010");

int CGdbContentPointIterator::get_lbits(const unsigned char *data, int position, int count)
{
    int end = position + count;
    int last = (end - 1) >> 3;
    int value = position >> 3;
    last -= value;
    int shift = -end & 7;
    const unsigned char *bytes = data + value;
    switch (last) {
    case 0:
        return static_cast<unsigned>(*bytes & (255 >> (position & 7))) >> shift;
    case 1:
        value = (*bytes++ & (255 >> (position & 7))) << (8 - shift);
        return value + (static_cast<unsigned>(*bytes) >> shift);
    case 2:
        value = (*bytes++ & (255 >> (position & 7))) << (16 - shift);
        value += *bytes++ << (8 - shift);
        return value + (static_cast<unsigned>(*bytes) >> shift);
    case 3:
        value = (*bytes++ & (255 >> (position & 7))) << (24 - shift);
        value += *bytes++ << (16 - shift);
        value += *bytes++ << (8 - shift);
        return value + (static_cast<unsigned>(*bytes) >> shift);
    case 4:
        value = (*bytes++ & (255 >> (position & 7))) << (32 - shift);
        value += *bytes++ << (24 - shift);
        value += *bytes++ << (16 - shift);
        value += *bytes++ << (8 - shift);
        return value + (static_cast<unsigned>(*bytes) >> shift);
    default:
        GN_LIGHT_ASSERT(false, &traceGetBits, GnError, 1235, s_false, (s_bitsError));
        return 0;
    }
}

int CGdbContentPointIterator::readExtra()
{
    int value;
    switch (m_extraBits) {
    case 8:
        value = static_cast<signed char>(*m_nextExtra++);
        return value;
    case 16:
        value = static_cast<signed char>(*m_nextExtra++);
        value = value << 8 | *m_nextExtra++;
        return value;
    case 24:
        value = static_cast<signed char>(*m_nextExtra++);
        value = value << 8 | *m_nextExtra++;
        value = value << 8 | *m_nextExtra++;
        return value;
    case 32:
        value = static_cast<signed char>(*m_nextExtra++);
        value = value << 8 | *m_nextExtra++;
        value = value << 8 | *m_nextExtra++;
        value = value << 8 | *m_nextExtra++;
        return value;
    default: {
        int byte = m_extraByte;
        signed char rest = m_extraRest;
        if (rest <= 0) {
            byte = *m_nextExtra++;
            rest = 8;
        }
        rest -= m_extraBits;
        value = byte & m_extraMask;
        m_extraRest = rest;
        byte >>= m_extraBits;
        m_extraByte = byte;
        if (value & m_extraSign)
            value -= m_extraMask + 1;
        return value;
    }
    }
}
