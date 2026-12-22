/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CDBErrorListC1Ev=0x08073e7c _ZN12CDBErrorListD1Ev=0x0804d504 */
#include "CPNavUpdateCtrl.h"

int openFile(const char *path, const char *mode) __asm__("FUN_0804b778");
int readFile(void *data, int size, int count, int file) __asm__("FUN_0804b5d4");
int readCharacter(int file) __asm__("FUN_0804bf04");
int closeFile(int file) __asm__("FUN_0804b98c");
int removeFile(const char *path) __asm__("FUN_0804b1e4");
int *errorNumber() __asm__("FUN_0804acc0");
int synchronize(const char *path) __asm__("FUN_085d0a90");
void updateEtcState(signed char navState, signed char operationState, int a, int b) __asm__("FUN_09028bb0");

class CNavFileName : public CHBString {
public:
    int exists() const __asm__("FUN_08589d00");
};

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const CHBString persistencePath __asm__("d_09ce0bec");
extern const CHBString checkedComponent __asm__("d_09ce0bf8");
extern const CNavFileName aciosDbIni __asm__("d_09ce0c40");
extern const CHBString navComponent __asm__("d_09ce0c4c");
extern unsigned crcTable[256] __asm__("d_09ce0e20");
extern int isAnswerSuppressed __asm__("d_09a37a7c");
extern CPNavUpdateCtrl *updateCtrl __asm__("d_09a37a80");
extern const char sCPNavUpdateCtrlStartSwdlNotifications[] __asm__("s_0956e800");
extern const char sCPNavUpdateCtrlPrepareWithoutResponseIfRegionChangedRegionHasChanged[] __asm__("s_0956e828");
extern const char sCPNavUpdateCtrlPrepareWithoutResponseIfRegionChangedDoNotDeleteAciosDbBecauseRegion[] __asm__("s_0956e874");
extern const char sCPNavUpdateCtrlSendFinalizeResultDebugAnswerIsSuppressed[] __asm__("s_0956e948");
extern const char sCPNavUpdateCtrlOnFinalizeUpdateEmptyList[] __asm__("s_0956e988");
extern const char sCPNavUpdateCtrlOnCriticalVoltageModeUpdateDStateD[] __asm__("s_0956e9b8");
extern const char sCPNavUpdateCtrlOnCriticalVoltageModeUpdateLowVoltageDetectedStartTheLowVoltageTimerD[] __asm__("s_0956e9f4");
extern const char sCPNavUpdateCtrlOnCriticalVoltageModeUpdateRestartDebounceEjectTimerDMs[] __asm__("s_0956ea5c");
extern const char sCPNavUpdateCtrlOnPrepareUpdate[] __asm__("s_0956f194");
extern const char sCPNavUpdateCtrlOnPrepareUpdateCanTUnlinkAciosDbIniD[] __asm__("s_0956f1b8");
extern const char sCPNavUpdateCtrlOnPrepareUpdateAciosDbIniDeleted[] __asm__("s_0956f1f8");
extern const char sCPNavUpdateCtrlOnPrepareUpdateDebugAnswerIsSuppressed[] __asm__("s_0956f230");
extern const char sCPNavUpdateCtrlOnPrepareUpdateRequestPreparedComponentSContinueWithoutResetD[] __asm__("s_0956f26c");
extern const char sRb[] __asm__("d_0956f360");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCalcAciosDbIniCrcReadSFailed[] __asm__("s_0956f364");
extern const char sX[] __asm__("d_0956f3ac");
extern const char sCPNavUpdateCtrlWorkerThreadFunktionCalcAciosDbIniCrcSucceededCrcS[] __asm__("s_0956f3b0");
extern const char sCPNavDBCheckerWorkerThreadFunctionGetSignatureFileSignatureFileNotFoundS[] __asm__("s_095705f0");
extern const char sCPNavDBCheckerWorkerThreadFunctionGetSignatureFileSignatureFileOpenedS[] __asm__("s_09570644");
extern const char sCPNavUpdateCtrlOnCheckUpdateSizeOfConfigsAndSizeOfPackets[] __asm__("s_09570a34");
extern const char sCPNavUpdateCtrlOnCheckUpdateSize0AbortCheck[] __asm__("s_09570a94");
extern const char sCPNavUpdateCtrlHandleMediaChangeInfoAboutTheInstalledDbIsNot[] __asm__("s_09570b88");
extern const char sCPNavUpdateCtrlCheckMediaWaitForHddAttached[] __asm__("s_0957137c");
extern const char sCPNavUpdateCtrlCheckMediaWaitForDelayTimerToExpire[] __asm__("s_095713b0");
extern const char sCPNavUpdateCtrlCheckMediaWaitUpdateStateIdle[] __asm__("s_095713ec");
extern const char sCPNavUpdateCtrlCheckMediaPathForLateCheckNotAvailable[] __asm__("s_09571420");
extern const char sCPNavUpdateCtrlCheckMediaStartLateCheckDBAtS[] __asm__("s_09571460");
extern const char sCPNavUpdateCtrlCalculateStateOfOperationS[] __asm__("s_09571498");
extern const char sCPNavUpdateCtrlOnDISKInsertStateUpdateD[] __asm__("s_09572208");
extern const char sCPNavUpdateCtrlOnDISKInsertStateUpdateErrorReceivedIsDelayed[] __asm__("s_09572238");
extern const char sCPNavUpdateCtrlOnDISKInsertStateUpdateNoError[] __asm__("s_09572280");
extern const char sCPNavUpdateCtrlOnDISKErrorUpdateD[] __asm__("s_095722b4");
extern const char sCPNavUpdateCtrlOnDISKErrorUpdateErrorReceivedIsDelayed[] __asm__("s_095722dc");
extern const char sCPNavUpdateCtrlOnDISKErrorUpdateNoError[] __asm__("s_0957231c");
extern const char sCPNavUpdateCtrlResultAutomaticCheckAndInstallStartARetryOfTheAutomaticCheck[] __asm__("s_09572688");

