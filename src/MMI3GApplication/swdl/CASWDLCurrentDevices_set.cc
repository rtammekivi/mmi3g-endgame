/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _ZNK7CHBListIjEixEi=0x080a0610 _Znaj=0x0807e760 _Znwj=0x0807e738 */
#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCriticalUnlock __asm__("d_09ce37b0");
template <> const unsigned &CHBList<unsigned>::operator[](int i) const;
extern const char sEmpty[] __asm__("s_095b3268");
extern const char sDetectedCriticalUnlockDuringFlashTimeout[] __asm__("s_095b3504");
extern const char sDetectedCriticalUnlockDuringFlashTimeoutFor[] __asm__("s_095b3534");
extern const char sCASWDLCurrentDevicesCpp[] __asm__("s_095b324c");

void CASWDLCurrentDevices::setInstance(unsigned id, unsigned instance)
{
    CSwdlLock lock(m_mutex);
    m_1f4.set(instance, id);
}

void CASWDLCurrentDevices::clearFiles(unsigned id)
{
    CSwdlLock lock(m_mutex);
    if (id == 0xffff) {
        for (int i = 0; i < m_modules.count(); i++) {
            unsigned device = m_modules.at(i).m_id;
            m_modules.set(device, sEmpty);
            m_files.set(device, sEmpty);
            setProgress(device, -1, -1);
        }
    } else {
        m_modules.set(id, sEmpty);
        m_files.set(id, sEmpty);
        setProgress(id, -1, -1);
    }
}

void CASWDLCurrentDevices::setEvent(unsigned id, int event, int isNotified)
{
    CSwdlLock lock(m_mutex);
    if (eventOf(id) != event) {
        m_events.set(id, event);
        if (isNotified)
            CASWDownloadCtrlDataContainer::instance()->mmiControl()->notify(5, id, sEmpty, 0);
    }
}

void CASWDLCurrentDevices::setCriticalUnlockDuringFlashTimeout(const CHBList<unsigned> &ids)
{
    CHBTrace trace(&traceCriticalUnlock);
    CSwdlLock lock(m_mutex);
    trace.info(sDetectedCriticalUnlockDuringFlashTimeout);
    for (int i = 0; i < ids.count(); i++) {
        trace.info(sDetectedCriticalUnlockDuringFlashTimeoutFor, ids[i]);
        m_criticalUnlocks.set(ids[i], 1);
    }
}

char *CASWDLCurrentDevices::uploadBuffer(unsigned id)
{
    CSwdlLock lock(m_mutex);
    int i = m_uploadBuffers.find(id);
    if (i != -1)
        return m_uploadBuffers.valueAt(i);
    char *buffer = new char[4032];
    m_uploadBuffers.set(id, buffer);
    return buffer;
}

CSwdlOpenRequest *CASWDLCurrentDevices::openRequest(unsigned id)
{
    CSwdlLock lock(m_mutex);
    int i = m_openRequests.find(id);
    if (i == -1) {
        CSwdlOpenRequest *request = new CSwdlOpenRequest;
        if (!request)
            hbAssertFailed(1510, sCASWDLCurrentDevicesCpp);
        request->m_handle = -1;
        m_openRequests.set(id, request);
        return request;
    }
    return m_openRequests.valueAt(i);
}
