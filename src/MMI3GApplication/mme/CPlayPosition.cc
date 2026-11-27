/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

CPlayPosition &CPlayPosition::operator=(const CPlayPosition &position)
{
    if (&position != this) {
        m_id = position.m_id;
        m_time = position.m_time;
    }
    return *this;
}
