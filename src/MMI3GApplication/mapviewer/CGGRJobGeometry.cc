/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CGGRTileCounters=0x09a0e09c _ZN16CGGRTileCountersC1Ev=0x09320674 _ZN12CGGRCountersC2Ev=0x09320a60 */
#include "CGGRJobGeometry.h"

CGGRTileCounters::CGGRTileCounters()
{
    for (int i = 0; i < 3; i++) {
        m_first[i] = 0;
        m_last[i] = 0;
        m_offset[i] = 0;
        m_count[i] = 0;
    }
}

void CGGRTileCounters::moveOffsets(int distance)
{
    for (int i = 0; i < 3; i++)
        m_offset[i] += distance;
}
