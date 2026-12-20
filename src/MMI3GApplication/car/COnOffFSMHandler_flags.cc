/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace1254 __asm__("d_09d022cc");
extern const CHBTraceInfo trace1f44 __asm__("d_09d02050");
extern const CHBTraceInfo trace10c0 __asm__("d_09d022e4");
extern const CHBTraceInfo trace2570 __asm__("d_09d01f60");

void COnOffFSMHandler::clear170()
{
    CHBTrace trace(&trace1254);
    m_data.setCurrentPersistencyStatus(0);
}

void COnOffFSMHandler::clear130()
{
    CHBTrace trace(&trace1f44);
    m_data.setTransportFromDiagnose(0);
}

void COnOffFSMHandler::f10c0()
{
    CHBTrace trace(&trace10c0);
    v30();
    m_data.setShutdownInProgress(0);
    setDisplayState(1);
}

void COnOffFSMHandler::f2570()
{
    CHBTrace trace(&trace2570);
    if (m_data.getCdlIsActive()) {
        m_onOffDevCtrl->stopTimer(1);
        m_data.setCdlIsActive(0);
    }
}
