/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHddMgrJob.h"

unsigned long long elapsedTime(unsigned long long start) __asm__("FUN_08096730");

extern const CHBTraceInfo traceTimeout __asm__("d_09cdfbf0");
extern const char s_noTimeLeft[] __asm__("s_09553b50");
extern const char s_noTimeForOperation[] __asm__("s_09553b84");

int CTimeoutHandler::isTimeLeft()
{
    if (m_active == 1) {
        unsigned long long elapsed = elapsedTime(m_start);
        if (elapsed >= m_timeout) {
            CHBTrace trace(&traceTimeout);
            trace.warning(s_noTimeLeft, m_timeout, elapsed);
            m_active = 0;
        }
    }
    return m_active;
}

int CTimeoutHandler::isTimeLeft(unsigned milliseconds)
{
    if (m_active == 1) {
        unsigned long long elapsed = elapsedTime(m_start);
        unsigned long long operation = (unsigned long long)milliseconds * 1000000;
        if (elapsed + operation >= m_timeout) {
            CHBTrace trace(&traceTimeout);
            trace.warning(s_noTimeForOperation, m_timeout, elapsed, operation);
            m_active = 0;
        }
    }
    return m_active;
}
