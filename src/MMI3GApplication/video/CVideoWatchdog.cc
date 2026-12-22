/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CVideoWatchdogC1Ev=0x0842f0e8 _ZN14CVideoWatchdogaSERKS_=0x08430c6c */
#include "CVideoConnection.h"

CVideoWatchdog::CVideoWatchdog() : m_id(0), m_enabled(0), m_timeout(0), m_period(0)
{
}

CVideoWatchdog &CVideoWatchdog::operator=(const CVideoWatchdog &other)
{
    m_id = other.m_id;
    m_enabled = other.m_enabled;
    m_timeout = other.m_timeout;
    m_period = other.m_period;
    return *this;
}
