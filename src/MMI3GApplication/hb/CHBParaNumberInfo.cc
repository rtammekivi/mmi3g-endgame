/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CHBParaNumberInfo.h"

void CHBParaNumberInfo::setDefaultRange(int type)
{
    switch (type) {
    case NUMBER_UINT8:
        m_min.m_uint8 = 0;
        m_max.m_uint8 = 0xff;
        break;
    case NUMBER_INT8:
        m_min.m_int8 = -128;
        m_max.m_int8 = 127;
        break;
    case NUMBER_UINT16:
        m_min.m_uint16 = 0;
        m_max.m_uint16 = 0xffff;
        break;
    case NUMBER_INT16:
        m_min.m_int16 = -32768;
        m_max.m_int16 = 32767;
        break;
    case NUMBER_UINT32:
        m_min.m_uint32 = 0;
        m_max.m_uint32 = 0xffffffff;
        break;
    case NUMBER_INT32:
        m_min.m_int32 = 0x80000000;
        m_max.m_int32 = 0x7fffffff;
        break;
    }
}

int CHBParaNumberInfo::setRange(signed char min, signed char max)
{
    int changed = 0;
    int maxInRange = isInRange(max);
    if (isInRange(min) && maxInRange) {
        m_max.m_int8 = max;
        m_min.m_int8 = min;
        changed = 1;
    }
    return changed;
}

int CHBParaNumberInfo::setRange(unsigned char min, unsigned char max)
{
    int changed = 0;
    int maxInRange = isInRange(max);
    if (isInRange(min) && maxInRange) {
        m_max.m_uint8 = max;
        m_min.m_uint8 = min;
        changed = 1;
    }
    return changed;
}

int CHBParaNumberInfo::setRange(short min, short max)
{
    int changed = 0;
    int maxInRange = isInRange(max);
    if (isInRange(min) && maxInRange) {
        m_max.m_int16 = max;
        m_min.m_int16 = min;
        changed = 1;
    }
    return changed;
}

int CHBParaNumberInfo::setRange(unsigned short min, unsigned short max)
{
    int changed = 0;
    int maxInRange = isInRange(max);
    if (isInRange(min) && maxInRange) {
        m_max.m_uint16 = max;
        m_min.m_uint16 = min;
        changed = 1;
    }
    return changed;
}

int CHBParaNumberInfo::setRange(int min, int max)
{
    int changed = 0;
    int maxInRange = isInRange(max);
    if (isInRange(min) && maxInRange) {
        m_max.m_int32 = max;
        m_min.m_int32 = min;
        changed = 1;
    }
    return changed;
}

int CHBParaNumberInfo::setRange(unsigned min, unsigned max)
{
    int changed = 0;
    int maxInRange = isInRange(max);
    if (isInRange(min) && maxInRange) {
        m_max.m_uint32 = max;
        m_min.m_uint32 = min;
        changed = 1;
    }
    return changed;
}

unsigned CHBParaNumberInfo::size() const
{
    switch (m_type) {
    case NUMBER_UINT8:
        return 1;
    case NUMBER_INT8:
        return 1;
    case NUMBER_UINT16:
        return 2;
    case NUMBER_INT16:
        return 2;
    case NUMBER_UINT32:
        return 4;
    case NUMBER_INT32:
        return 4;
    }
    return 0;
}
