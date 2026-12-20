/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace33b4 __asm__("d_09d021f4");
extern const CHBTraceInfo trace2bb0 __asm__("d_09d01f30");
extern const char sStartShutdownPersistence[] __asm__("s_096ac228");
extern const char sQCriticalTrue[] __asm__("s_096abdf0");
extern const char sQCriticalFalse[] __asm__("s_096abe38");

void COnOffFSMHandler::writeStartShutdownPersistence()
{
    CHBTrace trace(&trace33b4);
    checkMmeLauncher();
    if (m_data.m_currentPersistencyStatus && !m_2c0) {
        trace.info(sStartShutdownPersistence);
        m_persistence->requestWriteInt(4, 0x2002, 1);
    }
}

void COnOffFSMHandler::setQMessageActivity(int active)
{
    CHBTrace trace(&trace2bb0);
    if (active) {
        v10();
        m_data.setQCriticalIsPending(1);
        trace.info(sQCriticalTrue);
    } else {
        m_data.setQCriticalIsPending(0);
        trace.info(sQCriticalFalse);
    }
}
