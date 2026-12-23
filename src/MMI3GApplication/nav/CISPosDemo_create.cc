/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc _ZN15CISPosDemoRouteC1Ev=0x08ee7294 _ZN10CISPosDemoC1Ev=0x08ee760c __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern UInt16 defaultPeriod __asm__("d_09a5b28a");

CISPosDemo::CISPosDemo()
    : m_isActive(0), m_mark(-1), m_wait(300), m_counter(0), m_guidanceTime(0), m_speed(0.0f), m_596(0), m_targetSpeed(0),
      m_isConnected(0), m_factor(3.0f), m_isLeavingCountry(0), m_period(defaultPeriod / 10), m_direction(0), m_isStarted(0)
{
}
