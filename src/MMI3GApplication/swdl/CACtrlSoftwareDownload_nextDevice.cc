/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls -fno-defer-pop */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlIdVectorD1Ev=0x0865bc1c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceNext __asm__("d_09ce3a20");
extern const CHBTraceInfo traceUnlock __asm__("d_09ce39fc");
extern const char sProcessNextDeviceCurrentDevicesContinueWithDevice[] __asm__("s_095b51ac");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sEmpty[] __asm__("s_095b3bfc");
extern const char sContinuingDownloadDevice[] __asm__("s_095b51f8");
extern const char sCurrentDevice[] __asm__("s_095b5220");
extern const char sWeVeReachedTheNumberOfMax[] __asm__("s_095b5244");
extern const char sEndDownloadDueToRequestEndDownload[] __asm__("s_095b5280");
extern const char sUpdateOf0xIsNotStartedYet[] __asm__("s_095b52b0");
extern const char sCurrentBlockSize[] __asm__("s_095b52ec");
extern const char sNoDeviceFoundToUpdate[] __asm__("s_095b530c");
extern const char sNoDeviceFoundToUpdateButThere[] __asm__("s_095b5330");

void CACtrlSoftwareDownload::processNextDevice(unsigned id)
{
    CHBTrace trace(&traceNext);
    trace.info(sProcessNextDeviceCurrentDevicesContinueWithDevice, sPrefix, currentDevices()->dumpIds().c_str(), id);
    if (currentDevices()->count() == 0 && !m_container->downloadState().isFinished())
        currentDevices()->setEvent(id, 13, 1);
    if (id != 0) {
        CSwdlDevice *device = m_container->deviceTable().findByBusId(id, CSwdlString(sEmpty));
        setDescription(id, device);
        if (device && device->deviceType() == 2) {
            trace.info(sContinuingDownloadDevice, sPrefix, id);
            m_blockSizes.set(id, device->m_30);
            clearFile(id);
            m_states.setStateOf(3, id);
            if (sendDownloadControlAvailable(id, 1)) {
                if (!m_container->downloadState().isFinished())
                    currentDevices()->setEvent(id, 9, 1);
                currentDevices()->removeAvailable(id);
                m_timers->startWaitForDevice(id);
            }
            return;
        }
        currentDevices()->removeAvailable(id);
    }
    unsigned nextId = m_container->newMmiId(0);
    nextId = updateMmiAsLastDevice(nextId, 0);
    CSwdlDevice *next = 0;
    int isCurrent = 0;
    if (m_ids->mmiId() != nextId) {
        trace.info(sCurrentDevice, sPrefix, nextId);
        next = m_container->deviceTable().findByBusId(nextId, CSwdlString(sEmpty));
        unsigned char index = next->index();
        isCurrent = currentDevices()->contains(next->name(), index);
    }
    int previousCount = currentDevices()->count();
    CSwdlIdVector obsolete = currentDevices()->removeObsoleteDevices();
    for (int i = 0; i < obsolete.count(); i++) {
        currentDevices()->clearTransfer(obsolete[i]);
        currentDevices()->clearFiles(obsolete[i]);
        m_container->closeFile(obsolete[i]);
        m_timers->stopDeviceAborted(obsolete[i]);
    }
    int count = currentDevices()->count();
    if (count >= m_container->maximumDevices() && !currentDevices()->isKeepAliveRunning(nextId) && !isCurrent) {
        trace.info(sWeVeReachedTheNumberOfMax, sPrefix, m_container->maximumDevices(), previousCount, count);
        return;
    }
    if (m_container->areDevicesLogged()) {
        trace.info(sEndDownloadDueToRequestEndDownload, sPrefix);
        m_container->clearDevicesLogged();
        finishDownload(0);
        return;
    }
    if (isBlockedByExclusiveUpdate(nextId)) {
        trace.info(sUpdateOf0xIsNotStartedYet, sPrefix, nextId);
        return;
    }
    if (m_ids->mmiId() != nextId) {
        trace.info(sCurrentDevice, sPrefix, nextId);
        setDescription(nextId, next);
        CSwdlString name = next->name();
        unsigned char index = next->index();
        unsigned blockSize = next->m_30;
        m_blockSizes.set(nextId, blockSize);
        currentDevices()->add(nextId, name, index, blockSize);
        trace.info(sCurrentBlockSize, sPrefix, blockSize);
        clearFile(nextId);
        m_states.setStateOf(3, nextId);
        if (sendDownloadControlAvailable(nextId, 1)) {
            if (!m_container->downloadState().isFinished())
                currentDevices()->setEvent(nextId, 9, 1);
            currentDevices()->removeAvailable(nextId);
            m_timers->startWaitForDevice(nextId);
        }
    } else if (currentDevices()->count() == 0) {
        trace.info(sNoDeviceFoundToUpdate, sPrefix);
        finishDownload(0);
        m_descriptions.clear();
    } else {
        trace.info(sNoDeviceFoundToUpdateButThere, sPrefix, currentDevices()->count());
    }
}

