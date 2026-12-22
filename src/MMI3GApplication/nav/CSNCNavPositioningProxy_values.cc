/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGpsReceptionC1Ev=0x081d59d4 _ZN13CPositionInfoC1Ev=0x081d5a9c _ZN12CWgsPositionC1Ev=0x081d5bcc _ZN14CPositionNamesC1Ev=0x081d5cdc _ZN15CNavSegmentListC1Ev=0x081b030c */
#include "CNavDevicePositioningCtrl.h"

CGpsReception::CGpsReception() : m_fix(0), m_visible(0), m_used(0), m_accuracy(0)
{
}

bool CGpsReception::operator==(const CGpsReception &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_fix == other.m_fix;
        if (equal)
            equal = m_visible == other.m_visible;
        if (equal)
            equal = m_used == other.m_used;
        if (equal)
            equal = m_accuracy == other.m_accuracy;
    }
    return equal;
}

CPositionInfo::CPositionInfo()
    : m_quality(0), m_longitude(0), m_latitude(0), m_height(0), m_heading(0), m_country(0), m_state(0), m_city(0), m_district(0), m_street(0), m_crossing(0)
{
}

bool CPositionInfo::operator==(const CPositionInfo &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_quality == other.m_quality;
        if (equal)
            equal = m_longitude == other.m_longitude;
        if (equal)
            equal = m_latitude == other.m_latitude;
        if (equal)
            equal = m_height == other.m_height;
        if (equal)
            equal = m_heading == other.m_heading;
        if (equal)
            equal = m_country == other.m_country;
        if (equal)
            equal = m_state == other.m_state;
        if (equal)
            equal = m_city == other.m_city;
        if (equal)
            equal = m_district == other.m_district;
        if (equal)
            equal = m_street == other.m_street;
        if (equal)
            equal = m_crossing == other.m_crossing;
    }
    return equal;
}

CWgsPosition::CWgsPosition() : m_heading(0), m_longitude(0), m_latitude(0), m_state(0), m_quality(0)
{
}

CGpsStatus &CGpsStatus::operator=(const CGpsStatus &other)
{
    if (&other != this) {
        m_fix = other.m_fix;
        m_visible = other.m_visible;
        m_used = other.m_used;
        m_hdop = other.m_hdop;
        m_vdop = other.m_vdop;
        m_pdop = other.m_pdop;
        m_time = other.m_time;
    }
    return *this;
}

CPositionNames::CPositionNames()
    : m_longitude(0), m_latitude(0), m_heading(0), m_country(0), m_state(0), m_city(0), m_district(0), m_street(0), m_crossing(0)
{
}
