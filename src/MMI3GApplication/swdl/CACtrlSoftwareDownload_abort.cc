/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLSummaryContainer.h"

extern const CHBTraceInfo traceAbort __asm__("d_09ce38ac");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sUser[] __asm__("s_095b495c");
extern const char sAbortDownload[] __asm__("s_095b4964");

void CACtrlSoftwareDownload::abortDownload(int reason, unsigned id)
{
    CHBTrace trace(&traceAbort);
    stopFileProcessing(id);
    if (currentDevices()->isKeepAliveRequested(id))
        currentDevices()->clearKeepAlive(id);
    CSwdlString path = currentDevices()->versionOf(id);
    int isTransfer = 0;
    if (path == m_uploadPath || path == m_downloadPath)
        isTransfer = 1;
    int error = 4;
    if (reason == 0) {
        m_container->logEvent(m_isAbortedByUser ? CSwdlString(sUser) : currentDevices()->uniqueName(id),
                              m_isAbortedByUser ? 257 : 256, sEmpty, -1);
        error = 1;
    } else if (reason == 1) {
        error = 2;
    } else if (reason == 2) {
        m_container->logEvent(currentDevices()->uniqueName(id), 294, sEmpty, -1);
        error = 3;
    }
    if (reason == 2 && !currentDevices()->count())
        m_isAbortedByUser = 1;
    CSwdlString name;
    CSwdlString file;
    int type = -1;
    currentDevices()->getFile(id, name, file, type);
    if (!m_isAbortedByUser)
        m_container->summary()->setModuleToError(m_container, currentDevices()->name(id),
                                                 isTransfer ? currentDevices()->variantOf(id) : CSwdlString(sEmpty),
                                                 currentDevices()->instanceOf(id), type,
                                                 isTransfer ? path == m_downloadPath : 0, error, 0);
    if (m_isAbortedByUser)
        m_container->summary()->checkDevices(m_container, m_container->deviceTable());
    currentDevices()->clearTransfer(id);
    clearFile(id);
    m_container->closeFile(id);
    m_timers->stopDeviceAborted(id);
    CSwdlDevice *device = m_isAbortedByUser ? 0 : currentDescription(id);
    trace.info(sAbortDownload, sPrefix, id, device);
    if (device) {
        device->m_updateState = 40;
        sendDownloadControlAborted(id);
        m_timers->startDeviceAborted(id);
    } else {
        processTimerDeviceAborted(id);
    }
}
