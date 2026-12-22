/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 */
#include "CASWDLCurrentDevices.h"

extern const char sCASWDLCurrentDevicesCpp[] __asm__("s_095b324c");

void CASWDLCurrentDevices::clear(unsigned id)
{
    CSwdlLock lock(m_mutex);
    int i = m_events.find(id);
    if (i != -1)
        m_events.remove(i, i);
    i = m_userInfoStates.find(id);
    if (i != -1)
        m_userInfoStates.remove(i, i);
    removeFrom(id, m_userInfoTexts);
    removeFrom(id, m_userInfos);
    removeFrom(id, m_264);
    removeFrom(id, m_fileNames);
    removeFrom(id, m_filePaths);
    removeFrom(id, m_modules);
    removeFrom(id, m_files);
    removeFrom(id, m_360);
    removeFrom(id, m_fileTypes);
    removeFrom(id, m_1bc);
    removeFrom(id, m_current);
    removeFrom(id, m_total);
    removeFrom(id, m_248);
    removeFrom(id, m_140);
    removeFrom(id, m_15c);
    removeFrom(id, m_3c0);
    removeFrom(id, m_430);
    removeFrom(id, m_468);
    removeFrom(id, m_4e0);
    i = m_2ec.find(id);
    if (i != -1)
        m_2ec.remove(i);
    i = m_184.find(id);
    if (i != -1)
        m_184.remove(i, i);
    i = m_1a0.find(id);
    if (i != -1)
        m_1a0.remove(i);
    i = m_openFlags.find(id);
    if (i != -1)
        m_openFlags.remove(i);
    i = m_transfers.find(id);
    if (i != -1) {
        if (m_transfers.valueAt(i)) {
            delete m_transfers.valueAt(i);
            m_transfers.valueAt(i) = 0;
        }
        m_transfers.remove(i, i);
    }
    i = m_buffers.find(id);
    if (i != -1) {
        if (m_buffers.valueAt(i)) {
            delete[] m_buffers.valueAt(i);
            m_buffers.valueAt(i) = 0;
        }
        m_buffers.remove(i);
    }
    i = m_3a0.find(id);
    if (i != -1)
        m_3a0.remove(i);
    i = m_3dc.find(id);
    if (i != -1)
        m_3dc.remove(i);
    i = m_3f8.find(id);
    if (i != -1)
        m_3f8.remove(i);
    i = m_414.find(id);
    if (i != -1)
        m_414.remove(i);
    i = m_openRequests.find(id);
    if (i != -1) {
        CSwdlOpenRequest *request = m_openRequests.valueAt(i);
        if (!request)
            hbAssertFailed(841, sCASWDLCurrentDevicesCpp);
        else
            delete request;
        m_openRequests.remove(i);
    }
    i = m_uploadBuffers.find(id);
    if (i != -1) {
        char *buffer = m_uploadBuffers.valueAt(i);
        if (buffer)
            delete[] buffer;
        m_uploadBuffers.remove(i);
    }
    i = m_328.find(id);
    if (i != -1)
        m_328.remove(i, i);
    i = m_modes.find(id);
    if (i != -1)
        m_modes.remove(i);
    i = m_hardware.find(id);
    if (i != -1)
        m_hardware.remove(i);
    i = m_4a0.find(id);
    if (i != -1)
        m_4a0.remove(i);
    i = m_4bc.find(id);
    if (i != -1)
        m_4bc.remove(i);
    clearLast(id);
}
