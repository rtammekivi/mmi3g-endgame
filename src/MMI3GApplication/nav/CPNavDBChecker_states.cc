/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN21CPNavPacketDescriptorC1Ev=0x0857fae0 _ZN21CPNavPacketDescriptorD1Ev=0x0856f8f4 _ZN9CSisValueC1ERKS_=0x08f52770 _ZN9CSisValueD1Ev=0x08f51b00 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceChecker __asm__("d_09ce0ab0");
extern const CHBString signedFileExtension __asm__("d_09ce0a98");
extern const CHBString pathSeparator __asm__("d_09ce0aa0");
extern int insertedEmptySignatures __asm__("d_09a37a6c");
extern int insertedSignatureErrors __asm__("d_09a37a70");
extern const char sCPNavDBCheckerSetSignatureDataReadyEmptySignatureInserted[] __asm__("s_0956b490");
extern const char sCPNavDBCheckerSetSignatureDataReadyDFailedForSRetryDOf[] __asm__("s_0956b4d0");
extern const char sCPNavDBCheckerSetSignatureDataReadyDSignatureIsEmptyTestFailed[] __asm__("s_0956b51c");
extern const char sCPNavDBCheckerSetSignatureDataReadyDRequestCheckSignature[] __asm__("s_0956b568");
extern const char sCPNavDBCheckerAnalyseCheckedPackagesLookingForPackageDToCheckD[] __asm__("s_0956b5ac");
extern const char sCPNavDBCheckerAnalyseCheckedPackagesPacketDSPathSDeviceS[] __asm__("s_0956b604");
extern const char sCPNavDBCheckerAnalyseCheckedPackagesPacketFound[] __asm__("s_0956b64c");
extern const char sCPNavDBCheckerAnalyseCheckedPackagesPacketDRequestedPackageNameSPath[] __asm__("s_0956b680");
extern const char sCPNavDBCheckerStateMachineStateSOkD[] __asm__("s_0956b704");
extern const char sCPNavDBCheckerResetWaitForTheInitLVMTimerTo[] __asm__("s_0956b734");
extern const char sCPNavDBCheckerResetWaitForTheCurrentTaskToComplete[] __asm__("s_0956b770");
extern const char sCPNavDBCheckerResetStartTheTimerDMsToComplete[] __asm__("s_0956b7ac");
extern const char sCPNavDBCheckerResetIdleStartTheStateMachine[] __asm__("s_0956b7f4");
extern const char sCPNavDBCheckerStartCheck[] __asm__("s_0956b85c");
extern const char sCPNavDBCheckerStartCheckCheckCommandReceivedParDSS[] __asm__("s_0956b878");
extern const char sCPNavDBCheckerOnFinalizeUpdatePathSChangedToS[] __asm__("s_0956b8c0");
extern const char sCPNavDBCheckerOnFinalizeUpdateCheckCommandReceivedParSS[] __asm__("s_0956b8f8");
extern const char sCPNavDBCheckerReportSisStatusFromSisVERSIONS[] __asm__("s_0956b940");
extern const char sS[] __asm__("d_0956b978");
extern const char sCPNavDBCheckerReportSisStatusFromSisPROGRESSS[] __asm__("s_0956b97c");
extern const char sCPNavDBCheckerReportSisStatusFromSisREQUIRED[] __asm__("s_0956b9b4");
extern const char sCPNavDBCheckerReportSisStatusREQUIREDDS[] __asm__("s_0956b9e8");
extern const char sCPNavDBCheckerReportSisStatusFromSisAvailablePackages[] __asm__("s_0956ba1c");
extern const char sCPNavDBCheckerReportSisStatusAvailablePackagesDS[] __asm__("s_0956ba5c");
extern const char sCPNavDBCheckerReportSisStatusTheLongTimerIsRunningTheStatemachine[] __asm__("s_0956ba98");
extern const char sCPNavDBCheckerResponseCheckSignatureERRORINSERTED[] __asm__("s_0956baf8");
extern const char sCPNavDBCheckerResponseCheckSignatureCheckSReturnsD[] __asm__("s_0956bb30");
extern const char sCPNavDBCheckerResponseCheckSignatureReturnedResettingStateMachine[] __asm__("s_0956bb6c");
extern const char sCPNavDBCheckerResponseCheckSignatureDWarningWrongPathExpectedSReceived[] __asm__("s_0956bbb4");
extern const char sCPNavDBCheckerResponseCheckSignatureDCheckOkForS[] __asm__("s_0956bc10");
extern const char sCPNavDBCheckerResponseCheckSignatureDFailedForSRetryDOf[] __asm__("s_0956bc4c");
extern const char sCPNavDBCheckerResponseCheckSignatureDCheckFailedForS[] __asm__("s_0956bc9c");
extern const char sCPNavDBCheckerResponseCheckSignatureUnsolicitedResponse[] __asm__("s_0956bcdc");
extern const char sCPNavDBCheckerProcessEventInitLVMTimerExpiredExecuteTheCommand[] __asm__("s_0956bd18");
extern const char sCPNavDBCheckerProcessEventStartLongTimerDMsBecauseShort[] __asm__("s_0956bd64");
extern const char sCPNavDBCheckerProcessEventSisDeliveryTimerExpired[] __asm__("s_0956bde0");
extern const char sCPNavDBCheckerProcessEventAvailablePackagesDeliveryTimerExpired[] __asm__("s_0956be18");
extern const char sCPNavDBCheckerProcessEventTimerRetryOfSignatureCheckResetting[] __asm__("s_0956be60");
extern const char sCPNavDBCheckerProcessEventTimerRetryOfSignatureCheck[] __asm__("s_0956bea8");

