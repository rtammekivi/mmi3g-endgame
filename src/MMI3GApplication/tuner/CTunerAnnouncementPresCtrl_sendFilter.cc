/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTunerAnnouncementPresCtrl.h"

extern const CHBTraceInfo d_09d07f74 __asm__("d_09d07f74");
extern const char s_09712db4[] __asm__("s_09712db4");
extern const char s_09712dcc[] __asm__("s_09712dcc");
extern const char s_09712de8[] __asm__("s_09712de8");
extern const char s_09712e00[] __asm__("s_09712e00");
extern const char s_09712e14[] __asm__("s_09712e14");
extern const char s_09712e30[] __asm__("s_09712e30");
extern const char s_09712e44[] __asm__("s_09712e44");
extern const char s_09712e60[] __asm__("s_09712e60");
extern const char s_09712e70[] __asm__("s_09712e70");
extern const char s_09712e9c[] __asm__("s_09712e9c");
extern const char s_09712ed0[] __asm__("s_09712ed0");
extern const char s_09712f04[] __asm__("s_09712f04");
extern const char s_09712f28[] __asm__("s_09712f28");
extern const char s_09712f58[] __asm__("s_09712f58");
extern int sendFirstTime __asm__("d_09a50494");

void CTunerAnnouncementPresCtrl::sendFilter()
{
    CHBTrace trace(&d_09d07f74);
    if (m_filter != 0xffff) {
        unsigned short dabMask = 0;
        unsigned char fmMask = 0;
        if (m_dabIsTrafficSource == 1) {
            trace.info(s_09712db4);
            if ((m_filter & 8) > 0) {
                trace.info(s_09712dcc);
                dabMask |= 2;
            }
        } else {
            trace.info(s_09712de8);
            if ((m_filter & 1) > 0)
                fmMask |= 1;
        }
        if (m_dabIsAlarmSource == 1) {
            trace.info(s_09712e00);
            if ((m_filter & 4) > 0) {
                trace.info(s_09712e14);
                dabMask |= 1;
            }
        } else {
            trace.info(s_09712e30);
            if ((m_filter & 2) > 0)
                fmMask |= 2;
        }
        dabMask |= setDABMask(m_filter);
        trace.info(s_09712e44, fmMask, dabMask);
        if (sendFirstTime == 1)
            trace.info(s_09712e60);
        if (m_fmEngineering && (sendFirstTime == 1 || m_fmFilter != fmMask)) {
            trace.info(s_09712e70, !(m_fmFilter & 1) ? onText : offText, !(fmMask & 1) ? onText : offText);
            trace.info(s_09712e9c, !(m_fmFilter & 2) ? onText : offText, !(fmMask & 2) ? onText : offText);
            if (trace.isEnabled(64))
                trace.debug(s_09712ed0, m_fmFilterTimer.isRunning() ? emptyText : notText, m_fmFilterToSend, fmMask);
            if (!m_fmFilterTimer.isRunning() || m_fmFilterToSend != fmMask) {
                m_fmFilterTimer.start(1000, 1);
                m_fmFilterToSend = fmMask;
                m_fmEngineering->setAnnouncementSwitch(fmMask);
                trace.info(s_09712f04, m_fmFilterToSend);
            }
        }
        if (m_dabEngineering && (sendFirstTime == 1 || m_dabFilter != dabMask)) {
            trace.info(s_09712f28, m_dabFilter, dabMask);
            if (!m_dabFilterTimer.isRunning() || m_dabFilterToSend != dabMask) {
                m_dabFilterTimer.start(1000, 1);
                m_dabFilterToSend = dabMask;
                m_dabEngineering->setAnnouncementFilter(dabMask);
                trace.info(s_09712f58, m_dabFilterToSend);
            }
        }
        sendFirstTime = 0;
    }
}
