/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0879b820 */
#include "CPCDCPlayerPresCtrl.h"

enum { STATE_ACTIVATING = 2 };

extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cf9310");
extern const char msgModeDiffers[] __asm__("s_095feb74");
extern const char emptyName[] __asm__("s_095fe4c8");

void CPCDCPlayerPresCtrl::requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int)
{
    CHBTrace trace(&traceSetActiveMedia);
    CLastMode mode(lastMode);
    if (mode.m_dbl != m_browseMode || mode.m_48 != m_contentFilter) {
        trace.info(msgModeDiffers);
        mode.makeEmpty(medium, medium.m_fullId, medium.m_name);
        mode.m_dbl = m_browseMode;
        mode.m_48 = m_contentFilter;
    }
    m_model->vf4(mode.m_dbl);
    m_model->vf5(mode.m_48);
    m_state = STATE_ACTIVATING;
    m_stamp = m_model->playPosition().m_id;
    m_entryID = mode.m_24;
    m_timePos = mode.m_16;
    m_startPosition = mode.m_position;
    m_fileName = emptyName;
    m_flags = 0;
    m_lastMedium = medium;
    m_tracksessions->changeActiveMedia(medium.m_id, mode.m_position, CHBString(emptyName));
    m_sync.setActiveMedia(mode);
}