void CPNavDBChecker::readStringArray(const CSisValue &value, CNavStringList &list, char *buffer)
{
    list.clear();
    if (value.type() == 9) {
        int count = value.count();
        if (count) {
            for (int i = 0; i < count; i++) {
                CSisValue element = value.element(i);
                element.getText(256, buffer);
                CHBString text(buffer);
                if (!text.isEmpty())
                    list.append(text);
            }
        }
    }
}

void CPNavDBChecker::setSignatureDataReady(const CSignatureData &data)
{
    CHBTrace trace(&traceChecker);
    if (m_progress.m_state != 3)
        return;
    int isEmpty;
    if (insertedEmptySignatures) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerSetSignatureDataReadyEmptySignatureInserted);
        isEmpty = 1;
        insertedEmptySignatures--;
    } else {
        isEmpty = 0;
    }
    int isMissing = data.size() == 0 || isEmpty;
    if (isMissing) {
        if (m_retryCount <= 2) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerSetSignatureDataReadyDFailedForSRetryDOf, m_checkIndex, m_packets.at(m_checkIndex).m_name.c_str(), m_retryCount + 1);
            m_retryCount++;
            m_retryTimer.start(5000, 1);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerSetSignatureDataReadyDSignatureIsEmptyTestFailed, m_checkIndex);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerSetSignatureDataReadyDRequestCheckSignature, m_checkIndex);
        CHBString path;
        path = m_packets.at(m_checkIndex).m_path + pathSeparator + m_packets.at(m_checkIndex).m_name
               + signedFileExtension;
        m_signatureChecker.requestCheck(path, data, 0, 0);
        return;
    }
    m_packets.at(m_checkIndex).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eSignatureFailed;
    selectNextCheck();
    setUpdateState(checkSignature());
}

int CPNavDBChecker::analyseCheckedPackages(int isCheckOk)
{
    CHBTrace trace(&traceChecker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerAnalyseCheckedPackagesLookingForPackageDToCheckD, m_checkedPackets.count(), m_packets.count());
    if (m_mode == eAutomatic)
        m_packets = m_checkedPackets;
    for (int i = m_packets.count() - 1; i >= 0; i--) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerAnalyseCheckedPackagesPacketDSPathSDeviceS, i, m_packets.at(i).m_name.c_str(),
                        m_packets.at(i).m_path.c_str(), m_packets.at(i).m_device.c_str());
        int isFound = 0;
        for (int k = 0; k < m_checkedPackets.count(); k++) {
            if (m_packets.at(i).m_name == m_checkedPackets.at(k).m_name
                && m_packets.at(i).m_device == m_checkedPackets.at(k).m_device) {
                m_packets.at(i) = m_checkedPackets.at(k);
                m_packets.at(i).m_state.m_errors.m_bits = 0;
                if (!isCheckOk)
                    m_packets.at(i).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eSisRequestFailed;
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerAnalyseCheckedPackagesPacketFound);
                isFound = 1;
                break;
            }
        }
        if (!isFound) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerAnalyseCheckedPackagesPacketDRequestedPackageNameSPath, i, m_packets.at(i).m_name.c_str(),
                            m_packets.at(i).m_path.c_str(), m_packets.at(i).m_device.c_str());
            m_packets.at(i).m_state.m_errors.m_bits = 1 << CDBErrorBits::eMediumMissing;
        }
    }
    m_checkIndex = -1;
    if (m_packets.count() == 0) {
        setupRegionListForDtc();
        return 8;
    }
    selectNextCheck();
    return checkSignature();
}

