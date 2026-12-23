/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c */
#include "CGdbContentPointIterator.h"

int CGdbContentPointIterator::getAverageExtra() const
{
    const unsigned char *data = m_extras;
    int sum = 0;
    if (m_extraBits == 0 || ((m_pointAmount == 0) | (data == 0)) != 0)
        return 0;
    switch (m_extraBits) {
    case 8:
        for (unsigned short i = 0; i < m_pointAmount; i++)
            sum += static_cast<signed char>(*data++);
        break;
    case 16:
        for (unsigned short i = 0; i < m_pointAmount; i++) {
            int value = static_cast<signed char>(*data++);
            value = value << 8 | *data++;
            sum += value;
        }
        break;
    case 24:
        for (unsigned short i = 0; i < m_pointAmount; i++) {
            int value = static_cast<signed char>(*data++);
            value = value << 8 | *data++;
            value = value << 8 | *data++;
            sum += value;
        }
        break;
    case 32:
        for (unsigned short i = 0; i < m_pointAmount; i++) {
            int value = static_cast<signed char>(*data++);
            value = value << 8 | *data++;
            value = value << 8 | *data++;
            value = value << 8 | *data++;
            sum += value;
        }
        break;
    default: {
        int bits = m_extraBits;
        unsigned char lastIndex = 7 / bits;
        unsigned char rest = 0;
        for (unsigned short i = 0; i < m_pointAmount; i++) {
            if (!(i & lastIndex))
                rest = *data++;
            int value = rest & ((1 << bits) - 1);
            if (value & m_extraSign)
                value = value - m_extraMask - 1;
            rest >>= bits;
            sum += value;
        }
    }
    }
    return (sum << 8) / m_pointAmount;
}
