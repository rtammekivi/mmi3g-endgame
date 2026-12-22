/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo d_09d07f38 __asm__("d_09d07f38");
extern const CHBTraceInfo d_09d0801c __asm__("d_09d0801c");
extern const char s_09712c10[] __asm__("s_09712c10");
extern const char s_09712c2c[] __asm__("s_09712c2c");
extern const char s_09712c3c[] __asm__("s_09712c3c");
extern const char s_09712c50[] __asm__("s_09712c50");
extern const char s_09712c6c[] __asm__("s_09712c6c");
extern const char s_09712c84[] __asm__("s_09712c84");
extern const CHBTraceInfo d_09d08028 __asm__("d_09d08028");
extern const char s_0971340c[] __asm__("s_0971340c");

int setDABMask(int mask)
{
    CHBTrace trace(&d_09d07f38);
    int dabMask = 0;
    if ((mask & 16) > 0)
        dabMask |= 4;
    if ((mask & 32) > 0)
        dabMask |= 8;
    if ((mask & 64) > 0)
        dabMask |= 16;
    if ((mask & 128) > 0)
        dabMask |= 32;
    if ((mask & 256) > 0)
        dabMask |= 64;
    if ((mask & 512) > 0)
        dabMask |= 128;
    if ((mask & 1024) > 0)
        dabMask |= 256;
    if ((mask & 2048) > 0)
        dabMask |= 512;
    if ((mask & 4096) > 0)
        dabMask |= 1024;
    return dabMask;
}

void CTunerAnnouncementPresCtrl::requestAbort(const unsigned short &type)
{
    CHBTrace trace(&d_09d0801c);
    trace.info(s_09712c10, type);
    if (m_fmEngineering) {
        if ((type & 1) > 0) {
            trace.info(s_09712c2c);
            m_fmEngineering->abortAnnouncement(2);
        }
        if ((type & 2) > 0) {
            trace.info(s_09712c3c);
            m_fmEngineering->abortAnnouncement(3);
        }
    }
    if (m_dabEngineering) {
        unsigned short mask = 0;
        if ((type & 8) > 0) {
            trace.info(s_09712c50);
            mask |= 2;
        }
        if ((type & 4) > 0) {
            trace.info(s_09712c6c);
            mask |= 1;
        }
        mask |= setDABMask(type);
        trace.info(s_09712c84, mask);
        if (mask)
            m_dabEngineering->abortAnnouncement(mask);
    }
}

void CTunerAnnouncementPresCtrl::requestSetFilter(const unsigned short &filter)
{
    CHBTrace trace(&d_09d08028);
    m_filter = filter & 0x1fff;
    trace.info(s_0971340c, filter, m_filter);
    updateSource();
    updateFilter(m_filter);
}
