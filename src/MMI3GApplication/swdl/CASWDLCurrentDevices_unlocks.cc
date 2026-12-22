/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUnexpectedUnlock __asm__("d_09ce37a4");
extern const char sCASWDLCurrentDevicesCpp[] __asm__("s_095b324c");
extern const char sATTENTIONDetectedUnexpectedUnlockFor[] __asm__("s_095b3580");
extern const char sATTENTIONDetectedUnexpectedUnlockForGeneralEntry[] __asm__("s_095b35b4");

static inline int isUnexpected(const int &isRebootExpected, const int &isRebooting)
{
    return !isRebootExpected || !isRebooting;
}

CSwdlInflateData &CASWDLCurrentDevices::inflateData(unsigned id, int isRequired)
{
    CSwdlLock lock(m_mutex);
    int i = m_inflateData.find(id);
    if (i == -1) {
        if (isRequired)
            hbAssertFailed(1792, sCASWDLCurrentDevicesCpp);
        CSwdlInflateData info;
        info.m_allocate = 0;
        info.m_free = 0;
        info.m_opaque = 0;
        m_inflateData.set(id, info);
        i = m_inflateData.find(id);
        if (i == -1)
            hbAssertFailed(1801, sCASWDLCurrentDevicesCpp);
    }
    return m_inflateData.valueAt(i);
}

void CASWDLCurrentDevices::checkUnexpectedUnlocks(int isRebootExpected)
{
    CHBTrace trace(&traceUnexpectedUnlock);
    CSwdlLock lock(m_mutex);
    m_unexpectedUnlocks.clear();
    for (int i = 0; i < m_devices.count(); i++) {
        unsigned id = m_devices.at(i).m_id;
        if (isUnexpected(isRebootExpected, isRebooting(id))) {
            m_unexpectedUnlocks.set(id, 1);
            trace.info(sATTENTIONDetectedUnexpectedUnlockFor, id);
        }
    }
    if (!isRebootExpected) {
        m_unexpectedUnlocks.set(0xffff, 1);
        trace.info(sATTENTIONDetectedUnexpectedUnlockForGeneralEntry, 0xffff);
    }
}

void CASWDLCurrentDevices::setUnexpectedUnlockOccuredDuringDownload(int isExpected)
{
    CHBTrace trace(&traceUnexpectedUnlock);
    CSwdlLock lock(m_mutex);
    m_unexpectedUnlocks.clear();
    if (!isExpected) {
        for (int i = 0; i < m_devices.count(); i++) {
            m_unexpectedUnlocks.set(m_devices.at(i).m_id, 1);
            if (trace.isEnabled(64))
                trace.debug(sATTENTIONDetectedUnexpectedUnlockFor, m_devices.at(i).m_id);
        }
        m_unexpectedUnlocks.set(0xffff, 1);
        trace.info(sATTENTIONDetectedUnexpectedUnlockForGeneralEntry, 0xffff);
    }
}
