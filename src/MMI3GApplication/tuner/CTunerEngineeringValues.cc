/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/tuner -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN15CTunerBandLimitC1ERKa=0x08f6c8f4 */
#include "CMostProperty.h"

struct CTunerQuality {
    bool operator==(const CTunerQuality &other) const __asm__("FUN_08f6c436");
    int m_0;
    unsigned char m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned char m_24;
    unsigned char m_25;
    unsigned char m_26;
    unsigned short m_28;
};

bool CTunerQuality::operator==(const CTunerQuality &other) const
{
    if (this == &other)
        return true;
    bool same = m_0 == other.m_0;
    if (same)
        same = m_4 == other.m_4;
    if (same)
        same = m_8 == other.m_8;
    if (same)
        same = m_12 == other.m_12;
    if (same)
        same = m_16 == other.m_16;
    if (same)
        same = m_20 == other.m_20;
    if (same)
        same = m_24 == other.m_24;
    if (same)
        same = m_25 == other.m_25;
    if (same)
        same = m_26 == other.m_26;
    if (same)
        same = m_28 == other.m_28;
    return same;
}

struct CTunerSelection {
    CTunerSelection &operator=(const CTunerSelection &other) __asm__("FUN_08f6c57e");
    int m_0;
    int m_4;
    unsigned char m_8;
};

CTunerSelection &CTunerSelection::operator=(const CTunerSelection &other)
{
    if (&other != this) {
        m_0 = other.m_0;
        m_4 = other.m_4;
        m_8 = other.m_8;
    }
    return *this;
}

struct CTunerRawData {
    CTunerRawData &operator=(const CTunerRawData &other) __asm__("FUN_08f6c884");
    bool operator==(const CTunerRawData &other) const __asm__("FUN_08f6c8b8");
    int m_id;
    unsigned char m_tuner;
    CMostPayload m_data;
};

bool operator==(const CMostPayload &a, const CMostPayload &b) __asm__("FUN_0807d8e4");

CTunerRawData &CTunerRawData::operator=(const CTunerRawData &other)
{
    if (&other != this) {
        m_id = other.m_id;
        m_tuner = other.m_tuner;
        m_data = other.m_data;
    }
    return *this;
}

bool CTunerRawData::operator==(const CTunerRawData &other) const
{
    if (this == &other)
        return true;
    bool same = m_id == other.m_id;
    if (same)
        same = m_tuner == other.m_tuner;
    if (same)
        same = m_data == other.m_data;
    return same;
}

struct CTunerBandLimit {
    CTunerBandLimit(const signed char &tuner);
    signed char m_tuner;
    signed char m_1;
    signed char m_2;
    signed char m_3;
    signed char m_4;
    signed char m_5;
    signed char m_6;
    signed char m_7;
    signed char m_8;
};

CTunerBandLimit::CTunerBandLimit(const signed char &tuner)
    : m_tuner(tuner), m_1(-1), m_2(-1), m_3(-1), m_4(-1), m_5(-1), m_6(-1), m_7(-1), m_8(-1)
{
}