void CPNavUpdateCtrl::startSwdlNotifications()
{
    if (!m_isSwdlStarted) {
        CHBTrace trace(&traceUpdate);
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlStartSwdlNotifications);
        m_isSwdlStarted = 1;
        m_download.request(0xc0000000, 1);
        m_download.request(0xc0000001, 1);
        m_download.request(0xc0000002, 1);
        m_download.registerComponent(navComponent, 1, 0, 0);
        m_checker.signatureChecker().request(0xc0000001, 1);
    }
}

void CPNavUpdateCtrl::prepareWithoutResponseIfRegionChanged()
{
    CHBTrace trace(&traceUpdate);
    if (m_isRegionChanged) {
        m_isRegionChanged = 0;
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlPrepareWithoutResponseIfRegionChangedRegionHasChanged);
        isAnswerSuppressed = 1;
        onPrepareUpdate(navComponent, 2);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlPrepareWithoutResponseIfRegionChangedDoNotDeleteAciosDbBecauseRegion);
    }
}

void CPNavUpdateCtrl::sendFinalizeResult(int result)
{
    CHBTrace trace(&traceUpdate);
    if (isAnswerSuppressed) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSendFinalizeResultDebugAnswerIsSuppressed);
        isAnswerSuppressed = 0;
    } else {
        m_download.responseFinalized(navComponent, result);
    }
}

void CPNavUpdateCtrl::finalizeUpdate(const CPacketSelection &selection, const int &status)
{
    if (status == 2) {
        CHBTrace trace(&traceUpdate);
        if (navComponent != selection.m_component)
            return;
        if (selection.m_names.count() == 0 || selection.m_paths.count() == 0) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnFinalizeUpdateEmptyList);
            sendFinalizeResult(0);
            return;
        }
        m_checker.onFinalizeUpdate(selection);
    }
}

void CPNavUpdateCtrl::updateCriticalVoltageMode(const int &isCritical, const int &status)
{
    CHBTrace trace(&traceUpdate);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlOnCriticalVoltageModeUpdateDStateD, isCritical, status);
    if (status != 2)
        return;
    if (isCritical) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnCriticalVoltageModeUpdateLowVoltageDetectedStartTheLowVoltageTimerD, 20000);
        if (!m_lowVoltageTimer.isRunning()) {
            m_lowVoltageTimer.start(20000, 1);
            if (m_ejectTimer.isRunning()) {
                m_ejectTimer.stop();
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlOnCriticalVoltageModeUpdateRestartDebounceEjectTimerDMs, 5000);
                m_ejectTimer.start(5000, 1);
            }
        }
    }
}

