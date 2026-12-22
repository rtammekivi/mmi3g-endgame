/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CWaypointGuidanceC1Ev=0x081de820 */
#include "CNavDeviceWPNavigationCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char proxyFile[] __asm__("s_0940fabc");

CWaypointEntry &CWaypointEntry::operator=(const CWaypointEntry &other)
{
    if (&other != this) {
        m_name = other.m_name;
        m_position = other.m_position;
    }
    return *this;
}

CWaypointGuidance::CWaypointGuidance() : m_distance(0), m_direction(0), m_time(0), m_speed(0), m_state(0)
{
}

void copyWaypoints(CWaypointPosition *destination, const CWaypointPosition *source, int count)
{
    if ((destination == 0 || source == 0 || count < 0) != 0) {
        hbAssertFailed(51, proxyFile);
        return;
    }
    while (count-- > 0)
        destination[count] = source[count];
}
