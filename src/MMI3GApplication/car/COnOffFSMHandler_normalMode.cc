/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"
#include "keyless.h"

extern const CHBTraceInfo traceDfd0c __asm__("d_09d02158");
extern const char sNormalModeNewState[] __asm__("s_096aadb4");
extern const char sTerminal15State[] __asm__("s_096aadfc");
extern const char sQueuingClamp[] __asm__("s_096aae3c");
extern const char sStandByTimerStop[] __asm__("s_096aae74");
extern const char sStandByTimerStart[] __asm__("s_096aae8c");
extern const char sShutdownQueued[] __asm__("s_096aaeb4");
extern const char sSystemStateChange[] __asm__("s_096aad74");

static inline int either(int a, int b) { return a | b; }

void traceSystemState(unsigned char state, int a, int b) __asm__("FUN_09027864");

void COnOffFSMHandler::setSystemStateChangeInNormalMode(int newState)
{
    CHBTrace trace(&traceDfd0c);
    trace.info(sNormalModeNewState, newState);
    int state = newState;
    int powerState = m_owner->m_powerInfo.powerState();
    (void)&powerState;
    trace.info(sTerminal15State, m_19c, powerState);
    updateSystemFlags(newState);
    onOffLogEvent(newState, powerState, m_1a8 ? m_1a4 : -1);
    if (newState == EventWokeWithoutKey) {
        if (!m_1a8) {
            m_1ac = 1;
            return;
        }
        if (!m_1a4 || m_1a0 || powerState == 1)
            return;
        keylessStart = 1;
        newState = state = 1;
    }
    if (!m_1a8 && either(newState == 6, newState == 4)) {
        trace.info(sQueuingClamp, newState);
        m_1ac = 1;
        return;
    }
    switch (newState) {
    case 6:
        if (!m_1a4) {
            if (m_vehicleModelD3)
                m_displayState = 0;
            state = 32;
            m_198 = 4;
        } else if (powerState != 1) {
            state = 1;
            m_displayState = 1;
            m_198 = 1;
        }
        m_standbyTimer.stop();
        trace.info(sStandByTimerStop);
        traceTimerStop(1, 0, 0);
        m_data.setShutdownInProgress(0);
        m_data.setStandbyNoMostIsEnabled(1);
        break;
    case 7:
        if (powerState == 5) {
            state = 31;
            m_198 = 3;
        } else if (m_standbyValue) {
            m_standbyTimer.start(m_standbyValue, 1);
            trace.info(sStandByTimerStart, m_standbyValue);
            traceTimerStart(1, m_standbyValue, 0, 0);
        }
        break;
    case 4:
        m_data.setShutdownInProgress(0);
        if (!m_1a4 && !m_19c) {
            state = 31;
            m_198 = 3;
        } else {
            state = 1;
            m_198 = 1;
            m_1a4 = 1;
            m_displayState = 1;
            if (powerState == 1)
                restartStandbyTimer();
        }
        break;
    case 5:
        if (powerState == 1 && m_1a4 && stayOnWithoutKey()) {
            m_standbyTimer.stop();
            m_standbyTimer.start(KeylessLimitMs, 1);
            traceTimerStart(1, KeylessLimitMs, 0, 0);
            return;
        }
        state = 2;
        m_198 = 3;
        break;
    case 2:
        if (m_19c && powerState != 5) {
            if (m_vehicleModelD3)
                m_displayState = 0;
            state = 32;
            m_198 = 4;
            m_1a4 = 0;
            m_1a8 = 1;
            m_1ac = 0;
        } else if (m_19c && powerState == 5) {
            m_1a4 = 1;
            m_displayState = 1;
            m_1a8 = 1;
            m_1ac = 0;
            state = 1;
            m_198 = 1;
        } else if (!m_19c) {
            if (m_standbyTimer.isActive()) {
                m_1a4 = 0;
                m_1a8 = 1;
                m_1ac = 0;
            }
            m_198 = 3;
        }
        break;
    case 1:
        m_1a4 = 1;
        m_1a8 = 1;
        m_1ac = 0;
        m_displayState = 1;
        m_data.setShutdownInProgress(0);
        m_198 = 1;
        break;
    case 44:
        m_displayState ^= 1;
        if (m_displayState && m_vehicleModelD3)
            state = 1;
        break;
    case 11:
        m_timer220.start(12000, 1);
        traceTimerStart(9, 12000, 0, 0);
        m_data.m_rbDiagnosisIsActive = 1;
        state = 0;
        break;
    case 15:
        m_timer220.stop();
        traceTimerStop(9, 0, 0);
        m_data.m_diagnosisIsActive = 1;
        break;
    case 16:
        m_timer220.stop();
        traceTimerStop(9, 0, 0);
        m_data.setDiagnosisIsActive(0);
        m_data.setRbDiagnosisIsActive(0);
        m_198 = f0dc94();
        break;
    case 23:
        m_data.setShutdownRequestIsPending(1);
        if (m_data.getDiagnosisIsActive() && m_data.getMostLockIsStable()) {
            trace.info(sShutdownQueued);
            state = 0;
        }
        break;
    }
    if (state) {
        trace.info(sSystemStateChange, state);
        traceSystemState(state, 0, 0);
        m_data.f88ee40c(state);
    }
}