int CPNavUpdateCtrl::readLine(int file, char *line, int size)
{
    int length = 0;
    char *text = line;
    while (1) {
        int character = 0;
        if (file) {
            character = readCharacter(file);
            if (character == 10) {
                if (length == 0)
                    continue;
                if (line)
                    *text = 0;
                break;
            }
        }
        int isEnd = character == -1;
        int hasLine = line != 0;
        if (isEnd & hasLine) {
            *text = 0;
            break;
        }
        int hasRoom = length < size;
        int hasText = line != 0;
        if (hasRoom & hasText) {
            *text = character;
            length++;
            text++;
        }
    }
    return length != 0;
}

void CPNavUpdateCtrl::prepareUpdate(const CHBString &component, const int &status)
{
    if (status == 2) {
        CHBTrace trace(&traceUpdate);
        if (navComponent != component)
            return;
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnPrepareUpdate);
        int continueWithoutReset = !aciosDbIni.exists();
        if (removeFile(aciosDbIni.c_str()) != 0) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnPrepareUpdateCanTUnlinkAciosDbIniD, *errorNumber());
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnPrepareUpdateAciosDbIniDeleted);
        }
        if (isAnswerSuppressed) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnPrepareUpdateDebugAnswerIsSuppressed);
            isAnswerSuppressed = 0;
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnPrepareUpdateRequestPreparedComponentSContinueWithoutResetD, navComponent.c_str(), continueWithoutReset);
            m_download.responsePrepared(navComponent, continueWithoutReset);
        }
        synchronize(persistencePath.c_str());
    }
}

inline void initCrcTable()
{
    for (int i = 0; i < 256; i++) {
        unsigned crc = i << 24;
        for (int bit = 8; bit > 0; bit--) {
            crc = crc & 0x80000000 ? (crc << 1) ^ 0x04c11db7 : crc << 1;
        }
        crcTable[i] = crc;
    }
}

int CPNavUpdateCtrl::calculateAciosDbIniCrc(CHBString &crc)
{
    CHBTrace trace(&traceWorker);
    int file = openFile(aciosDbIni.c_str(), sRb);
    if (file == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCalcAciosDbIniCrcReadSFailed, aciosDbIni.c_str());
        return 0;
    }
    initCrcTable();
    unsigned value = 0xffffffff;
    unsigned char data;
    while (readFile(&data, 1, 1, file))
        value = (value << 8) ^ crcTable[(value >> 24) ^ data];
    crc.format(sX, ~value);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlWorkerThreadFunktionCalcAciosDbIniCrcSucceededCrcS, crc.c_str());
    if (file)
        closeFile(file);
    return 1;
}

int CPNavUpdateCtrl::simulateDiskError(int isError)
{
    if (updateCtrl) {
        if (isError)
            updateCtrl->onDISK_ErrorUpdate(1, 2);
        else
            updateCtrl->onDISK_ErrorUpdate(0, 2);
    }
    return 1;
}

int CPNavUpdateCtrl::simulateInsertState(int isError)
{
    if (updateCtrl) {
        if (isError)
            updateCtrl->onDISK_InsertStateUpdate(5, 2);
        else
            updateCtrl->onDISK_InsertStateUpdate(6, 2);
    }
    return 1;
}

void CPNavUpdateCtrl::readSignatureFile(const CHBString &path, CSignatureData &data)
{
    CHBTrace trace(&traceWorker);
    int file = openFile(path.c_str(), sRb);
    data.resize(0, 0);
    if (file == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerWorkerThreadFunctionGetSignatureFileSignatureFileNotFoundS, path.c_str());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavDBCheckerWorkerThreadFunctionGetSignatureFileSignatureFileOpenedS, path.c_str());
        while (1) {
            int character = readCharacter(file);
            if (character == -1)
                break;
            data.append(character);
        }
        closeFile(file);
    }
}

