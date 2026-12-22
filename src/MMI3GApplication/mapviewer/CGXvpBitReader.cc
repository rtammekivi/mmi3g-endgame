/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGXvpParser.h"

unsigned int CGXvpBitReader::read(unsigned int count)
{
    unsigned int value = 0;
    while (count) {
        int bits = *m_cursor;
        unsigned int available = 8 - m_bit;
        if (available <= count) {
            m_cursor++;
            m_bit = 0;
            count -= available;
        } else {
            bits = (unsigned char)(bits >> (available - count));
            m_bit += count;
            available = count;
            count = 0;
        }
        bits &= ~(255 << available);
        value = value << available | bits;
    }
    return value;
}

int CGXvpBitReader::readSigned(int count)
{
    int value = read(count);
    int sign = 1 << (count - 1);
    if (value & sign)
        value |= -1 << count;
    return value;
}

int CGXvpBitReader::readWord()
{
    if (m_bit) {
        m_cursor++;
        m_bit = 0;
    }
    int value = m_cursor[1] | m_cursor[0] << 8;
    m_cursor += 2;
    return value;
}
