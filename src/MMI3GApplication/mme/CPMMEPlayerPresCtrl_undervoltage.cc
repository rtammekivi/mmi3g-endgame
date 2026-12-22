/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12SDriveStatusC1ERKS_=0x08f6f90c _ZN12SDriveStatusD1Ev=0x08f6f8d8 */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo traceUndervoltage __asm__("d_09cf8360");
extern const char sNewUndervoltage[] __asm__("s_095edd84");
extern const char sNotConnected[] __asm__("s_095ed544");
extern const char sStopTimer[] __asm__("s_095edda0");
extern const char sStartTimer[] __asm__("s_095ed56c");
extern const unsigned short retryIntervalUnknown __asm__("s_095ffe06");
extern const int timerForever __asm__("s_093d7ab4");

enum { VALUE_VALID = 2 };
enum { DRIVESTATE_UNKNOWN = 0 };

void CPMMEPlayerPresCtrl::onUndervoltage(const SDriveEvent &event)
{
    CHBTrace trace(&traceUndervoltage);
    if (event.id == 0xc0000006) {
        if (m_7d8 && m_7d8->m_c8 == VALUE_VALID) {
            m_undervoltage = m_7d8->driveStatus().m_0;
            trace.info(sNewUndervoltage, m_undervoltage);
            int validity = m_290->m_dc;
            const SDriveStatus &status = m_290->driveStatus();
            if (validity == VALUE_VALID && status.m_4 == DRIVESTATE_UNKNOWN) {
                trace.warning(sNotConnected);
                if (m_undervoltage) {
                    trace.info(sStopTimer);
                    m_retryTimer.stop();
                } else {
                    trace.info(sStartTimer);
                    m_retryTimer.start(retryIntervalUnknown, timerForever);
                }
            }
        }
    }
}
