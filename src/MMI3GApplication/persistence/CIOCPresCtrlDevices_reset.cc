/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CIOCPresCtrlDevices.h"

void CIOCPresCtrlFront::resetRequest()
{
    m_key = -1;
    m_operation = 0;
}

void CIOCPresCtrlGW::resetRequest()
{
    m_key = -1;
    m_operation = 0;
}

void CIOCPresCtrlOnOff::resetRequest()
{
    m_key = -1;
    m_operation = 0;
}