void CPNavDBChecker::stateMachine(int isOk)
{
    CHBTrace trace(&traceChecker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerStateMachineStateSOkD, stateName(m_progress.m_state), isOk);
    switch (m_progress.m_state) {
    case 1:
        setUpdateState(start());
        break;
    case 5:
        setUpdateState(analyseCheckedPackages(isOk));
        break;
    case 4:
        setUpdateState(checkCrc(isOk));
        break;
    case 7:
        setUpdateState(finishFinalize(isOk));
        break;
    case 6:
        setUpdateState(waitForActivation(isOk));
        break;
    case 8:
        setUpdateState(8);
        break;
    }
}

void CPNavDBChecker::reset(int mode)
{
    CHBTrace trace(&traceChecker);
    m_mode = mode;
    initLvm();
    if (m_lvmTimer.isRunning()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerResetWaitForTheInitLVMTimerTo);
        return;
    }
    if (m_progress.m_state) {
        setUpdateState(1);
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerResetWaitForTheCurrentTaskToComplete);
        if (!m_progressTimer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerResetStartTheTimerDMsToComplete, 90000);
            m_progressTimer.start(90000, 1);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerResetIdleStartTheStateMachine);
        setUpdateState(1);
        stateMachine(1);
    }
}

void CPNavDBChecker::startCheck(const CPacketSelection &selection)
{
    CHBTrace trace(&traceChecker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerStartCheck);
    m_packets.clear();
    for (int i = 0; i < selection.m_names.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerStartCheckCheckCommandReceivedParDSS, i, selection.m_names.at(i).c_str(),
                        selection.m_paths.at(i).c_str());
        CPNavPacketDescriptor packet;
        packet.m_name = selection.m_names.at(i);
        const CHBString &path = selection.m_paths.at(i);
        packet.m_path = path;
        removeLastPathElement(packet.m_path);
        packet.m_state.m_errors.m_bits = 1 << CDBErrorBits::eMediumMissing;
        m_packets.append(packet);
    }
    reset(eCheck);
}

void CPNavDBChecker::onFinalizeUpdate(const CPacketSelection &selection)
{
    CHBTrace trace(&traceChecker);
    m_progress.m_selection = selection;
    removeLastPathElement(m_progress.m_selection.m_paths.at(0));
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerOnFinalizeUpdatePathSChangedToS, selection.m_paths.at(0).c_str(),
                    m_progress.m_selection.m_paths.at(0).c_str());
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerOnFinalizeUpdateCheckCommandReceivedParSS, m_progress.m_selection.m_names.at(0).c_str(),
                    m_progress.m_selection.m_paths.at(0).c_str());
    reset(eActivation);
}

void CPNavDBChecker::reportSisStatus(CNdrResponse &response)
{
    CHBTrace trace(&traceChecker);
    char buffer[260];
    if (response.command())
        return;
    if (!response.isValid())
        return;
    int i;
    switch (response.id()) {
    case 0x20224: {
        CSisValue value(response.value());
        value.getText(256, buffer);
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerReportSisStatusFromSisVERSIONS, buffer);
        CHBString version;
        version.format(sS, buffer);
        parseInfoOfInstalledDB(version);
        m_parent->reportInstalledDB();
        break;
    }
    case 0x203b8: {
        CSisValue value(response.value());
        value.getText(256, buffer);
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerReportSisStatusFromSisPROGRESSS, buffer);
        decodeProgress(buffer);
        break;
    }
    case 0x203b3: {
        CSisValue value(response.value());
        readStringArray(value, m_requiredVersions, buffer);
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerReportSisStatusFromSisREQUIRED);
        for (i = 0; i < m_requiredVersions.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerReportSisStatusREQUIREDDS, i, m_requiredVersions.at(i).c_str());
        }
        break;
    }
    case 0x203b5: {
        {
            CSisValue value(response.value());
            CNavStringList packages;
            readStringArray(value, packages, buffer);
            m_checkedPackets.clear();
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerReportSisStatusFromSisAvailablePackages);
            for (i = 0; i < packages.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerReportSisStatusAvailablePackagesDS, i, packages.at(i).c_str());
                CPNavPacketDescriptor packet;
                packet.parseDBDescriptor(packages.at(i));
                for (int k = 0; k < m_mountedDevices.count(); k++) {
                    if (m_mountedDevices.at(k) == packet.m_device) {
                        packet.m_path = m_mountedPaths.at(k);
                        break;
                    }
                }
                m_checkedPackets.append(packet);
            }
        }
        if (m_progressTimer.isRunning())
            m_isWaitingForPackages = 0;
        if (m_packagesTimer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerReportSisStatusTheLongTimerIsRunningTheStatemachine);
            stopTimers();
            stateMachine(m_hasError ^ 1);
        }
        break;
    }
    }
}