void CPNavUpdateCtrl::checkUpdate(const CPacketSelection &selection, const int &status)
{
    if (status == 2) {
        CHBTrace trace(&traceUpdate);
        if (selection.m_component != navComponent)
            return;
        if (selection.m_paths.count() != selection.m_names.count()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnCheckUpdateSizeOfConfigsAndSizeOfPackets);
            finishCheck(CDBErrorList());
            return;
        }
        if (selection.m_paths.count() == 0) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnCheckUpdateSize0AbortCheck);
            finishCheck(CDBErrorList());
            return;
        }
        m_checker.startCheck(selection);
    }
}

void CPNavUpdateCtrl::handleMediaChange()
{
    if (m_model == 0 && m_isMediaPresent != 0) {
        CHBTrace trace(&traceWorker);
        const CInstalledDB &installed = m_checker.installedDB();
        const CHBString &name = installed.m_name;
        if (installed.m_name.isEmpty()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleMediaChangeInfoAboutTheInstalledDbIsNot);
        }
        startWorkerThread(8, name, m_mediaPaths);
    }
}

void CPNavUpdateCtrl::checkMedia()
{
    CHBTrace trace(&traceWorker);
    if (m_checkRetries == 0)
        return;
    if (m_isDiskMissing) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlCheckMediaWaitForHddAttached);
        return;
    }
    if (m_delayTimer.isRunning()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlCheckMediaWaitForDelayTimerToExpire);
        return;
    }
    if (m_checker.updateState()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlCheckMediaWaitUpdateStateIdle);
        return;
    }
    if (m_mediaPath.isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlCheckMediaPathForLateCheckNotAvailable);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlCheckMediaStartLateCheckDBAtS, m_mediaPath.c_str());
    checkMapStylesLink();
    m_checker.m_packets.clear();
    startSwdlNotifications();
    m_checker.startAutomaticCheck(m_mediaPath, checkedComponent);
}

void CPNavUpdateCtrl::updateStateOfOperation()
{
    CHBTrace trace(&traceUpdate);
    int state = calculateStateOfOperation();
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlCalculateStateOfOperationS, operationStateName(state));
    m_listener->updateOperationState(state);
    updateEtcState(m_navState, state, 0, 0);
    checkMedia();
}

void CPNavUpdateCtrl::updateInsertState(const unsigned &insertState, const int &status)
{
    CHBTrace trace(&traceUpdate);
    if (status != 2)
        return;
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlOnDISKInsertStateUpdateD, insertState);
    int hadError = m_hasInsertError;
    switch (insertState) {
    case 5:
    case 9:
    case 10:
    case 11:
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnDISKInsertStateUpdateErrorReceivedIsDelayed);
        m_insertStateTimer.start(5000, 1);
        break;
    default:
        m_insertStateTimer.stop();
        m_hasInsertError = 0;
        if (hadError) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnDISKInsertStateUpdateNoError);
            updateStateOfOperation();
        }
        break;
    }
}

void CPNavUpdateCtrl::updateDiskError(const int &error, const int &status)
{
    CHBTrace trace(&traceUpdate);
    if (status != 2)
        return;
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlOnDISKErrorUpdateD, error);
    int hadError = m_hasDiskError;
    if (error == 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlOnDISKErrorUpdateErrorReceivedIsDelayed);
        m_diskErrorTimer.start(5000, 1);
    } else {
        m_diskErrorTimer.stop();
        m_hasDiskError = 0;
        if (hadError) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlOnDISKErrorUpdateNoError);
            updateStateOfOperation();
        }
    }
}

void CPNavUpdateCtrl::reportInstallationResult(CDBErrorBits errors, int state)
{
    CHBTrace trace(&traceUpdate);
    if ((state == 2 || (errors.m_bits & ~0xc0) != 0) && m_checkRetries > 1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlResultAutomaticCheckAndInstallStartARetryOfTheAutomaticCheck);
        m_checkRetries--;
        checkMedia();
        return;
    }
    m_checkRetries = 0;
    resultAutomaticCheck(errors, state);
}
