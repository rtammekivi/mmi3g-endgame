/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceReopen __asm__("d_09ce3918");
extern const CHBTraceInfo traceControlAborted __asm__("d_09ce393c");
extern const CHBTraceInfo traceControlAvailable __asm__("d_09ce3a50");
extern const CHBTraceInfo traceOpenProcessing __asm__("d_09ce3a5c");
extern const CHBTraceInfo traceGetBlockProcessing __asm__("d_09ce3948");
extern const CHBTraceInfo traceDelayTimeout __asm__("d_09ce39d8");
extern const char sErrorGotNoFilehandleBack[] __asm__("s_095b3f3c");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sSendingDownloadAvailableToDevice[] __asm__("s_095b3f64");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sOpenProcessing[] __asm__("s_095b3f98");
extern const char sInvalidOpenProcessingWeStopIt[] __asm__("s_095b3fb0");
extern const char sInvalidGetBlockProcessingWeReStopIt[] __asm__("s_095b3fdc");
extern const char sTimeoutForTWAITFORDELAYSEND[] __asm__("s_095b4010");
extern const char sUnhandledTimeoutTWAITFORDELAYSEND[] __asm__("s_095b4048");

void CACtrlSoftwareDownload::reopenFile(unsigned id)
{
    CHBTrace trace(&traceReopen);
    m_container->closeFile(id);
    m_processingCount = 0;
    int mode = currentDevices()->openMode(id);
    if (mode == 0) {
        CSwdlString path = currentDevices()->filePath(id);
        int handle = m_container->openFile(id, path, 1);
        if (!handle) {
            currentDevices()->setInstance(0, id);
            m_stub->setOpenFileError(id, 32, 33);
            return;
        }
        currentDevices()->setHandle(handle, id);
    } else if (mode == 1 || mode == 2) {
        int isUpload = mode == 2;
        CSwdlString name;
        CSwdlString path;
        int type = -1;
        currentDevices()->getFile(id, name, path, type);
        int handle = m_container->openSystemFile(id, name, path, type, isUpload);
        if (!handle) {
            trace.info(sErrorGotNoFilehandleBack, sPrefix);
            currentDevices()->setInstance(0, id);
            if (currentDevices()->isReadRetried(id))
                sendGetBlockError(id, 78);
            else
                m_stub->setOpenSystemFileError(id, 32, 78);
            return;
        }
        currentDevices()->setHandle(handle, id);
        currentDevices()->setEvent(id, 4, 1);
    }
}

void CACtrlSoftwareDownload::sendDownloadControlAborted(unsigned id)
{
    CHBTrace trace(&traceControlAborted);
    for (signed char i = 0; i < currentDevices()->count(); i++) {
        unsigned device = currentDevices()->idAt(i);
        if (id == m_ids->mmiId() || id == device) {
            m_stub->setDownloadControl(currentDevices()->name(device), device, 3, device);
            m_stub->sendDownloadControl(device);
            if (id == m_ids->mmiId())
                break;
        }
    }
}

int CACtrlSoftwareDownload::sendDownloadControlAvailable(unsigned id, int isDelayAllowed)
{
    CHBTrace trace(&traceControlAvailable);
    CSwdlString name = currentDevices()->name(id);
    if (isDelayAllowed && m_container->isDelayRequired(name)) {
        m_timers->startDelaySendDownloadAvailable(id);
        currentDevices()->setEvent(id, 10, 1);
        currentDevices()->removeAvailable(id);
        return 0;
    }
    trace.info(sSendingDownloadAvailableToDevice, sPrefix, name.c_str(), id);
    m_stub->setDownloadControl(name, id, 2, id);
    m_stub->sendDownloadControl(id);
    m_container->mmiControl()->notify(46, id, sEmpty, 0);
    currentDevices()->clearLast(id);
    return 1;
}

void CACtrlSoftwareDownload::processOpenProcessing(unsigned id)
{
    CHBTrace trace(&traceOpenProcessing);
    trace.info(sOpenProcessing, sPrefix);
    if (m_states.stateOf(id) != 5 || currentDevices()->transferState(id) != 1) {
        trace.info(sInvalidOpenProcessingWeStopIt, sPrefix);
        m_timers->stopFileProcessing(id);
        return;
    }
    if (!m_isErrorShown && m_processingCount % 12 == 0)
        currentDevices()->setEvent(id, 4, 1);
    if (!currentDevices()->isReadRetried(id)) {
        if (!currentDevices()->openMode(id))
            m_stub->sendOpenFileProcessing(id);
        else
            m_stub->sendOpenSystemFileProcessing(id);
    }
    countProcessing(id);
}

void CACtrlSoftwareDownload::processGetBlockProcessing(unsigned id)
{
    CHBTrace trace(&traceGetBlockProcessing);
    int state = currentDevices()->transferState(id);
    if (m_states.stateOf(id) != 5 || (state != 3 && (!currentDevices()->isReadRetried(id) || state != 1))) {
        trace.info(sInvalidGetBlockProcessingWeReStopIt, sPrefix);
        m_timers->stopFileProcessing(id);
        return;
    }
    int position = 0;
    int positionEx = 0;
    currentDevices()->getProgress(id, position, positionEx);
    if (positionEx == -1)
        m_stub->sendGetBlockProcessing(id);
    else
        m_stub->sendGetBlockExProcessing(id);
    countProcessing(id);
    unsigned instance = currentDevices()->idOfInstance(id);
    m_container->setBlockProcessing(id, instance);
}

void CACtrlSoftwareDownload::processWaitForDelaySendDownloadAvailable(unsigned id)
{
    CHBTrace trace(&traceDelayTimeout);
    trace.info(sTimeoutForTWAITFORDELAYSEND, sPrefix);
    m_timers->stopDelaySendDownloadAvailable(id);
    if (m_states.stateOf(id) == 3) {
        sendDownloadControlAvailable(id, 0);
        if (!m_container->downloadState().isFinished())
            currentDevices()->setEvent(id, 9, 1);
        currentDevices()->removeAvailable(id);
        m_timers->startWaitForDevice(id);
    } else {
        trace.info(sUnhandledTimeoutTWAITFORDELAYSEND, sPrefix);
    }
}
