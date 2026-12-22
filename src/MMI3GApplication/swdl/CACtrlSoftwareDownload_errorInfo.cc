/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLSummaryContainer.h"

extern const CHBTraceInfo traceErrorInfo __asm__("d_09ce3ac8");
extern const char sCACtrlSoftwareDownloadCpp[] __asm__("s_095b3bd4");
extern const char sDeviceFinishedDownloadWithErrorProceedWith[] __asm__("s_095b4ce4");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sText[] __asm__("s_095b3c40");
extern const char sProcessErrorInfoSet[] __asm__("s_095b4d3c");

void CACtrlSoftwareDownload::processErrorInfoSet(int error, unsigned id)
{
    CHBTrace trace(&traceErrorInfo);
    if (!currentDevices()->isKeepAliveRunning(id) ||
        (m_states.stateOf(id) != 5 && m_states.stateOf(id) != 3 && m_states.stateOf(id) != 9)) {
        m_stub->setErrorInfoError(id, 32, 1);
        return;
    }
    CSwdlDevice *device = currentDescription(id);
    if (!device)
        hbAssertFailed(2536, sCACtrlSoftwareDownloadCpp);
    else
        device->m_updateState = 96;
    trace.info(sDeviceFinishedDownloadWithErrorProceedWith, sPrefix, id, error);
    m_timers->stopWaitForDevice(id);
    m_timers->stopKeepAlive(id, 1);
    m_container->setError(currentDevices()->uniqueName(id), error, sEmpty, -1);
    m_container->setLastError(error);
    CSwdlString path = currentDevices()->versionOf(id);
    int isTransfer = 0;
    if (path == m_uploadPath || path == m_downloadPath)
        isTransfer = 1;
    CSwdlString name;
    CSwdlString file;
    int type = -1;
    currentDevices()->getFile(id, name, file, type);
    m_container->summary()->setModuleToError(m_container, currentDevices()->name(id),
                                             isTransfer ? currentDevices()->variantOf(id) : CSwdlString(sEmpty),
                                             currentDevices()->instanceOf(id), isTransfer ? type : -1,
                                             isTransfer ? path == m_downloadPath : 0, 0, error);
    if (m_timers->isWaitingForReconnect(id)) {
        m_stub->setErrorInfoError(id, 32, 40);
        return;
    }
    m_container->setAborted(id);
    trace.info(sText, sPrefix, sProcessErrorInfoSet);
}
