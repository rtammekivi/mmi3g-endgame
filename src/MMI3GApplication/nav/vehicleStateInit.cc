/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-optimize-sibling-calls -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN6CRGIPDC1Ev=0x0829a2a4 memset=0x0804b7cc _ZN9CNavPointC1Ev=0x082c30d4 _ZN8CRGMutexC1Ev=0x0829a228 _ZN13CRGIPDMonitorC1EP6CRGIPD=0x082cc6e4 */
#include "CRGIPD.h"

CRGIPD::CRGIPD()
    : m_8(0), m_mode(0), m_running(0), m_twid(0), m_position(), m_dataVersion(-1), m_isDemoDone(0), m_corridorWait(0), m_isReady(1),
      m_speed(0), m_pause(0), m_lookahead(0), m_monitor(0), m_activeMonitor(0)
{
    memset(&m_message, 0, sizeof(m_message));
    memset(&m_match, 0, sizeof(m_match));
    memset(&m_position, 0, sizeof(m_position));
    m_demo.init();
    m_way.init();
    m_ends.init();
    m_period.m_maximum = 10000;
    m_period.m_percent = 100;
    m_period.m_minimum = 1;
    m_monitor = new CRGIPDMonitor(this);
    resetMonitor();
}
