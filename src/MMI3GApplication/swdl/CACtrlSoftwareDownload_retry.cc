/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceContinue __asm__("d_09ce390c");
extern const CHBTraceInfo traceDevicesTimeout __asm__("d_09ce3a80");
extern const CHBTraceInfo traceGetBlockError __asm__("d_09ce3960");
extern const CHBTraceInfo traceKeepAliveStart __asm__("d_09ce3aec");
extern const CHBTraceInfo traceProgressBar __asm__("d_09ce3af8");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sContinueAfterCDErrorRetry[] __asm__("s_095b4088");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sSendErrorAfterUserSelectedNoRetry[] __asm__("s_095b40b0");
extern const char sTimeoutForTWAITFORDEVICES[] __asm__("s_095b40e0");
extern const char sUpdateIsInProgressDoNothingHere[] __asm__("s_095b4104");
extern const char sProcessGetBlockExError[] __asm__("s_095b4130");
extern const char sRejectedKeepAliveByDevice0x[] __asm__("s_095b41f4");
extern const char sText[] __asm__("s_095b3c40");
extern const char sProcessKeepAliveStart[] __asm__("s_095b421c");
extern const char sProgress[] __asm__("s_095b4238");
extern const char sProcessProgressBarSet[] __asm__("s_095b424c");

void CACtrlSoftwareDownload::setFile(unsigned id, const CSwdlString &name, const CSwdlString &path)
{
    currentDevices()->setFile(id, name, path);
    CSwdlDevice *device = m_container->deviceTable().findByBusId(id, sEmpty);
    if (m_log)
        m_log->close(device->name(), device->hardware());
}

void CACtrlSoftwareDownload::clearFile(unsigned id)
{
    currentDevices()->clearFiles(id);
    if (m_ids->mmiId() != id) {
        CSwdlDevice *device = m_container->deviceTable().findByBusId(id, sEmpty);
        if (m_log)
            m_log->close(device->name(), device->hardware());
    }
}

void CACtrlSoftwareDownload::continueAfterCDError(int isRetry, unsigned id)
{
    CHBTrace trace(&traceContinue);
    trace.info(sContinueAfterCDErrorRetry, sPrefix, isRetry);
    logUserDecision(isRetry, id);
    currentDevices()->setEvent(id, 12, 1);
    m_isErrorShown = 0;
    if (isRetry) {
        if (currentDevices()->transferState(id) == 1) {
            reopenFile(id);
        } else if (currentDevices()->transferState(id) == 3) {
            currentDevices()->setReadRetried(id, 1);
            currentDevices()->setTransferState(id, 1);
            reopenFile(id);
        }
    } else {
        if (currentDevices()->transferState(id) == 1) {
            if (!currentDevices()->openMode(id))
                m_stub->setOpenFileError(id, 32, errorCode(id, 1));
            else
                m_stub->setOpenSystemFileError(id, 32, errorCode(id, 1));
        } else if (currentDevices()->transferState(id) == 3) {
            trace.info(sSendErrorAfterUserSelectedNoRetry, sPrefix);
            sendGetBlockError(id, errorCode(id, 0));
        }
        currentDevices()->clearTransfer(id);
        clearFile(id);
        m_container->closeFile(id);
        abortDownload(1, id);
    }
}

void CACtrlSoftwareDownload::processWaitForDevicesTimeout()
{
    CHBTrace trace(&traceDevicesTimeout);
    trace.info(sTimeoutForTWAITFORDEVICES, sPrefix);
    m_timers->stopWaitAfterStartApplication(1);
    currentDevices()->checkReconnected();
    CSwdlString missing;
    if (m_container->downloadState().isFinished())
        missing = currentDevices()->missingDevices(0);
    CASWDownloadCtrlDataContainer *container = m_container;
    int isMissing = container->checkMissing(container->downloadState().isFinished(), missing);
    if (m_states.state() != 2 && m_states.allReached(4) && m_states.allReached(3) && m_states.allReached(9) &&
        m_states.state() != 8) {
        m_states.continueUpdate();
        return;
    }
    if (m_states.allReached(3) && m_states.allReached(9)) {
        if (!isMissing)
            continueDownload(m_ids->mmiId());
        else
            m_container->reportMissing();
    } else {
        m_states.continueUpdate();
        trace.info(sUpdateIsInProgressDoNothingHere, sPrefix);
    }
}

void CACtrlSoftwareDownload::processGetBlockError(int handle)
{
    CHBTrace trace(&traceGetBlockError);
    unsigned id = currentDevices()->idOfHandle(handle);
    if (m_states.stateOf(id) != 5 || currentDevices()->transferState(id) != 3)
        return;
    m_timers->stopFileProcessing(id);
    currentDevices()->setTransferState(id, 2);
    trace.info(sProcessGetBlockExError, sPrefix);
    sendGetBlockError(id, 35);
}

void CACtrlSoftwareDownload::processKeepAliveStart(unsigned id)
{
    CHBTrace trace(&traceKeepAliveStart);
    if (!currentDevices()->isKeepAliveRunning(id) || m_states.stateOf(id) != 5) {
        m_stub->setKeepAliveError(id, 32, 1);
        trace.info(sRejectedKeepAliveByDevice0x, sPrefix, id);
        m_states.setAborted(id);
    } else {
        keepAliveProcessing(id);
    }
    trace.info(sText, sPrefix, sProcessKeepAliveStart);
}

void CACtrlSoftwareDownload::processProgressBarSet(int progress, unsigned id)
{
    CHBTrace trace(&traceProgressBar);
    if (!currentDevices()->isKeepAliveRunning(id) || m_states.stateOf(id) != 5) {
        m_stub->setProgressBarError(id, 32, 1);
        return;
    }
    trace.info(sProgress, sPrefix, progress);
    currentDevices()->setHardware(id, progress, 1);
    trace.info(sText, sPrefix, sProcessProgressBarSet);
}
