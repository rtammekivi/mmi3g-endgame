/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo traceDfb40 __asm__("d_09d02164");
extern const char sNewSystemState[] __asm__("s_096aad30");
extern const char sSystemStateChange[] __asm__("s_096aad74");

void traceSystemState(unsigned char state, int a, int b) __asm__("FUN_09027864");

void COnOffFSMHandler::systemStateChange(int state)
{
    CHBTrace trace(&traceDfb40);
    trace.info(sNewSystemState, state);
    updateSystemFlags(state);
    switch (state) {
    case 14:
        m_27c = 0;
        trace.info(sSystemStateChange, state);
        traceSystemState(state, 0, 0);
        m_data.f88ee40c(state);
        break;
    case 11:
        m_timer220.start(12000, 1);
        traceTimerStart(9, 12000, 0, 0);
        m_data.m_rbDiagnosisIsActive = 1;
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
        m_data.f88ee40c(state);
        break;
    case 9:
    case 10:
        trace.info(sSystemStateChange, state);
        traceSystemState(state, 0, 0);
        m_data.f88ee40c(state);
        break;
    }
}
