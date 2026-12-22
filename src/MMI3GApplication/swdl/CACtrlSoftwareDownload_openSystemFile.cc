/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLSummaryContainer.h"
#include "CSwdlDataTarget.h"

extern const CHBTraceInfo traceOpenSystemFile __asm__("d_09ce3b40");
extern const char sTmpSWDLDelayOpenSystemFile[] __asm__("s_095b42f4");
extern const char sOpenSystemFileIsDelayedFor75Sec[] __asm__("s_095b4314");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sNotAllowedForDevice[] __asm__("s_095b4344");
extern const char sThereAlreadyIsAnOpenFileRejecting[] __asm__("s_095b4368");
extern const char sCallOpenSystemFile[] __asm__("s_095b4398");
extern const char sErrorGotNoFilehandleBack[] __asm__("s_095b3f3c");
extern const char sCurrentHandle[] __asm__("s_095b43b4");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sText[] __asm__("s_095b3c40");
extern const char sProcessOpenSystemFileStartResult[] __asm__("s_095b43d0");

void CACtrlSoftwareDownload::processOpenSystemFileStartResult(const CSwdlString &device, const CSwdlString &file, int type,
                                                              int direction, unsigned id)
{
    CHBTrace trace(&traceOpenSystemFile);
    CAGetFFSDataTarget target;
    if (target.exists(sTmpSWDLDelayOpenSystemFile, 0)) {
        trace.info(sOpenSystemFileIsDelayedFor75Sec, sPrefix);
        m_unlockControl->triggerCriticalUnlock(7500);
    }
    if (!currentDevices()->isKeepAliveRunning(id) || m_states.stateOf(id) != 5) {
        trace.info(sNotAllowedForDevice, sPrefix, id);
        m_states.setAborted(id);
        m_stub->setOpenSystemFileError(id, 32, 1);
        return;
    }
    if (currentDevices()->transferState(id) != 0) {
        trace.info(sThereAlreadyIsAnOpenFileRejecting, sPrefix);
        m_stub->setOpenSystemFileError(id, 32, 36);
        return;
    }
    currentDevices()->setRequestedFile(id, device, file, type);
    m_processingCount = 0;
    trace.info(sCallOpenSystemFile, sPrefix);
    int handle = m_container->openSystemFile(id, device, file, type, direction);
    if (!handle) {
        currentDevices()->setInstance(0, id);
        trace.info(sErrorGotNoFilehandleBack, sPrefix);
        m_stub->setOpenSystemFileError(id, 32, 33);
        return;
    }
    currentDevices()->setHandle(handle, id);
    trace.info(sCurrentHandle, sPrefix, handle);
    CASWDLUpdateResult *result = 0;
    currentDevices()->setTransferState(id, 1);
    m_timers->startOpenFile(id);
    currentDevices()->setEvent(id, 4, 1);
    unsigned instance = currentDevices()->instanceOf(id);
    switch (direction) {
    case 1:
        currentDevices()->setOpenMode(id, 2);
        setFile(id, file, m_uploadPath);
        result = m_container->summary()->find(device, file, instance, 0);
        break;
    case 0:
        currentDevices()->setOpenMode(id, 1);
        setFile(id, file, m_downloadPath);
        result = m_container->summary()->find(device, file, instance, 1);
        break;
    default:
        setFile(id, file, sEmpty);
        break;
    }
    if (result)
        currentDevices()->setProgress(id, result->m_installed, result->m_target);
    trace.info(sText, sPrefix, sProcessOpenSystemFileStartResult);
}

