/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const char sCPNavUpdateCtrlSetDtcForNewRegionNoRegionlistToCheck[] __asm__("s_0956fe90");
extern const char sCPNavUpdateCtrlSetDtcForNewRegionCheckInstalledRegionS[] __asm__("s_0956fecc");
extern const char sCPNavUpdateCtrlSetDtcForNewRegionCompatibleDbFound[] __asm__("s_0956ff10");
extern const char sCPNavUpdateCtrlSetDtcForNewRegionWrongRegionS[] __asm__("s_0956ff4c");
extern const char sCPNavUpdateCtrlSetDtcForNewRegionDamagedDbFoundS[] __asm__("s_0956ff84");
extern const char sCPNavUpdateCtrlSetDtcForNewRegionNoMatchingDbFound[] __asm__("s_0956ffc0");

void CPNavUpdateCtrl::setDtcForNewRegion()
{
    CHBTrace trace(&traceWorker);
    CPNavDBChecker &checker = m_checker;
    if (!checker.m_isRegionListValid) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetDtcForNewRegionNoRegionlistToCheck);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlSetDtcForNewRegionCheckInstalledRegionS, m_mapStyle.c_str());
    CNavStringList &available = checker.m_availableRegions;
    CNavStringList &damaged = checker.m_damagedRegions;
    int i;
    for (i = 0; i < available.count(); i++) {
        if (m_mapStyle == available.at(i)) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlSetDtcForNewRegionCompatibleDbFound);
            setDtcStatus(0, 0);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSetDtcForNewRegionWrongRegionS, available.at(i).c_str());
    }
    for (i = 0; i < damaged.count(); i++) {
        if (m_mapStyle == damaged.at(i)) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlSetDtcForNewRegionDamagedDbFoundS, damaged.at(i).c_str());
            setDtcStatus(0, 1);
            return;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlSetDtcForNewRegionNoMatchingDbFound);
    setDtcStatus(1, 0);
}
