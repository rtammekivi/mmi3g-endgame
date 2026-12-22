/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo traceUpdateStationName __asm__("d_09d07f50");
extern const CHBString emptyStationName __asm__("d_09a6b4c0");
extern const char sIrcLog[] __asm__("s_097131e8");
extern const char sNewStationName[] __asm__("s_097131fc");

void ircLog(unsigned char status, const char *text, int a, int b) __asm__("FUN_090285b4");

static inline int isIdle(int status)
{
    return status == 0 || status == 14;
}

void CTunerAnnouncementPresCtrl::updateStationName()
{
    CHBTrace trace(&traceUpdateStationName);
    CSPHTunerAnnouncementStub *stub = this;
    if (isIdle(getStatus())) {
        stub->updateStationName(emptyStationName);
    } else if ((unsigned)(getStatus() - 1) <= 1) {
        if (!m_fmStationName.isEmpty())
            stub->updateStationName(m_fmStationName);
    } else {
        if (!m_dabStationName.isEmpty())
            stub->updateStationName(m_dabStationName);
    }
    if (m_ircStatus) {
        if (trace.isEnabled(64))
            trace.debug(sIrcLog, announcementStatusName(m_ircStatus), getStationName().c_str());
        ircLog(m_ircStatus, getStationName().c_str(), 0, 0);
        m_ircStatus = 0;
    }
    if (trace.isEnabled(64))
        trace.debug(sNewStationName, getStationName().c_str());
}
