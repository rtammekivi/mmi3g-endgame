/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const char sD[] __asm__("d_0956fcac");
extern const char sCPNavUpdateCtrlResponseReadIntNameSpaceDKey0xXValueD[] __asm__("s_09571134");
extern const char sCPNavUpdateCtrlResponseReadIntRepeatRequestBecauseDeviceIsBusy[] __asm__("s_09571188");
extern const char sCPNavUpdateCtrlResponseReadIntDisableDatabaseCheckDTimes[] __asm__("s_095711d0");
extern const char sCPNavUpdateCtrlResponseReadIntDatabaseCheckEnabled[] __asm__("s_09571214");
extern const char sCPNavUpdateCtrlResponseReadIntInstalledRegionS[] __asm__("s_0957124c");
extern const char sCPNavUpdateCtrlResponseReadIntCommandSetNewLinkToMapstyles[] __asm__("s_09571284");
extern const char sCPNavUpdateCtrlResponseReadIntFailed[] __asm__("s_095712c8");
extern const char sCPNavUpdateCtrlResponseReadIntProductionModeD[] __asm__("s_095712f0");
extern const char sCPNavUpdateCtrlResponseReadIntCommandChangeDatabaseLinkForProductionMode[] __asm__("s_09571328");
extern const char emptyText[] __asm__("d_09571130");

void CPNavUpdateCtrl::responseReadInt(int device, long long key, const int value, const int &status)
{
    if (device == 4) {
        if (key == 0x7000) {
            CHBTrace trace(&traceUpdate);
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlResponseReadIntNameSpaceDKey0xXValueD, device, (int)key, value, status);
            if (status == 9) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntRepeatRequestBecauseDeviceIsBusy);
                m_persistence.requestReadInt(4, key);
            } else if (status == 0) {
                int count = value > 5 ? 5 : value;
                if (count > 0) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlResponseReadIntDisableDatabaseCheckDTimes, count);
                    m_checker.m_isCheckEnabled = 0;
                    m_persistence.requestWriteInt(4, key, count - 1);
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlResponseReadIntDatabaseCheckEnabled);
                    m_checker.m_isCheckEnabled = 1;
                }
            }
        }
    } else if (device == 3) {
        if (key == 0x100000) {
            CHBTrace trace(&traceUpdate);
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlResponseReadIntNameSpaceDKey0xXValueD, device, (int)key, value, status);
            int error = status;
            if (error == 8 || error == 9) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntRepeatRequestBecauseDeviceIsBusy);
                m_persistence.requestReadInt(3, key);
            } else if (error == 0) {
                CHBString region;
                region.format(sD, value);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntInstalledRegionS, region.c_str());
                if (region != m_mapStyle) {
                    int isFirstRegion = m_mapStyle.length() == 0;
                    m_mapStyle = region;
                    m_checker.setInstalledRegion(region);
                    if (isFirstRegion) {
                        setDtcForNewRegion();
                    } else {
                        if (trace.isEnabled(64))
                            trace.debug(sCPNavUpdateCtrlResponseReadIntCommandSetNewLinkToMapstyles);
                        m_isMapStyleChanged = 1;
                        m_isRegionChanged = 1;
                        if (m_336 != 0) {
                            m_336 = 0;
                            setDtcForNewRegion();
                        }
                        prepareWithoutResponseIfRegionChanged();
                    }
                    checkMapStylesLink();
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntFailed);
            }
        }
        if (key == 0x110013 && m_344 == 0) {
            CHBTrace trace(&traceUpdate);
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlResponseReadIntNameSpaceDKey0xXValueD, device, (int)key, value, status);
            if (status == 9) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntRepeatRequestBecauseDeviceIsBusy);
                m_persistence.requestReadInt(3, key);
            } else if (status == 0) {
                m_344 = 1;
                m_productionMode = value;
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntProductionModeD, m_productionMode);
                if (m_productionMode != 0) {
                    startWorkerThread(1, emptyText, CNavStringList());
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlResponseReadIntCommandChangeDatabaseLinkForProductionMode);
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlResponseReadIntFailed);
            }
        }
    }
}
