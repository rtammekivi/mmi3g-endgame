/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGTmcShmDevCtrl.h"

extern const char s_configuration[] __asm__("s_093e6d68");

void CTmcWindowConfiguration::toString(CHBString &text) const
{
    text.format(s_configuration, m_bitmask, m_halfSideLength, m_interval, (m_enableDistanceFilter || false) ? 1 : 0);
}
