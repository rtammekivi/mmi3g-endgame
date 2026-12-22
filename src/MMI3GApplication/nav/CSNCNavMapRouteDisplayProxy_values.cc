/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CDisplayedSegmentsC1ERKS_=0x081db058 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN11CMostHandleC1Ev=0x08defd08 _ZN15CHBLogdevStreamaSERKS_=0x08df096c __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceMapRouteDisplayCtrl.h"

CDisplayedSegments::CDisplayedSegments(const CDisplayedSegments &other) : m_segments(256), m_changes(256)
{
    m_segments = other.m_segments;
    m_handle = other.m_handle;
    m_changes = other.m_changes;
    m_count = other.m_count;
    m_mode = other.m_mode;
    m_state = other.m_state;
}
