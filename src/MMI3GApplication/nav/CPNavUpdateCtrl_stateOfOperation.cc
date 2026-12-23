/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const char sCheckPendingDIdleDEtcNavState[] __asm__("s_0956ecb4");
extern const char sBasicMediumEjected[] __asm__("s_0956ed38");
extern const char sNoTestActive[] __asm__("s_0956ed74");
extern const char sWaitingForFullyOpDiskrequestUNKNOWN[] __asm__("s_0956eda8");
extern const char sBasicDiskReadError[] __asm__("s_0956edf8");
extern const char sBasicDiskRequest[] __asm__("s_0956ee34");
extern const char sFullyOperable[] __asm__("s_0956ee6c");
extern const char sSISAccessFailed[] __asm__("s_0956eea0");
extern const char sPacketNoNavDb[] __asm__("s_0956eed8");
extern const char sPacketChainDefect[] __asm__("s_0956ef10");
extern const char sCRCCheckFailed[] __asm__("s_0956ef4c");
extern const char sSignatureFailed[] __asm__("s_0956ef84");
extern const char sRegionCheckFailed[] __asm__("s_0956efbc");
extern const char sVariantCheckFailed[] __asm__("s_0956eff4");
extern const char sVersionCheckFailed[] __asm__("s_0956f030");
extern const char sFSCFailed[] __asm__("s_0956f06c");
extern const char sNotTheSameDB[] __asm__("s_0956f09c");
extern const char sUnknownCheckError[] __asm__("s_0956f0d4");
extern const char sCheckInProgress[] __asm__("s_0956f110");
extern const char sNotFullyOperableCheckingMedium[] __asm__("s_0956f148");

int CPNavUpdateCtrl::calculateStateOfOperation()
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCheckPendingDIdleDEtcNavState, m_checkRetries, m_checker.updateState() == 0, m_navState,
                    m_isDiskRequested, m_hasDiskError, m_hasInsertError, m_errors.m_bits);
    if (m_model == 0 && m_isMediaMissing != 0 && m_isMediaPresent != 0) {
        if (trace.isEnabled(64))
            trace.debug(sBasicMediumEjected);
        return 3;
    }
    if (m_checkRetries == 0 && m_checker.updateState() == 0) {
        if (trace.isEnabled(64))
            trace.debug(sNoTestActive);
        if (m_errors.m_bits == 0) {
            if (m_navState != 2 && m_isDiskRequested != 0) {
                if (trace.isEnabled(64))
                    trace.debug(sWaitingForFullyOpDiskrequestUNKNOWN);
                return 0;
            }
            if (m_hasHydraError != 0 || m_hasDiskError != 0 || m_hasInsertError != 0) {
                if (trace.isEnabled(64))
                    trace.debug(sBasicDiskReadError);
                return 4;
            }
            if (m_isDiskRequested != 0) {
                if (trace.isEnabled(64))
                    trace.debug(sBasicDiskRequest);
                return 8;
            }
            if (m_navState == 2) {
                if (trace.isEnabled(64))
                    trace.debug(sFullyOperable);
                return 5;
            }
            return 0;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eSisRequestFailed)) {
            trace.error(sSISAccessFailed);
            return 4;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eMediumMissing)) {
            trace.error(sPacketNoNavDb);
            return 2;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::ePacketChainIncomplete)) {
            trace.error(sPacketChainDefect);
            return 2;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eCrcCheckFailed)) {
            trace.error(sCRCCheckFailed);
            return 2;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eSignatureFailed)) {
            trace.error(sSignatureFailed);
            return 2;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eRegionCheckFailed)) {
            trace.error(sRegionCheckFailed);
            return 6;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eVariantCheckFailed)) {
            trace.error(sVariantCheckFailed);
            return 6;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eVersionCheckFailed)) {
            trace.error(sVersionCheckFailed);
            return 6;
        }
        if (m_errors.m_bits & (1 << CDBErrorBits::eFscFailed)) {
            trace.error(sFSCFailed);
            return 1;
        }
        if ((m_errors.m_bits & (1 << CDBErrorBits::eUpgrade))
            || (m_errors.m_bits & (1 << CDBErrorBits::eDowngrade))) {
            trace.error(sNotTheSameDB);
            return 7;
        }
        trace.error(sUnknownCheckError);
        return 2;
    }
    if (trace.isEnabled(64))
        trace.debug(sCheckInProgress);
    if (m_navState == 2) {
        if (trace.isEnabled(64))
            trace.debug(sFullyOperable);
        return 5;
    }
    if (trace.isEnabled(64))
        trace.debug(sNotFullyOperableCheckingMedium);
    return 8;
}
