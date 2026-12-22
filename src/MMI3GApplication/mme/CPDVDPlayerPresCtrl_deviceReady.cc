/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPDVDPlayerPresCtrl.h"

extern const CHBTraceInfo traceSetDeviceIsReadyForPlayback __asm__("d_09cf8cd0");
extern const char msgPlaymodeRange[] __asm__("s_095f7e60");
extern const char msgPlaymodeListEmpty[] __asm__("s_095f7e9c");
extern const char msgSetDeviceIsReady[] __asm__("s_095f7ec8");
extern const char emptyName[] __asm__("s_095f6d00");

void getMediumQuery(unsigned mediumID, CHBString &query) __asm__("FUN_087c2ce0");

void CPDVDPlayerPresCtrl::setDeviceIsReadyForPlayback(const unsigned long long &entryID, const long long &folderID,
                                                      int b, int c, const long long &contentType)
{
    CHBTrace trace(&traceSetDeviceIsReadyForPlayback);
    if (m_playmode >= m_model->m_modes.m_count || m_playmode < 0) {
        trace.warning(msgPlaymodeRange, m_model->m_modes.m_count, m_playmode);
        if (m_model->m_modes.m_count > 0)
            m_playmode = 0;
        else
            trace.warning(msgPlaymodeListEmpty);
    }
    m_model->vf16(m_playmode);
    trace.info(msgSetDeviceIsReady, m_model->m_mediumID, m_state, entryID, m_readyEntryID, folderID, m_playmode,
               m_timePos, contentType);
    if (entryID != m_readyEntryID && entryID > 0) {
        if (m_readyEntryID != 0)
            m_timePos = 0;
        m_readyEntryID = entryID;
    }
    CHBString query;
    getMediumQuery(m_model->m_mediumID, query);
    m_tracksessions->setDeviceIsReadyForPlayback(m_readyEntryID, m_timePos, query, CHBString(emptyName));
}
