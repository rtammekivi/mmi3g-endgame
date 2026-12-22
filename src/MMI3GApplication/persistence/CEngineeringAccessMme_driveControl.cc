/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiMmeDriveControl __asm__("d_09d045ac");
extern const char sDiagnosticInfo[] __asm__("s_096d64b8");
extern const char sDataOk[] __asm__("s_096d64d8");
extern const char sNoStatus[] __asm__("s_096d64e0");

void CEngineeringAccessMme::processDriveControl(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiMmeDriveControl);
    switch (event.m_code) {
    case 0x80000000: {
        trace.info(sDiagnosticInfo);
        CDriveControl *control = m_driveControl;
        m_value = control->m_status;
        const int &state = control->m_state;
        if (m_value == 2) {
            trace.info(sDataOk);
            m_stub->responseReadString(1, 0x100024, driveStateText(state), 0);
        } else {
            m_stub->responseReadString(1, 0x100024, CHBString(sNoStatus), 4);
        }
        break;
    }
    }
}
