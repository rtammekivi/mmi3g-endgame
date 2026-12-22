/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo tiCriticalShutdown __asm__("d_09d01f78");
extern const char sCriticalTrue[] __asm__("s_096aac6c");
extern const char sCriticalTrueClamp15Off[] __asm__("s_096aac9c");
extern const char sCriticalFalse[] __asm__("s_096aad00");

void COnOffFSMHandler::criticalShutdownInProgress(int event)
{
    CHBTrace trace(&tiCriticalShutdown);
    switch (event) {
    case 30:
        m_data.setQCriticalIsPending(1);
        break;
    case 28:
        m_data.setQCriticalIsPending(1);
        break;
    case 29:
        m_data.setQCriticalIsPending(0);
        break;
    case 39:
        m_data.setCriticalTemperatureIsPending(1);
        break;
    case 25:
        m_data.setCriticalVoltageStandbyIsPending(1);
        m_data.setCriticalVoltageOffIsPending(0);
        break;
    case 26:
        m_data.setCriticalVoltageStandbyIsPending(0);
        m_data.setCriticalVoltageOffIsPending(1);
        break;
    case 27:
        m_data.setCriticalVoltageOffIsPending(0);
        m_data.setCriticalVoltageStandbyIsPending(0);
        break;
    }
    if (m_data.getQCriticalIsPending() || m_data.getCriticalVoltageOffIsPending() || m_data.getCriticalTemperatureIsPending()) {
        trace.info(sCriticalTrue);
        m_data.setCriticalShutdownInProgress(1);
    } else if (m_data.getCriticalVoltageStandbyIsPending() && !m_19c) {
        trace.info(sCriticalTrueClamp15Off);
        m_data.setCriticalShutdownInProgress(1);
    } else {
        trace.info(sCriticalFalse);
        m_data.setCriticalShutdownInProgress(0);
    }
}
