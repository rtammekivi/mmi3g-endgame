/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CErrorEnvironmentC1Ev=0x08c7aa10 _ZN17CErrorEnvironmentD1Ev=0x08c7aa60 */
#include "CPNavUpdateCtrl.h"
#include "CErrorEnvironment.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const CHBString firstDatabasePath __asm__("d_09ce0c20");
extern const CHBString secondDatabasePath __asm__("d_09ce0c1c");
extern const CHBString thirdDatabasePath __asm__("d_09ce0c18");
extern const CHBString fourthDatabasePath __asm__("d_09ce0c14");
extern const char sCPNavUpdateCtrlSetDTCsNavDbNotAvail0xe5bDNavDbDamaged0xe5cD[] __asm__("s_0956eab0");
extern const char sCPNavUpdateCtrlSetDTCsClearPathOfInstalledDatabaseForDiag[] __asm__("s_0956eafc");
extern const char sCPNavUpdateCtrlSetDTCsSetPathOfInstalledDatabaseForDiagSD[] __asm__("s_0956eb3c");
extern const char s0[] __asm__("d_0956eb84");
extern const char sCPNavUpdateCtrlSetDTCsInstalledRegion0DTC0xe5bIsCleared[] __asm__("s_0956eb88");
extern const char sCPNavUpdateCtrlSetDTCsNotAvailableD[] __asm__("s_0956ebcc");

void CPNavUpdateCtrl::setDtcStatus(int isUnavailable, int isDamaged)
{
    CHBTrace trace(&traceUpdate);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlSetDTCsNavDbNotAvail0xe5bDNavDbDamaged0xe5cD, isUnavailable, isDamaged);
    if (isUnavailable) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetDTCsClearPathOfInstalledDatabaseForDiag);
        m_listener->diagnosis()->setMediaSlot(0);
    } else {
        int slot = 0;
        CHBString path(m_checker.installedPath());
        if (path.begin() == path.find(firstDatabasePath))
            slot = 1;
        else if (path.begin() == path.find(secondDatabasePath))
            slot = 2;
        else if (path.begin() == path.find(thirdDatabasePath))
            slot = 3;
        else if (path.begin() == path.find(fourthDatabasePath))
            slot = 4;
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetDTCsSetPathOfInstalledDatabaseForDiagSD, path.c_str(), slot);
        m_listener->diagnosis()->setMediaSlot(slot);
    }
    if (m_mapStyle == CHBString(s0)) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetDTCsInstalledRegion0DTC0xe5bIsCleared);
        isUnavailable = 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlSetDTCsNotAvailableD, isUnavailable);
    int status;
    if (isUnavailable)
        status = 1;
    else
        status = 0;
    m_listener->errorMemory()->setStatus(78, status, CErrorEnvironment());
}
