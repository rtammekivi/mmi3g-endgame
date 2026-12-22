/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN21CPNavPacketDescriptorC1Ev=0x0857fae0 _ZN21CPNavPacketDescriptorD1Ev=0x0856f8f4 _ZN12CDBErrorListC1Ev=0x08073e7c _ZN12CDBErrorListD1Ev=0x0804d504 _ZN14CSignatureDataC1Ev=0x08085636 _ZN14CSignatureDataD1Ev=0x0808588c */
#include "CPNavUpdateCtrl.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const CHBString installedDevice __asm__("d_09ce0a94");
extern const CHBString signatureExtension __asm__("d_09ce0a9c");
extern const CHBString pathSeparator __asm__("d_09ce0aa0");
extern const char sCPNavDBCheckerSendResultToParentResultCheckD0xX[] __asm__("s_0956a7b4");
extern const char sCPNavDBCheckerSendResultToParentResultActivate[] __asm__("s_0956a7f0");
extern const char sCPNavDBCheckerSetUpdateStateUnmountingLVMWaitingForIdle[] __asm__("s_0956a824");
extern const char sCPNavDBCheckerSetUpdateStateBecomingIdle[] __asm__("s_0956a864");
extern const char sCPNavDBCheckerSetUpdateStateS[] __asm__("s_0956a894");
extern const char sCPNavDBCheckerAbortCheckAbortAutomaticCheck[] __asm__("s_0956a8b8");
extern const char sCPNavDBCheckerLvmMountLvmIsNotRunningAbortCall[] __asm__("s_0956a8ec");
extern const char sCPNavDBCheckerLvmMountLvmPathSAlreadyMountedAsS[] __asm__("s_0956a924");
extern const char sDevD[] __asm__("s_0956a960");
extern const char sMountSS[] __asm__("s_0956a968");
extern const char sCPNavDBCheckerStartStopTheLvm[] __asm__("s_0956a974");
extern const char sCPNavDBCheckerStartCheck[] __asm__("s_0956a998");
extern const char sCPNavDBCheckerStartAutomaticCheckAndInstallation[] __asm__("s_0956a9b4");
extern const char sCPNavDBCheckerStartActivation[] __asm__("s_0956a9ec");
extern const char sCPNavDBCheckerSetupRegionListForDtcDIsNotTheFirstInThe[] __asm__("s_0956aa30");
extern const char sCPNavDBCheckerSetupRegionListForDtcMCompatibilityErrorD0xX[] __asm__("s_0956aa84");
extern const char sCPNavDBCheckerSetupRegionListForDtcAddRegionToTheListOfDamaged[] __asm__("s_0956aacc");
extern const char sCPNavDBCheckerSetupRegionListForDtcAddRegionToTheListOfAvailable[] __asm__("s_0956ab1c");
extern const char sCPNavDBCheckerCheckFscNoSystemFSCsFound[] __asm__("s_0956b1c4");
extern const char sCPNavDBCheckerCheckFscDS[] __asm__("s_0956b1f4");
extern const char sCPNavDBCheckerNoFSCInPacketInfoIncludedCheckOk[] __asm__("s_0956b218");
extern const char sX[] __asm__("d_0956b254");
extern const char sCPNavDBCheckerCheckFscPacketFsc0xXRangeToSearch[] __asm__("s_0956b258");
extern const char sCPNavDBCheckerCheckFscCheckSystemFsc0xX[] __asm__("s_0956b2a4");
extern const char sCPNavDBCheckerCheckFscFscFoundForPackageS[] __asm__("s_0956b2d4");
extern const char sCPNavDBCheckerCheckFscNoValidFscFoundForPackageS[] __asm__("s_0956b308");
extern const char s2[] __asm__("d_0956b344");
extern const char sCPNavDBCheckerCheckCrcDFailed[] __asm__("s_0956b348");
extern const char sCPNavDBCheckerCheckCrcDOk[] __asm__("s_0956b370");
extern const char sCPNavDBCheckerCheckCrcStartQuickCrcCheckD[] __asm__("s_0956b394");
extern const char sCPNavDBCheckerCheckCrcFinished[] __asm__("s_0956b3c8");
extern const char sCPNavDBCheckerCheckSignatureReadSignatureDataFromS[] __asm__("s_0956b3ec");
extern const char sCPNavDBCheckerCheckSignatureFinished[] __asm__("s_0956b428");

