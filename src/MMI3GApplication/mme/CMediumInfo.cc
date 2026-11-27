/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CMediumInfo.h"

CMediumInfo &CMediumInfo::operator=(const CMediumInfo &m)
{
    if (&m != this) {
        m_key = m.m_key;
        m_fullId = m.m_fullId;
        m_mediaType = m.m_mediaType;
        m_name = m.m_name;
        m_24 = m.m_24;
        m_28[0] = m.m_28[0];
        m_28[1] = m.m_28[1];
        m_28[2] = m.m_28[2];
        m_28[3] = m.m_28[3];
        m_deviceType = m.m_deviceType;
        m_slotType = m.m_slotType;
        m_52 = m.m_52;
    }
    return *this;
}
