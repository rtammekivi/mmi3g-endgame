/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cf88d8");
extern const char sSwitchToIPod[] __asm__("s_095f05d0");
extern const char sNoQuery[] __asm__("s_095f060c");

void CPIPodPlayerPresCtrl::requestSetActiveMedia(const CMediumInfo &medium, const CLastMode &lastMode, int autoPlay)
{
    CHBTrace trace(&traceSetActiveMedia);
    trace.info(sSwitchToIPod, medium.m_fullId);
    m_tracksessions->mapTracksession(medium.m_id, lastMode.m_position, sNoQuery);
    m_tracksessions->changeActiveMedia(medium.m_id, 0, sNoQuery);
    m_isSkipping = 1;
    m_position = lastMode.m_16;
    if (m_folderSearch.mediumID() != lastMode.m_8) {
        m_folderSkipState = 0;
        m_folderSearch.abort();
    }
    m_iPod.requestSetActiveMedia(lastMode);
}
