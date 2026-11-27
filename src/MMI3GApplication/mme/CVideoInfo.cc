/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPMMETracksessionManager.h"

CVideoInfo &CVideoInfo::operator=(const CVideoInfo &info)
{
    if (&info != this) {
        m_name = info.m_name;
        m_width = info.m_width;
        m_height = info.m_height;
        m_system = info.m_system;
        m_format = info.m_format;
    }
    return *this;
}
