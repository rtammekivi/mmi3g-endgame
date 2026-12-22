/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CTrailResultC1ERKS_=0x081ddb34 _ZN11CMostHandleC1Ev=0x08defd08 _ZN15CNavSegmentListC1Ev=0x081b030c _ZN15CNavSegmentListaSERKS_=0x081b03bc __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceNavTrailMgtCtrl.h"

CTrailResult::CTrailResult(const CTrailResult &other)
{
    m_handle = other.m_handle;
    m_position = other.m_position;
    m_trail = other.m_trail;
    m_count = other.m_count;
    m_total = other.m_total;
    m_state = other.m_state;
}