void CPNavDBChecker::responseCheckSignature(int isSignatureValid, const CHBString &path)
{
    CHBTrace trace(&traceChecker);
    int isValid = isSignatureValid;
    if (insertedSignatureErrors) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerResponseCheckSignatureERRORINSERTED);
        insertedSignatureErrors--;
        isValid = 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavDBCheckerResponseCheckSignatureCheckSReturnsD, path.c_str(), isValid);
    if (m_progress.m_state == 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerResponseCheckSignatureReturnedResettingStateMachine);
        stateMachine(1);
    } else if (m_progress.m_state == 3) {
        if (m_checkIndex < m_packets.count()) {
            CHBString expected;
            expected = m_packets.at(m_checkIndex).m_path + pathSeparator + m_packets.at(m_checkIndex).m_name
                       + signedFileExtension;
            if (expected != path && trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerResponseCheckSignatureDWarningWrongPathExpectedSReceived, m_checkIndex,
                            m_packets.at(m_checkIndex).m_path.c_str(), path.c_str());
            if (isValid) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerResponseCheckSignatureDCheckOkForS, m_checkIndex, m_packets.at(m_checkIndex).m_name.c_str());
                m_packets.at(m_checkIndex).m_state.m_errors.m_bits &= ~(1 << CDBErrorBits::eSignatureFailed);
            } else {
                if (m_retryCount <= 2) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavDBCheckerResponseCheckSignatureDFailedForSRetryDOf, m_checkIndex, m_packets.at(m_checkIndex).m_name.c_str(), m_retryCount + 1);
                    m_retryCount++;
                    m_retryTimer.start(5000, 1);
                    return;
                }
                if (trace.isEnabled(64))
                    trace.debug(sCPNavDBCheckerResponseCheckSignatureDCheckFailedForS, m_checkIndex, m_packets.at(m_checkIndex).m_name.c_str());
                m_packets.at(m_checkIndex).m_state.m_errors.m_bits |= 1 << CDBErrorBits::eSignatureFailed;
            }
        }
        selectNextCheck();
        if (m_progress.m_state == 3)
            setUpdateState(checkSignature());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerResponseCheckSignatureUnsolicitedResponse);
    }
}

void CPNavDBChecker::processEvent(const CNavTimerEvent &event)
{
    CHBTrace trace(&traceChecker);
    if (*event.m_timer == m_lvmTimer) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerProcessEventInitLVMTimerExpiredExecuteTheCommand);
        reset(m_mode);
    } else if (*event.m_timer == m_progressTimer) {
        m_progressTimer.stop();
        if (m_isWaitingForPackages) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerProcessEventStartLongTimerDMsBecauseShort, 90000);
            m_packagesTimer.start(90000, 1);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerProcessEventSisDeliveryTimerExpired);
            stateMachine(m_hasError ^ 1);
        }
    } else if (*event.m_timer == m_packagesTimer) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerProcessEventAvailablePackagesDeliveryTimerExpired);
        m_packagesTimer.stop();
        stateMachine(m_hasError ^ 1);
    } else if (*event.m_timer == m_retryTimer) {
        m_retryTimer.stop();
        if (m_progress.m_state == 1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerProcessEventTimerRetryOfSignatureCheckResetting);
            stateMachine(1);
        }
        if (m_progress.m_state == 3) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavDBCheckerProcessEventTimerRetryOfSignatureCheck);
            setUpdateState(checkSignature());
        }
    }
}
