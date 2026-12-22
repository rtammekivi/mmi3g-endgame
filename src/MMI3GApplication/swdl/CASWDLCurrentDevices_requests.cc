/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _ZdlPv=0x0807e414 */
#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUnexpectedUnlock __asm__("d_09ce378c");
extern const CHBTraceInfo traceCriticalUnlock __asm__("d_09ce3798");
extern const CHBTraceInfo traceRebooting __asm__("d_09ce3774");
extern const char sEmpty[] __asm__("s_095b3268");
extern const char sGetUnexpectedUnlockOccuredDuringDownloadFor[] __asm__("s_095b3274");
extern const char sGetUnexpectedUnlockOccuredDuringDownloadFor0NotFound[] __asm__("s_095b32a8");
extern const char sGetCriticalUnlockDuringFlashTimeoutFor[] __asm__("s_095b32e8");
extern const char sGetCriticalUnlockDuringFlashTimeoutForFalse[] __asm__("s_095b331c");
extern const char sIsRebooting0NotFound[] __asm__("s_095b3360");
extern const char sIsRebooting[] __asm__("s_095b3380");
extern const char sCASWDLCurrentDevicesCpp[] __asm__("s_095b324c");

void CASWDLCurrentDevices::notifyChanged()
{
    CSwdlLock lock(m_mutex);
    CASWDownloadCtrlDataContainer::instance()->mmiControl()->notify(45, 0xffff, sEmpty, 0);
}

void CASWDLCurrentDevices::getProgress(unsigned id, int &current, int &total) const
{
    CSwdlLock lock(m_mutex);
    int i = m_current.find(id);
    if (i != -1) {
        current = m_current.valueAt(i);
        total = m_total.valueAt(m_total.find(id));
    }
}

void CASWDLCurrentDevices::getFile(unsigned id, CSwdlString &name, CSwdlString &path, int &type) const
{
    CSwdlLock lock(m_mutex);
    int i = m_fileNames.find(id);
    if (i != -1) {
        name = m_fileNames.valueAt(i);
        path = m_filePaths.valueAt(m_filePaths.find(id));
        type = m_fileTypes.valueAt(m_fileTypes.find(id));
    }
}

int CASWDLCurrentDevices::getUnexpectedUnlockOccuredDuringDownload(unsigned id) const
{
    CHBTrace trace(&traceUnexpectedUnlock);
    CSwdlLock lock(m_mutex);
    int i = m_unexpectedUnlocks.find(id);
    if (i != -1) {
        int value = m_unexpectedUnlocks.valueAt(i);
        trace.info(sGetUnexpectedUnlockOccuredDuringDownloadFor, id, value);
        return value;
    }
    trace.info(sGetUnexpectedUnlockOccuredDuringDownloadFor0NotFound, id);
    return 0;
}

int CASWDLCurrentDevices::getCriticalUnlockDuringFlashTimeout(unsigned id) const
{
    CHBTrace trace(&traceCriticalUnlock);
    CSwdlLock lock(m_mutex);
    int i = m_criticalUnlocks.find(id);
    if (i != -1) {
        int value = m_criticalUnlocks.valueAt(i);
        trace.info(sGetCriticalUnlockDuringFlashTimeoutFor, id, value);
        return value;
    }
    trace.info(sGetCriticalUnlockDuringFlashTimeoutForFalse, id);
    return 0;
}

int CASWDLCurrentDevices::isRebooting(unsigned id) const
{
    CHBTrace trace(&traceRebooting);
    int i = m_rebooting.find(id);
    if (i == -1) {
        trace.info(sIsRebooting0NotFound, id);
        return 0;
    }
    int value = m_rebooting.valueAt(i);
    trace.info(sIsRebooting, id, value);
    return value;
}

void CASWDLCurrentDevices::continueOpenRequests() const
{
    CSwdlLock lock(m_mutex);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    for (int i = 0; i < m_openFlags.count(); i++) {
        unsigned id = m_openFlags.at(i).m_id;
        int request = m_openRequests.find(id);
        if (request != -1 && m_openRequests.valueAt(request)->m_handle != -1)
            container->continueOpen(id, m_openFlags.valueAt(i));
    }
}

int CASWDLCurrentDevices::getUserInfo(unsigned id, CSwdlString &text) const
{
    CSwdlLock lock(m_mutex);
    int state = 255;
    int i = m_userInfoStates.find(id);
    if (i != -1)
        state = m_userInfoStates.valueAt(i);
    i = m_userInfoTexts.find(id);
    if (i != -1)
        text = m_userInfoTexts.valueAt(i);
    else
        text = sEmpty;
    return state;
}

void CASWDLCurrentDevices::removeOpenRequest(unsigned id)
{
    CSwdlLock lock(m_mutex);
    int i = m_openRequests.find(id);
    if (i != -1) {
        CSwdlOpenRequest *request = m_openRequests.valueAt(i);
        if (!request)
            hbAssertFailed(1546, sCASWDLCurrentDevicesCpp);
        else
            delete request;
        m_openRequests.remove(i);
    }
}
