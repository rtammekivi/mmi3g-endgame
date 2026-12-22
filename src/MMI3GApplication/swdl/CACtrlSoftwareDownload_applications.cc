/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceCheckSucceeded __asm__("d_09ce37f8");
extern const CHBTraceInfo traceStartApplication __asm__("d_09ce3a38");
extern const CHBTraceInfo tracePrepare __asm__("d_09ce3840");
extern const CHBTraceInfo traceFinish __asm__("d_09ce38f4");
extern const CHBTraceInfo traceContinueNavi __asm__("d_09ce39f0");
extern const char sCheckForSucceededStartApplicationDLStateFor[] __asm__("s_095b45e8");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sCheckForSucceededStartApplicationSummaryFor[] __asm__("s_095b462c");
extern const char sCheckForSucceededStartApplicationReturns[] __asm__("s_095b466c");
extern const char sSendingDownloadControlSTARTAPPLICATIONToWith[] __asm__("s_095b46a0");
extern const char sBROADCAST[] __asm__("s_095b3cf0");
extern const char sSeparator[] __asm__("s_095b46e4");
extern const char sStartApplicationForNextDeviceNoMoreEntriesInTheList[] __asm__("s_095b46e8");
extern const char sPrepareStartingApplications[] __asm__("s_095b4754");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sFinishDownload[] __asm__("s_095b4778");
extern const char sContinueNaviDownloadAfterUnexpectedUnlockCurrentDeviceIDCurrentDeviceNameCurrentHwInstance[] __asm__("s_095b4794");
extern const char sContinueDownloadWithDeviceSendStartDownload[] __asm__("s_095b480c");

int CACtrlSoftwareDownload::checkForSucceededStartApplication()
{
    CHBTrace trace(&traceCheckSucceeded);
    bool isOk = true;
    const CSwdlDeviceVector &devices = m_container->devices();
    int count = devices.count();
    for (int i = 0; i < count && isOk; i++) {
        const CSwdlDevice &device = devices[i];
        int type = device.m_deviceType;
        if (type == 0)
            continue;
        if (type != 1) {
            isOk = isOk && !m_applications.hasFailed(device.name(), device.hardware());
            trace.info(sCheckForSucceededStartApplicationDLStateFor, sPrefix, device.m_deviceType, device.name().c_str(), device.hardware(), isOk);
        }
    }
    const CASWDLUpdateResultVector &results = m_container->updateResults();
    unsigned resultCount = results.count();
    CSwdlString empty;
    CSwdlString name;
    for (unsigned i = 0; i < resultCount && isOk; i++) {
        const CASWDLUpdateResult &result = results[i];
        name = result.m_device;
        if (!name.isEmpty() && result.m_errors.count() <= 0) {
            unsigned installed;
            unsigned target;
            unsigned available;
            if (result.state(installed, target, available, 0) == 2) {
                isOk = isOk && !m_applications.hasFailed(name, result.m_deviceIndex);
                trace.info(sCheckForSucceededStartApplicationSummaryFor, sPrefix, name.c_str(), result.m_deviceIndex, isOk);
            }
        }
    }
    trace.info(sCheckForSucceededStartApplicationReturns, sPrefix, isOk);
    return isOk;
}

void CACtrlSoftwareDownload::startApplicationForNextDevice()
{
    CHBTrace trace(&traceStartApplication);
    int isFound = 0;
    CSwdlString name;
    unsigned char hwInstance = 0;
    CSwdlStartApplicationRequest *request;
    do {
        request = m_applications.next();
        if (!request)
            break;
        name = request->m_name;
        hwInstance = request->m_hwInstance;
        CSwdlDevice *device = m_container->deviceTable().findByName(name, hwInstance);
        if (device && m_ids->mmiId() != device->busId()) {
            isFound = 1;
            break;
        }
        request->m_isSkipped = 1;
    } while (request);
    CSwdlDevice *device = m_container->deviceTable().findByName(name, hwInstance);
    if (isFound && (request && device) != 0) {
        unsigned id = device->busId();
        trace.info(sSendingDownloadControlSTARTAPPLICATIONToWith, sPrefix, request->m_name.c_str(), request->m_hwInstance, id);
        m_isWaitExtended = 0;
        m_startedName = request->m_name;
        m_startedInstance = request->m_hwInstance;
        request->m_isSent = 1;
        request->m_isPending = 1;
        m_stub->setDownloadControl(sBROADCAST, 0xfff, 7, id);
        m_isRebootExpected = 1;
        m_isStartupPending = 0;
        m_stub->sendDownloadControl(id);
        m_timers->startWaitForDevicesAfterUnlock(0);
        if (!m_container->downloadState().isFinished()) {
            currentDevices()->clearKeepAlives();
            currentDevices()->clearModes();
            currentDevices()->setEvent(id, 11, 1);
            m_container->setStartedApplications(m_applications.pendingNames(sSeparator));
            m_container->saveStartedApplications();
        }
    } else if (!checkForSucceededStartApplication()) {
        m_timers->startWaitForDevicesAfterUnlock(0);
    } else if ((!m_applications.hasPending() || m_container->isWaitRequired()) && !m_isWaitExtended) {
        m_isWaitExtended = 1;
        m_timers->startWaitForDevicesAfterUnlock(1);
    } else {
        trace.info(sStartApplicationForNextDeviceNoMoreEntriesInTheList, sPrefix);
        m_isWaitExtended = 0;
        m_states.setNormalMode(1);
        m_container->notifyFinished();
        m_applications.clear();
    }
}

