/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo traceTimerEvent __asm__("d_09d021b8");
extern const char sStandByTimer[] __asm__("s_096ac250");
extern const char sOff1Timer[] __asm__("s_096ac284");
extern const char sOff2Timer[] __asm__("s_096ac2b4");
extern const char sPowerDownDelayTimer[] __asm__("s_096ac2e4");
extern const char sOff2PowerDownDelayTimer[] __asm__("s_096ac320");
extern const char sTransportModeTimer[] __asm__("s_096ac360");
extern const char sMostShutdownTimer[] __asm__("s_096ac398");
extern const char sRBDTimer[] __asm__("s_096ac3d0");
extern const char sCriticalVoltageTimer[] __asm__("s_096ac400");
extern const char sMmeBusyTimer[] __asm__("s_096ac43c");

void traceTimerExpired(int timer, int a, int b) __asm__("FUN_09027960");
void traceEvent(int event, int a, int b) __asm__("FUN_09027864");

void COnOffFSMHandler::processTimerEvent(const CSGEvent &ev)
{
    CHBTrace trace(&traceTimerEvent);
    if (*ev.timer == m_standbyTimer) {
        trace.info(sStandByTimer);
        m_standbyTimer.stop();
        traceTimerExpired(1, 0, 0);
        traceEvent(2, 0, 0);
        m_data.f88ee40c(2);
    } else if (*ev.timer == m_off1Timer) {
        trace.info(sOff1Timer);
        m_off1Timer.stop();
        traceTimerExpired(2, 0, 0);
        traceEvent(12, 0, 0);
        m_data.f88ee40c(12);
        m_onOffDevCtrl->fbbe0(1);
    } else if (*ev.timer == m_off2Timer) {
        trace.info(sOff2Timer);
        m_off2Timer.stop();
        traceTimerExpired(3, 0, 0);
        traceEvent(24, 0, 0);
        m_data.f88ee40c(24);
        m_onOffDevCtrl->fbbe0(2);
    } else if (*ev.timer == m_powerDownDelayTimer) {
        trace.info(sPowerDownDelayTimer);
        m_powerDownDelayTimer.stop();
        traceTimerExpired(4, 0, 0);
        traceEvent(33, 0, 0);
        m_data.f88ee40c(33);
    } else if (*ev.timer == m_off2PowerDownDelayTimer) {
        trace.info(sOff2PowerDownDelayTimer);
        m_off2PowerDownDelayTimer.stop();
        traceTimerExpired(5, 0, 0);
        traceEvent(33, 0, 0);
        m_data.f88ee40c(33);
        m_onOffDevCtrl->fbbe0(2);
    } else if (*ev.timer == m_transportModeTimer) {
        trace.info(sTransportModeTimer);
        m_transportModeTimer.stop();
        traceTimerExpired(6, 0, 0);
        traceEvent(24, 0, 0);
        m_data.f88ee40c(24);
    } else if (*ev.timer == m_timer210) {
        trace.info(sMostShutdownTimer);
        m_timer210.stop();
        traceTimerExpired(8, 0, 0);
        f2d0c();
    } else if (*ev.timer == m_timer220) {
        trace.info(sRBDTimer);
        m_timer220.stop();
        traceTimerExpired(9, 0, 0);
        traceEvent(16, 0, 0);
        processEvent(16);
    } else if (*ev.timer == m_timer230) {
        trace.info(sCriticalVoltageTimer);
        m_timer230.stop();
        traceTimerExpired(10, 0, 0);
        criticalShutdownInProgress(m_290);
        traceEvent((unsigned char)m_290, 0, 0);
        m_data.f88ee40c(m_290);
    } else if (*ev.timer == m_mmeBusyTimer) {
        trace.info(sMmeBusyTimer);
        writeStartShutdownPersistence();
    }
}