void CPNavDBChecker::sendResultToParent()
{
    CHBTrace trace(&traceChecker);
    switch (m_mode) {
    case eAborted:
        m_parent->reportAbort();
        break;
    case eAutomatic:
        if (trace.isEnabled(8))
            displayErrorBits(errorBits());
        m_parent->reportInstallationResult(errorBits(), m_installationState);
        break;
    case eCheck: {
        CDBErrorList errors;
        for (int i = 0; i < m_packets.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSendResultToParentResultCheckD0xX, i, m_packets.at(i).m_state.m_errors.m_bits);
            if (trace.isEnabled(8))
                displayErrorBits(m_packets.at(i).m_state.m_errors);
            errors.append(m_packets.at(i).m_state.m_errors);
        }
        m_parent->reportCheckResults(errors);
        break;
    }
    case eActivation: {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerSendResultToParentResultActivate);
        CDBErrorBits errors;
        errors.m_bits = 1 << CDBErrorBits::eMediumMissing;
        if (getIndexByName(m_packets, m_progress.m_selection) != -1)
            errors = errorBits();
        if (trace.isEnabled(8))
            displayErrorBits(errors);
        m_parent->reportActivationResult(errorBits(), m_installationState);
        break;
    }
    }
}

void CPNavDBChecker::setUpdateState(int state)
{
    CHBTrace trace(&traceChecker);
    m_progress.m_state = state;
    if (state == 8) {
        if (m_mountedDevices.count()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSetUpdateStateUnmountingLVMWaitingForIdle);
            unmountAll();
        }
        if (!m_progressTimer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSetUpdateStateBecomingIdle);
            m_progress.m_state = 0;
            stopTimers();
            sendResultToParent();
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerSetUpdateStateS, stateName(m_progress.m_state));
}

void CPNavDBChecker::abortCheck()
{
    CHBTrace trace(&traceChecker);
    if (m_mode == eAutomatic && m_progress.m_state) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerAbortCheckAbortAutomaticCheck);
        m_mode = eAborted;
        setUpdateState(8);
    } else {
        m_parent->reportAbort();
    }
}

int CPNavDBChecker::lvmMount(const CHBString &path, CHBString &device)
{
    CHBString command;
    CHBTrace trace(&traceChecker);
    if (!m_isLvmRunning) {
        for (int i = 0; i < m_packets.count(); i++)
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eSisRequestFailed;
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerLvmMountLvmIsNotRunningAbortCall);
        return 0;
    }
    CHBString mountedDevice;
    if (isMounted(path, mountedDevice)) {
        device = mountedDevice;
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerLvmMountLvmPathSAlreadyMountedAsS, path.c_str(), mountedDevice.c_str());
        return 1;
    }
    device.format(sDevD, m_mountedDevices.count());
    command.format(sMountSS, device.c_str(), path.c_str());
    writePersistence(0x203b7, command, 1);
    m_mountedDevices.append(device);
    m_mountedPaths.append(path);
    return 1;
}

int CPNavDBChecker::start()
{
    CHBTrace trace(&traceChecker);
    if (m_mountedDevices.count()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerStartStopTheLvm);
        unmountAll();
        return 1;
    }
    m_installationState = 0;
    switch (m_mode) {
    case eCheck:
        if (m_packets.count()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerStartCheck);
            for (int i = 0; i < m_packets.count(); i++) {
                if (!lvmMount(m_packets.at(i).m_path, m_packets.at(i).m_device))
                    return 8;
            }
            return 5;
        }
        break;
    case eAutomatic:
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerStartAutomaticCheckAndInstallation);
        if (m_packets.count() && lvmMount(m_packets.at(0).m_path, m_packets.at(0).m_device))
            return 5;
        break;
    case eActivation: {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerStartActivation);
        CHBString device(installedDevice);
        if (lvmMount(m_progress.m_selection.m_paths.at(0), device))
            return 7;
        break;
    }
    }
    return 8;
}