void CACtrlSoftwareDownload::prepareStartingApplications()
{
    CHBTrace trace(&tracePrepare);
    if ((unsigned)m_container->phase() <= 3) {
        m_states.setNormalMode(1);
        m_container->notifyFinished();
        return;
    }
    trace.info(sPrepareStartingApplications, sPrefix);
    if (m_container->downloadState().isFinished()) {
        unsigned id = currentDevices()->idAt(0);
        m_stub->setDownloadControl(sBROADCAST, 0xfff, 7, id);
        m_isStartupPending = 0;
        m_isRebootExpected = 1;
        m_stub->sendDownloadControl(id);
        m_states.setNormalMode(1);
        m_container->notifyFinished();
    } else {
        m_states.setNormalMode(7);
        m_applications.init(0, sEmpty);
        startApplicationForNextDevice();
    }
}

void CACtrlSoftwareDownload::finishDownload(int isStoppedByUser)
{
    CHBTrace trace(&traceFinish);
    trace.info(sFinishDownload, sPrefix, isStoppedByUser);
    m_timers->startDeviceAborted(0xffff);
    if (m_log)
        m_log->flush();
    if (isStoppedByUser) {
        m_states.setNormalMode(1);
        m_container->discardUpdate();
        currentDevices()->clearTransfers();
        m_container->closeFiles();
        setDownloadActiveState(1);
        m_container->downloadState().setCancelled(1);
        m_container->downloadState().setSelected(1);
        m_ids->setMode(0);
    } else if (!isNormalMode()) {
        setDownloadActiveState(1);
        currentDevices()->setEvent(m_ids->mmiId(), 12, 1);
        currentDevices()->clearModes();
        prepareStartingApplications();
    } else if (isNormalMode() == 1 && m_container->downloadState().isFinished()) {
        m_states.setNormalMode(1);
        m_container->notifyFinished();
    }
}

void CACtrlSoftwareDownload::requestEndDownload()
{
    m_container->logEvent(currentDevices()->dumpUniqueNames(), 272, sEmpty, -1);
    m_container->setErrorsLogged(1);
    if (currentDevices()->count() > 0)
        sendDownloadControlAborted(m_ids->mmiId());
    finishDownload(1);
}

void CACtrlSoftwareDownload::continueNaviDownloadAfterUnexpectedUnlock(unsigned id)
{
    CHBTrace trace(&traceContinueNavi);
    currentDevices()->setUnlocked(id, 0);
    unsigned device = currentDevices()->idAt(0);
    CSwdlString name = currentDevices()->missingDevices(0);
    unsigned hwInstance = currentDevices()->hwInstanceAt(0);
    trace.info(sContinueNaviDownloadAfterUnexpectedUnlockCurrentDeviceIDCurrentDeviceNameCurrentHwInstance, sPrefix, device, name.c_str(), hwInstance);
    CSwdlDevice *entry = m_container->deviceTable().findByName(name, hwInstance);
    if (!entry || m_ids->mmiId() == entry->busId() || entry->m_deviceType == 240) {
        m_timers->stopFlashTimeout(m_ids->mmiId());
        m_timers->stopKeepAlive(m_ids->mmiId(), 1);
        m_states.setNormalMode(1);
        CASWDownloadCtrlDataContainer *container = m_container;
        container->setAborted(m_ids->mmiId());
        finishDownload(0);
    } else {
        trace.info(sContinueDownloadWithDeviceSendStartDownload, sPrefix, device);
        sendDownloadControlStartDownload(device);
        if (!m_container->downloadState().isFinished())
            currentDevices()->setEvent(device, 9, 1);
        currentDevices()->removeAvailable(device);
        m_states.setStateOf(9, device);
        m_timers->startWaitForDevice(device);
    }
}
