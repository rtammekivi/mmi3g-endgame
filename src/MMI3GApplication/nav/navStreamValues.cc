/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CNavValueBaseC2Ev=0x09374574 _ZN17CNavManeuverValueC1Ev=0x08e3ccb4 _ZTV17CNavManeuverValue=0x09869fc0 _ZN17CNavDateTimeValueC1Ev=0x08e3e8a4 _ZTV17CNavDateTimeValue=0x0986a130 _ZN13CNavDateValueC1Ev=0x08e3eb80 _ZTV13CNavDateValue=0x0986a148 _ZN13CNavTimeValueC1Ev=0x08e3f27c _ZTV13CNavTimeValue=0x0986a1a0 */
#include "navStreamValues.h"

CNavManeuverValue::CNavManeuverValue()
    : m_kind(2), m_width(10), m_height(10), m_angle(0), m_type(0), m_level(0)
{
}

bool CNavManeuverValue::write(CNavDataBuffer &buffer) const
{
    buffer.writeByte(m_kind);
    buffer.writeByte(m_width);
    buffer.writeByte(m_height);
    writeSignedShort(&buffer, m_angle);
    buffer.writeByte(m_type);
    writeSignedByte(&buffer, m_level);
    return true;
}

CNavDateTimeValue::CNavDateTimeValue()
    : m_validParam(0), m_year(0), m_month(1), m_day(1), m_hour(0), m_minute(0), m_second(0), m_13(0), m_14(0), m_15(0), m_16(0), m_17(0), m_18(0), m_19(0)
{
}

bool CNavDateTimeValue::write(CNavDataBuffer &buffer) const
{
    buffer.writeShort(m_validParam);
    buffer.writeShort(m_year);
    buffer.writeByte(m_month);
    buffer.writeByte(m_day);
    buffer.writeByte(m_hour);
    buffer.writeByte(m_minute);
    buffer.writeByte(m_second);
    writeSignedByte(&buffer, m_13);
    writeSignedByte(&buffer, m_14);
    writeSignedByte(&buffer, m_15);
    writeSignedByte(&buffer, m_16);
    writeSignedByte(&buffer, m_17);
    writeSignedByte(&buffer, m_18);
    buffer.writeByte(m_19);
    return true;
}

CNavDateValue::CNavDateValue()
    : m_year(0), m_month(1), m_day(1)
{
}

bool CNavDateValue::write(CNavDataBuffer &buffer) const
{
    buffer.writeShort(m_year);
    buffer.writeByte(m_month);
    buffer.writeByte(m_day);
    return true;
}

CNavTimeValue::CNavTimeValue()
    : m_hour(0), m_minute(0), m_second(0)
{
}

bool CNavTimeValue::write(CNavDataBuffer &buffer) const
{
    buffer.writeByte(m_hour);
    buffer.writeByte(m_minute);
    buffer.writeByte(m_second);
    return true;
}
