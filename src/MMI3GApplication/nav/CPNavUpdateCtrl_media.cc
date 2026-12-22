/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const CHBString aciosDbPath __asm__("d_09ce0c3c");
extern const char emptyText[] __asm__("d_09571130");
extern int debugEjectDelay __asm__("d_09a37a84");
extern const char sMount[] __asm__("s_0956f90c");
extern const char sCPNavUpdateCtrlSendMediaInfoToHmiReportTheActiveMedium[] __asm__("s_09570300");
extern const char sCPNavUpdateCtrlSendMediaInfoToHmiReportTheFirstMediumFound[] __asm__("s_09570340");
extern const char sCPNavUpdateCtrlSendMediaInfoToHmiSetEtcConfigBaseToSReportNavMediaS[] __asm__("s_09570384");
extern const char sCPNavUpdateCtrlSendMediaInfoToHmiOnlyEtcConfigBaseChangesForceATransitionIn[] __asm__("s_095703d4");
extern const char sUnmount[] __asm__("s_09570d10");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsActiveMediumDFoundAtS[] __asm__("s_09571700");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsMediaInconsistentMediumDNotInserted[] __asm__("s_09571748");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsTheInstalledMediumIsNotFoundIn[] __asm__("s_0957179c");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsActiveMediumNotFoundWhileLowVoltage[] __asm__("s_095717f4");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsRestartTheDebounceEjectTimerDMs[] __asm__("s_09571858");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsReportForDiagSetPathOfInstalledDatabaseMediaslotNone[] __asm__("s_095718ac");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsInsertedEjectedStartTimerDMs[] __asm__("s_09571910");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsEjectedInserted[] __asm__("s_09571960");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsStopDebounceEjectTimer[] __asm__("s_0957199c");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsMDebounceDiskEjectTimerActiveD[] __asm__("s_095719e0");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsMActiveMediumPathS[] __asm__("s_09571a2c");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsMNavMediaAreEmpty[] __asm__("s_09571a6c");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsMNavMediaDS[] __asm__("s_09571aac");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsTheDebounceEjectTimerIsActive[] __asm__("s_09571ae8");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsTheInfoAboutTheInstalledDbIs[] __asm__("s_09571b34");
extern const char sCPNavUpdateCtrlHandleEjectInsertEventsMessageToTheHmiIsSuppressed[] __asm__("s_09571ba0");
extern const char sCPNavUpdateCtrlPostInstallationAutomaticActivationFinishedWithResult0xX[] __asm__("s_09571bec");
extern const char sCPNavUpdateCtrlPostInstallationMountSDS[] __asm__("s_09571c48");
extern const char sCPNavUpdateCtrlPostInstallationLinkLvmTempFileForProductionMode[] __asm__("s_09571c78");
extern const char sCPNavUpdateCtrlPostInstallationActivationSucceededClearUPGRADEDOWNGRADEFlags[] __asm__("s_09571cc4");
extern const char sCPNavUpdateCtrlPostInstallationSetDTCStatus0xe5bAvailFalse0xe5c[] __asm__("s_09571d1c");
extern const char sCPNavUpdateCtrlPostInstallationSetDTCStatus0xe5bAvailTrue0xe5c[] __asm__("s_09571d78");
extern const char sCPNavUpdateCtrlPostInstallationWrongRegionAfterInstallationSetDTCStatus[] __asm__("s_09571dd4");
extern const char sCPNavUpdateCtrlPostInstallationInstalledRegionUnknownDoNotSetDTC[] __asm__("s_09571e50");

void CPNavUpdateCtrl::sendMediaInfoToHmi()
{
    CHBTrace trace(&traceWorker);
    CHBString path;
    if (!m_mediaPath.isEmpty()) {
        for (int i = 0; i < m_foundPaths.count(); i++) {
            if (m_foundPaths.at(i) == m_mediaPath) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlSendMediaInfoToHmiReportTheActiveMedium);
                path = m_mediaPath;
            }
        }
    }
    if (path.isEmpty() && m_foundPaths.count() != 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSendMediaInfoToHmiReportTheFirstMediumFound);
        path = m_foundPaths.at(0);
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlSendMediaInfoToHmiSetEtcConfigBaseToSReportNavMediaS, m_mediaPath.c_str(), path.c_str());
    CNavStringList media;
    if (!path.isEmpty())
        media.append(path);
    m_listener->setEtcConfigBase(m_mediaPath);
    if (m_reportedMedia.count() != 0 && m_reportedMedia == media && m_reportedPath != m_mediaPath) {
        CNavStringList noMedia;
        m_listener->setNavMedia(noMedia);
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlSendMediaInfoToHmiOnlyEtcConfigBaseChangesForceATransitionIn);
    }
    m_reportedMedia = media;
    m_reportedPath = m_mediaPath;
    m_listener->setNavMedia(media);
}

