/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace1d10 __asm__("d_09d01f84");
extern const CHBTraceInfo trace1c4c __asm__("d_09d02200");
extern const char sShutdownMode[] __asm__("s_096ab8f4");
extern const char sInteractionMode[] __asm__("s_096ab8b8");

void COnOffFSMHandler::generateShutdownEvent()
{
    CHBTrace trace(&trace1d10);
    int mode;
    if (m_data.getQCriticalIsPending() || m_data.getCriticalVoltageOffIsPending() || m_data.getCriticalTemperatureIsPending())
        mode = 22;
    else if (m_data.getCriticalVoltageStandbyIsPending())
        mode = 21;
    else
        mode = 6;
    trace.info(sShutdownMode, mode);
    m_data.set114(mode);
}

void COnOffFSMHandler::generateInteractionEvent(const int &event)
{
    CHBTrace trace(&trace1c4c);
    int mode = 9;
    if (event == 0) {
        if (m_1a4 && m_1a0)
            mode = 2;
        else if (!m_1a4 && m_19c)
            mode = 8;
    } else {
        if (m_1a4 && m_19c)
            mode = 2;
        else if (!m_1a4 && m_19c)
            mode = 8;
    }
    if (m_19c)
        m_data.setStandbyNoMostIsEnabled(1);
    trace.info(sInteractionMode, mode);
    m_data.set11c(mode);
}
