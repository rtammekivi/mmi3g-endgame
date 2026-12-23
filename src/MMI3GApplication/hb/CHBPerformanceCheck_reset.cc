/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CHBPerformanceCheckC1Ev=0x09244ae4 _ZN19CHBPerformanceCheckD1Ev=0x09244b84 */
#include "CHBPerformanceCheck.h"

CHBPerformanceCheck::CHBPerformanceCheck()
    : m_process(0), m_thread(0), m_kind(REAL_TIME), m_state(IDLE), m_start(0), m_total(0), m_limit(0), m_clock(0)
{
    openClock();
}

CHBPerformanceCheck::~CHBPerformanceCheck()
{
    m_process = 0;
    m_thread = 0;
    m_kind = REAL_TIME;
    m_state = IDLE;
    m_start = 0;
    m_total = 0;
    m_limit = 0;
    m_clock = 0;
}
