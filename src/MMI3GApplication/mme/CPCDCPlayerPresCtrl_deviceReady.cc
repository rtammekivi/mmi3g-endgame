/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListI13CPlaybackModeEixEi=0x0878541c */
#include "CPCDCPlayerPresCtrl.h"

extern const CHBTraceInfo traceDeviceReady __asm__("d_09cf91fc");
extern const char sqlLibraryRoot[] __asm__("s_095febb0");
extern const char msgDeviceReady[] __asm__("s_095febd8");
extern const char msgMediumChanged[] __asm__("s_095fec74");
extern const char emptyName[] __asm__("s_095fe4c8");

void CPCDCPlayerPresCtrl::setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID,
                                                      int b, int c, const long long &contentType)
{
    if (!isActive())
        return;
    CHBTrace trace(&traceDeviceReady);
    CHBString query(sqlLibraryRoot);
    m_model->vf16(m_playmode);
    trace.info(msgDeviceReady, entryID, m_entryID, folderID, m_state, m_playmode, m_timePos, contentType);
    m_sync.setFolderForPlayMode(m_playmode, folderID, entryID, b, c, contentType, query);
    if (entryID != m_entryID && entryID > 0) {
        if (m_entryID != 0)
            m_timePos = 0;
        m_entryID = entryID;
    }
    long long medium = m_sync.medium().m_mediumID;
    if (m_tracksessions->activeMedium() != (unsigned)medium) {
        trace.warning(msgMediumChanged);
        m_tracksessions->changeActiveMedia(m_sync.medium().m_mediumID, 0, CHBString(emptyName));
    }
    m_tracksessions->setDeviceIsReadyForPlayback(m_entryID, m_timePos, query, CHBString(emptyName));
    setPlaybackMode(m_model->modes()[m_playmode]);
}
