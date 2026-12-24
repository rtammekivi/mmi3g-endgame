/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CSensorPhalanx.h"

void countWatchdog(const char *text) __asm__("FUN_08e791f4");

enum { DATA_TIMEOUT = 500, WATCHDOG_TIMEOUT = 3000, FIX_TIMEOUT = 30000 };

extern const char textNoData[] __asm__("s_09a1c074");
extern const char textDataWatchdog[] __asm__("s_09a1c084");
extern const char textFixWatchdog[] __asm__("s_09a1c0b0");

void CSensorGps::checkTimeout()
{
    if (m_isValid && sensorPhalanx()->clock() - m_lastClock > DATA_TIMEOUT) {
        invalidate();
        m_isValid = 0;
        sensorPhalanx()->trace(TRACE_IMPORTANT, textNoData);
    }
    if (sensorPhalanx()->clock() - m_lastClock > WATCHDOG_TIMEOUT) {
        if (m_lastClock != 0 && m_watchdogCount <= 2) {
            countWatchdog(textDataWatchdog);
            m_watchdogCount++;
        }
        m_lastClock = sensorPhalanx()->clock();
    } else if (sensorPhalanx()->clock() - m_fixClock > FIX_TIMEOUT) {
        countWatchdog(textFixWatchdog);
        m_fixClock = sensorPhalanx()->clock();
    }
}
