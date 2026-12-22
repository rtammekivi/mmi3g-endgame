/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK8CTelListI9CHBStringEixEi=0x080643b4 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07e54 __asm__("d_09d07e54");
extern const CHBTraceInfo d_09d07e60 __asm__("d_09d07e60");
extern const CHBTraceInfo d_09d07e6c __asm__("d_09d07e6c");
extern const char s_0970f948[] __asm__("s_0970f948");
extern const char s_0970f980[] __asm__("s_0970f980");
extern const char s_0970f9b4[] __asm__("s_0970f9b4");
extern const char s_0970f9f0[] __asm__("s_0970f9f0");
extern const char s_0970fc3c[] __asm__("s_0970fc3c");
extern const char s_0970fc8c[] __asm__("s_0970fc8c");
extern const char s_0970fcd4[] __asm__("s_0970fcd4");
extern const char s_0970fd08[] __asm__("s_0970fd08");
extern const char s_0970fd50[] __asm__("s_0970fd50");
extern const char s_0970fd8c[] __asm__("s_0970fd8c");
extern const char s_09711084[] __asm__("s_09711084");
extern const char s_097110d4[] __asm__("s_097110d4");
extern const char s_09710f90[] __asm__("s_09710f90");
extern const char s_0971111c[] __asm__("s_0971111c");
extern const char s_09711164[] __asm__("s_09711164");
extern const char s_097111a8[] __asm__("s_097111a8");
extern const char s_097111e4[] __asm__("s_097111e4");

void CTTSPresCtrl::HddMgrEvent(const CDeviceNotificationEvent *event)
{
    CHBTrace trace(&d_09d07e54);
    int result = event->m_result;
    int id = event->m_id;
    if (result != RESULT_DATA_VALID) {
        trace.error(s_0970f948, result);
    } else if (id == HDD_NOTIFY_STATE) {
        int state = m_hddMgr->getState();
        if (state != 0) {
            trace.info(s_0970f980, state);
            m_hddAttached = 0;
        } else {
            trace.info(s_0970f9b4);
            m_hddAttached = 1;
        }
    } else {
        trace.info(s_0970f9f0, id);
    }
}

void CTTSPresCtrl::processTTSEvent(const CDeviceNotificationEvent *event)
{
    CHBTrace trace(&d_09d07e60);
    int result = event->m_result;
    int id = event->m_id;
    switch (result) {
    case RESULT_DATA_INVALID:
        trace.warning(s_0970fc3c, id);
        break;
    case RESULT_DATA_VALID:
        if (id == TTS_NOTIFY_LANGUAGES) {
            if (m_languagesValidity == TTS_DATA_VALID) {
                trace.info(s_0970fc8c, m_domain.c_str());
                const CTTSStringList &languages = m_languages;
                for (int i = 0; i < languages.count(); i++)
                    trace.info(s_0970fcd4, languages[i].c_str());
            } else {
                trace.warning(s_0970fd08, m_domain.c_str());
            }
        } else {
            trace.info(s_0970fd50, id);
        }
        break;
    default:
        trace.warning(s_0970fd8c);
        break;
    }
}

void CTTSPresCtrl::processSwdlDeviceEvent(const CDeviceNotificationEvent *event)
{
    CHBTrace trace(&d_09d07e6c);
    int result = event->m_result;
    int id = event->m_id;
    switch (result) {
    case RESULT_DATA_INVALID:
        trace.warning(s_09711084, id);
        break;
    case RESULT_DATA_VALID:
        if (id == SWDL_NOTIFY_STATE) {
            int validity = m_swdlDevice->getRunningStateValidity();
            int state = m_swdlDevice->getRunningState();
            if (validity != TTS_DATA_VALID)
                hbAssertFailed(323, ttsPresCtrlFile);
            trace.info(s_097110d4, state, m_domain.c_str());
            int naviReady = m_domain == CHBString(s_09710f90) && state == 0;
            if (naviReady) {
                trace.info(s_0971111c);
                funcJobAdd(TTSJOB_INTERNAL_GET_REQUEST, TTSJOB_GET, TTSPAR_AVAILLANG, TTSJOB_VALUE_NONE, 0);
            } else {
                trace.info(s_09711164);
            }
        } else {
            trace.info(s_097111a8, id);
        }
        break;
    default:
        trace.warning(s_097111e4);
        break;
    }
}
