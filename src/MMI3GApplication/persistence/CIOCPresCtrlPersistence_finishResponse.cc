/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "CIOCPresCtrlDevices.h"

void CIOCPresCtrlPersistence::finishResponse()
{
    m_key = -1;
    m_id = -1;
    m_value = -1;
    m_text.truncate(0);
    m_data.resize(0, 0);
    m_operation = 0;
}