void CPNavUpdateCtrl::checkAccessResult(int pathIndex)
{
    CHBTrace trace(&traceWorker);
    if (m_model != 0)
        return;
    if (pathIndex != -1) {
        if (pathIndex < m_foundPaths.count()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsActiveMediumDFoundAtS, pathIndex, m_foundPaths.at(pathIndex).c_str());
            m_isLowVoltageEject = 0;
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsMediaInconsistentMediumDNotInserted, pathIndex);
            pathIndex = -1;
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsTheInstalledMediumIsNotFoundIn);
        if (m_lowVoltageTimer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsActiveMediumNotFoundWhileLowVoltage);
            if (!m_isLowVoltageEject) {
                m_isLowVoltageEject = 1;
                if (m_ejectTimer.isRunning()) {
                    m_ejectTimer.stop();
                    m_ejectTimer.start(8000, 1);
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsRestartTheDebounceEjectTimerDMs, 8000);
                }
            }
        }
    }
    int wasMissing = m_mediaPath.length() == 0;
    adjustPathToCheck(pathIndex);
    if (m_mediaPath.length() == 0) {
        if (!wasMissing || m_mediaState == 0) {
            m_mediaState = 1;
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsReportForDiagSetPathOfInstalledDatabaseMediaslotNone);
            m_listener->diagnosis()->setMediaSlot(0);
            int delay = 2500;
            if (m_lowVoltageTimer.isRunning()) {
                delay = 5000;
                if (m_isLowVoltageEject)
                    delay = 8000;
            }
            if (debugEjectDelay)
                delay = debugEjectDelay;
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsInsertedEjectedStartTimerDMs, delay);
            m_ejectTimer.start(delay, 1);
            startWorkerThread(3, CHBString(sUnmount), CNavStringList());
        }
    } else if (wasMissing) {
        m_mediaState = 2;
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsEjectedInserted);
        if (m_ejectTimer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsStopDebounceEjectTimer);
            m_ejectTimer.stop();
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsMDebounceDiskEjectTimerActiveD, m_ejectTimer.isRunning());
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsMActiveMediumPathS, m_mediaPath.c_str());
    if (m_foundPaths.count() == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsMNavMediaAreEmpty);
    } else {
        for (int i = 0; i < m_foundPaths.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsMNavMediaDS, i, m_foundPaths.at(i).c_str());
        }
    }
    int isReported = 1;
    if (m_ejectTimer.isRunning()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsTheDebounceEjectTimerIsActive);
        isReported = 0;
    }
    if (isReported) {
    if (m_checker.installedDB().m_name.length() == 0 && m_delayTimer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsTheInfoAboutTheInstalledDbIs);
            m_isMediaMissing = m_foundPaths.count() == 0;
        } else {
            m_isMediaMissing = m_mediaPath.length() == 0;
            sendMediaInfoToHmi();
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlHandleEjectInsertEventsMessageToTheHmiIsSuppressed);
    }
    updateStateOfOperation();
}

void CPNavUpdateCtrl::resultAutomaticCheck(CDBErrorBits errors, int state)
{
    CHBTrace trace(&traceUpdate);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlPostInstallationAutomaticActivationFinishedWithResult0xX, errors.m_bits, state);
    int isActivated = state == 3;
    int isUnchanged = state == 1;
    m_errors = errors;
    if (isUnchanged | isActivated) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlPostInstallationMountSDS);
        if (m_model != 0)
            startWorkerThread(3, CHBString(sMount), CNavStringList());
        if (m_productionMode == 0) {
            if (m_model == 0) {
                changeInstalledPath(m_checker.installedDB().m_path);
                if (isActivated > 0)
                    startWorkerThread(4, aciosDbPath, CNavStringList());
            }
            if (isActivated > 0)
                startWorkerThread(5, CHBString(emptyText), CNavStringList());
        } else {
            startWorkerThread(2, CHBString(emptyText), CNavStringList());
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlPostInstallationLinkLvmTempFileForProductionMode);
        }
        m_isCrcPending = 1;
        startWorkerThread(6, CHBString(emptyText), CNavStringList());
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlPostInstallationActivationSucceededClearUPGRADEDOWNGRADEFlags);
        m_errors.m_bits &= ~0xc0;
    }
    if (m_mapStyle.length() != 0) {
        if (errors.isClear(CDBErrorBits::eRegionCheckFailed)) {
            if (errors.m_bits & 0x602) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlPostInstallationSetDTCStatus0xe5bAvailFalse0xe5c);
                setDtcStatus(0, 1);
            } else if (errors.m_bits & 0x10c) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlPostInstallationSetDTCStatus0xe5bAvailTrue0xe5c);
                setDtcStatus(1, 0);
            } else {
                setDtcStatus(0, 0);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlPostInstallationWrongRegionAfterInstallationSetDTCStatus);
            setDtcStatus(1, 0);
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlPostInstallationInstalledRegionUnknownDoNotSetDTC);
    }
    updateStateOfOperation();
}
