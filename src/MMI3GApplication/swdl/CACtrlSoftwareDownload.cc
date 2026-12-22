/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceReadyState __asm__("d_09ce3984");
extern const CHBTraceInfo traceVersionGet __asm__("d_09ce3ad4");
extern const CHBTraceInfo traceDeviceId __asm__("d_09ce3810");
extern const CHBTraceInfo traceAcknowledge __asm__("d_09ce3894");
extern const CHBTraceInfo traceCriticalUnlock __asm__("d_09ce384c");
extern const CHBTraceInfo traceStartDownload __asm__("d_09ce381c");
extern const CHBTraceInfo traceBlockError __asm__("d_09ce3804");
extern const CHBTraceInfo traceDlModeTimeout __asm__("d_09ce3b7c");
extern const CHBTraceInfo traceDlMode __asm__("d_09ce3a2c");
extern const char sText[] __asm__("s_095b3bf0");
extern const char sProcessDeviceReadyStateSet0xIsReady[] __asm__("s_095b3c00");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sNot[] __asm__("s_095b3bf4");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sText2[] __asm__("s_095b3c40");
extern const char sProcessDownloadVersionGet[] __asm__("s_095b3c48");
extern const char sSendingDownloadControlDLDOWNLOADMODETo[] __asm__("s_095b3cac");
extern const char sBROADCAST[] __asm__("s_095b3cf0");
extern const char sTimeoutForTWAITFOREACHDEVICE[] __asm__("s_095b3d3c");
extern const char sUnhandledTimeoutTWAITFOREACHDEVICE[] __asm__("s_095b3d78");
extern const char sSendDownloadStatusDSANNOUNCECRITICALUNLOCKTo0x3c8[] __asm__("s_095b3e34");
extern const char sGetBlockFailed[] __asm__("s_095b3e70");
extern const char sGetBlockExFailed[] __asm__("s_095b3e88");

void CACtrlSoftwareDownload::processDeviceReadyStateSet(const CSwdlString &name, int hwInstance, int state, int id)
{
    CHBTrace trace(&traceReadyState);
    CSwdlString device;
    device << id << sText << name << hwInstance;
    trace.info(sProcessDeviceReadyStateSet0xIsReady, sPrefix, device.c_str(), id, state == 1 ? sNot : sEmpty);
    if (state == 0)
        m_container->setDeviceReady(device);
    else if (state == 1)
        m_container->setDeviceNotReady(device);
}

void CACtrlSoftwareDownload::processDownloadVersionGet(int version, unsigned id)
{
    CHBTrace trace(&traceVersionGet);
    m_stub->setDownloadVersion(version, id);
    m_stub->sendDownloadVersion(id);
    trace.info(sText2, sPrefix, sProcessDownloadVersionGet);
}

int CACtrlSoftwareDownload::sendDownloadModeToNextDevice()
{
    CHBTrace trace(&traceDlMode);
    int isFound = 0;
    unsigned char hwInstance = 0;
    CSwdlString name;
    CSwdlDownloadModeRequest *request;
    do {
        request = m_downloadModes.next();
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
        trace.info(sSendingDownloadControlDLDOWNLOADMODETo, sPrefix, request->m_name.c_str(), request->m_hwInstance, device->busId());
        m_currentName = request->m_name;
        m_currentInstance = request->m_hwInstance;
        request->m_isSent = 1;
        m_stub->setDownloadControl(sBROADCAST, 0xfff, 1, device->busId());
        m_timers->startWaitAfterSendDownloadMode();
        m_stub->sendDownloadControl(device->busId());
        return 1;
    }
    if (!m_states.isActive()) {
        if (m_container->downloadState().isFinished())
            m_states.setFinalState(4);
        else
            m_states.setState(2);
    }
    m_downloadModes.clear();
    return 0;
}

void CACtrlSoftwareDownload::processWaitForEachDeviceAfterSendDlModeTimeout()
{
    CHBTrace trace(&traceDlModeTimeout);
    trace.info(sTimeoutForTWAITFOREACHDEVICE, sPrefix);
    m_timers->stopWaitAfterSendDownloadMode(0);
    int state = m_states.state();
    if ((state == 11 || state == 8) != 0)
        sendDownloadModeToNextDevice();
    else
        trace.info(sUnhandledTimeoutTWAITFOREACHDEVICE, sPrefix, state);
}

unsigned CACtrlSoftwareDownload::getDeviceID(const CSwdlString &name, unsigned hwInstance)
{
    CHBTrace trace(&traceDeviceId);
    CSwdlDevice *device = m_container->deviceTable().findByName(name, hwInstance);
    return device ? device->busId() : m_ids->mmiId();
}

void CACtrlSoftwareDownload::sendUserAcknowledge(int isAcknowledged)
{
    CHBTrace trace(&traceAcknowledge);
    unsigned id = getDeviceID(m_acknowledgedDevice, m_acknowledgedInstance);
    m_stub->setUserAcknowledge(isAcknowledged, id);
    m_stub->sendUserAcknowledge(id);
    if (!isAcknowledged)
        m_timers->startWaitForDevice(id);
    m_acknowledgedDevice = sEmpty;
    m_acknowledgedInstance = -1;
}

void CACtrlSoftwareDownload::announceAndTriggerCriticalUnlock()
{
    CHBTrace trace(&traceCriticalUnlock);
    trace.info(sSendDownloadStatusDSANNOUNCECRITICALUNLOCKTo0x3c8, sPrefix);
    m_stub->setDownloadStatus(9, 968);
    m_stub->sendDownloadStatus(968);
    m_unlockControl->triggerCriticalUnlock(50);
    m_ids->reset();
}

void CACtrlSoftwareDownload::sendDownloadControlStartDownload(unsigned id)
{
    CHBTrace trace(&traceStartDownload);
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, sEmpty);
    if (!device)
        return;
    m_stub->setDownloadControl(device->name(), id, 8, id);
    m_stub->sendDownloadControl(id);
}

void CACtrlSoftwareDownload::sendGetBlockError(unsigned id, int error)
{
    CHBTrace trace(&traceBlockError);
    int position = 0;
    int positionEx = 0;
    currentDevices()->getProgress(id, position, positionEx);
    if (positionEx == -1) {
        trace.info(sGetBlockFailed, sPrefix);
        m_stub->setGetBlockError(id, 32, error);
    } else {
        trace.info(sGetBlockExFailed, sPrefix);
        m_stub->setGetBlockExError(id, 32, error);
    }
}
