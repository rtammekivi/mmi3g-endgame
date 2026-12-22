/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBString.h"

class CMostDeviceInfo {
public:
    CMostDeviceInfo &operator=(const CMostDeviceInfo &info) __asm__("FUN_087366bc");
    bool operator==(const CMostDeviceInfo &info) const __asm__("FUN_08736730");

private:
    int m_0;
    int m_4;
    unsigned char m_8;
    CHBString m_12;
};

CMostDeviceInfo &CMostDeviceInfo::operator=(const CMostDeviceInfo &info)
{
    if (&info != this) {
        m_0 = info.m_0;
        m_4 = info.m_4;
        m_8 = info.m_8;
        m_12 = info.m_12;
    }
    return *this;
}

bool CMostDeviceInfo::operator==(const CMostDeviceInfo &info) const
{
    bool equal = true;
    if (this != &info) {
        equal = m_0 == info.m_0;
        if (equal)
            equal = m_4 == info.m_4;
        if (equal)
            equal = m_8 == info.m_8;
        if (equal)
            equal = m_12 == info.m_12;
    }
    return equal;
}
