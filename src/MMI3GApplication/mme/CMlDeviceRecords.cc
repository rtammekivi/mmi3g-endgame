/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CMlDeviceIdentityC1Ev=0x085f720c _ZN20CMlDeviceDescriptionC1Ev=0x085f72a0 _ZN13CMlDeviceNameC1Ev=0x085f7474 _ZN14CMlDeviceTextsC1Ev=0x085f74f8 */
#include "CMlDeviceRecords.h"

CMlDeviceIdentity::CMlDeviceIdentity()
    : m_0(0), m_4(0), m_8(0), m_12(0), m_16(0), m_20(false), m_24(0), m_28(0)
{
}

CMlDeviceDescription::CMlDeviceDescription()
    : m_0(0), m_4(0), m_8(0), m_12(0), m_16(0), m_20(false), m_24(0), m_28(0), m_32(false), m_33(false), m_34(false)
{
}

CMlDeviceName::CMlDeviceName()
    : m_0(0), m_4(0), m_8(0), m_12(false), m_16(0)
{
}

CMlDeviceTexts::CMlDeviceTexts()
    : m_0(0), m_4(0), m_8(0), m_12(false), m_16(0)
{
}

CMlDeviceTexts &CMlDeviceTexts::operator=(const CMlDeviceTexts &texts)
{
    if (&texts != this) {
        m_0 = texts.m_0;
        m_4 = texts.m_4;
        m_8 = texts.m_8;
        m_12 = texts.m_12;
        m_16 = texts.m_16;
        m_20 = texts.m_20;
        m_24 = texts.m_24;
        m_28 = texts.m_28;
        m_32 = texts.m_32;
        m_36 = texts.m_36;
        m_40 = texts.m_40;
    }
    return *this;
}