void CPNavDBChecker::setupRegionListForDtc()
{
    CHBTrace trace(&traceChecker);
    m_isRegionListValid = 1;
    m_availableRegions.clear();
    m_damagedRegions.clear();
    for (int i = 0; i < m_packets.count(); i++) {
        if (m_packets.at(i).m_set.m_index != 1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSetupRegionListForDtcDIsNotTheFirstInThe, i);
            continue;
        }
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerSetupRegionListForDtcMCompatibilityErrorD0xX, i, m_packets.at(i).m_state.m_errors.m_bits);
        if (m_packets.at(i).m_state.m_errors.m_bits
            & (1 << CDBErrorBits::eSignatureFailed | 1 << CDBErrorBits::eCrcCheckFailed
               | 1 << CDBErrorBits::ePacketChainIncomplete)) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSetupRegionListForDtcAddRegionToTheListOfDamaged, m_packets.at(i).m_region.c_str());
            m_damagedRegions.append(m_packets.at(i).m_region);
        } else if (!(m_packets.at(i).m_state.m_errors.m_bits
                     & (1 << CDBErrorBits::eVersionCheckFailed | 1 << CDBErrorBits::eMediumMissing
                        | 1 << CDBErrorBits::eVariantCheckFailed))) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSetupRegionListForDtcAddRegionToTheListOfAvailable, m_packets.at(i).m_region.c_str());
            m_availableRegions.append(m_packets.at(i).m_region);
        }
    }
}

int CPNavDBChecker::checkFsc()
{
    CHBTrace trace(&traceChecker);
    if (!m_progress.m_fscs.count() && trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerCheckFscNoSystemFSCsFound);
    for (int i = 0; i < m_packets.count(); i++) {
        if (m_packets.at(i).hasError(CDBErrorBits::eMediumMissing))
            continue;
        CPNavPacketDescriptor descriptor;
        int fsc = 0;
        int isFound = 0;
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerCheckFscDS, i, m_packets.at(i).m_fsc.c_str());
        if (m_packets.at(i).m_fsc.isEmpty()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerNoFSCInPacketInfoIncludedCheckOk);
        } else {
            m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eFscFailed;
            if (scanText(m_packets.at(i).m_fsc.c_str(), sX, &fsc) > 0) {
                int first = fsc / 64 * 64;
                int last = first + 63;
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerCheckFscPacketFsc0xXRangeToSearch, fsc, first, last);
                for (int k = 0; k < m_progress.m_fscs.count(); k++) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavDBCheckerCheckFscCheckSystemFsc0xX, m_progress.m_fscs.at(k));
                    if (m_progress.m_fscs.at(k) >= fsc && m_progress.m_fscs.at(k) <= last) {
                        if (trace.isEnabled(64))
                            trace.debug(sCPNavDBCheckerCheckFscFscFoundForPackageS, m_packets.at(i).m_name.c_str());
                        m_packets.at(i).m_state.m_errors.m_bits &= ~(1 << CDBErrorBits::eFscFailed);
                        isFound = 1;
                        break;
                    }
                }
            }
        }
        if (!isFound && trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerCheckFscNoValidFscFoundForPackageS, m_packets.at(i).m_name.c_str());
    }
    return checkVersions();
}

static inline int isDifferent(const CHBString &text, const char *expected)
{
    return CHBString(expected) != text;
}

int CPNavDBChecker::checkCrc(int isCrcValid)
{
    CHBTrace trace(&traceChecker);
    if (m_checkIndex >= 0 && m_checkIndex < m_packets.count()) {
        if (!isCrcValid || isDifferent(m_packets.at(m_checkIndex).m_condition, s2)) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerCheckCrcDFailed, m_checkIndex);
            m_packets.at(m_checkIndex).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eCrcCheckFailed;
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerCheckCrcDOk, m_checkIndex);
        }
    }
    for (m_checkIndex++; m_checkIndex < m_packets.count(); m_checkIndex++) {
        if (!m_packets.at(m_checkIndex).hasError(CDBErrorBits::eMediumMissing)) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerCheckCrcStartQuickCrcCheckD, m_checkIndex);
            startQuickCrcCheck(m_packets.at(m_checkIndex), m_packets.at(m_checkIndex).m_version,
                               m_packets.at(m_checkIndex).m_device);
            return 4;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerCheckCrcFinished);
    return checkFsc();
}

int CPNavDBChecker::checkSignature()
{
    CHBTrace trace(&traceChecker);
    while (m_checkIndex < m_packets.count()) {
        if (!m_packets.at(m_checkIndex).hasError(CDBErrorBits::eMediumMissing)) {
            CSignatureData data;
            CHBString path;
            path = m_packets.at(m_checkIndex).m_path + pathSeparator + m_packets.at(m_checkIndex).m_name
                   + signatureExtension;
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerCheckSignatureReadSignatureDataFromS, path.c_str());
            m_parent->readSignature(path);
            return 3;
        }
        selectNextCheck();
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerCheckSignatureFinished);
    if (m_packets.count() == 0) {
        setupRegionListForDtc();
        return 8;
    }
    m_checkIndex = -1;
    return checkCrc(1);
}
