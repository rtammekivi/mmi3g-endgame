/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CIOCPresCtrlDevices.h"

void CIOCPresCtrlLinDevices::resetRequest()
{
    m_key = -1;
    m_operation = 0;
    m_expected = 0;
    m_received = 0;
}
