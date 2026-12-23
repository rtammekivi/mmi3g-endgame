/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12SNavPositionC1Ev=0x08f3e364 __movstrSI12_i4=0x0804d180 */
#include "SotMatchMessage.h"

extern const SNavPoint noPoint __asm__("d_0943586c");

SNavPosition::SNavPosition()
{
    *(SNavPoint *)&m_longitude = noPoint;
    m_time = 0;
    m_segment = 0;
    m_isReverse = 0;
    m_matched = noPoint;
    m_matchedSegment = 0;
    m_ticks = 0;
    m_rightTicks = 0;
    m_leftTicks = 0;
    m_52 = 0;
    m_country = 0;
    m_region = 0;
    m_60 = 0;
    m_speed = 0;
    m_68 = 0;
    m_heading = 0;
    m_flags = 0;
    m_number = 0;
    m_isSimulated = 0;
    m_isReversed = 0;
}

SNavPosition &SNavPosition::operator=(const SNavPosition &other)
{
    if (this != &other) {
        *(SNavPoint *)&m_longitude = *(const SNavPoint *)&other.m_longitude;
        m_time = other.m_time;
        m_segment = other.m_segment;
        m_isReverse = other.m_isReverse;
        m_matched = other.m_matched;
        m_matchedSegment = other.m_matchedSegment;
        m_ticks = other.m_ticks;
        m_rightTicks = other.m_rightTicks;
        m_leftTicks = other.m_leftTicks;
        m_52 = other.m_52;
        m_country = other.m_country;
        m_region = other.m_region;
        m_60 = other.m_60;
        m_68 = other.m_68;
        m_heading = other.m_heading;
        m_speed = other.m_speed;
        m_68 = other.m_68;
        m_flags = other.m_flags;
        m_number = other.m_number;
        m_isSimulated = other.m_isSimulated;
        m_isReversed = other.m_isReversed;
    }
    return *this;
}
