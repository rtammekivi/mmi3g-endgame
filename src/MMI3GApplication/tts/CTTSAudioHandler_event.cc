/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07eb4 __asm__("d_09d07eb4");
extern const char s_09711f0c[] __asm__("s_09711f0c");
extern const char s_09711f48[] __asm__("s_09711f48");
extern const char s_09711f84[] __asm__("s_09711f84");
extern const char s_09711fc8[] __asm__("s_09711fc8");
extern const char s_09712008[] __asm__("s_09712008");

void CTTSAudioHandler::processAudioManagementNotificationEvent(const CDeviceNotificationEvent *event)
{
    CHBTrace trace(&d_09d07eb4);
    int cleared = 0;
    int validity = m_audioManagement->getSourceValidity();
    int source = m_audioManagement->getSource();
    switch (static_cast<unsigned>(event->m_id)) {
    case AUDIO_RESPONSE_STOP_SOURCE:
        if (validity == TTS_DATA_VALID && (source >= AUDIOSOURCE_TTS_FIRST && source <= AUDIOSOURCE_TTS_LAST)) {
            trace.info(s_09711f0c);
            int state = m_presCtrl->getState();
            if (state == TTSSTATE_RUNNING || state == TTSSTATE_STOPPING)
                m_presCtrl->abort();
            m_sourceState = cleared;
        }
        break;
    case AUDIO_RESPONSE_START_SOURCE:
        if (validity == TTS_DATA_VALID && (source >= AUDIOSOURCE_TTS_FIRST && source <= AUDIOSOURCE_TTS_LAST)) {
            trace.info(s_09711f48);
            m_sourceState = AUDIOSOURCE_STARTED;
        }
        break;
    case AUDIO_RESPONSE_SET_AUDIBLE_SOURCE:
        if (validity == TTS_DATA_VALID && (source >= AUDIOSOURCE_TTS_FIRST && source <= AUDIOSOURCE_TTS_LAST)) {
            trace.info(s_09711f84);
            m_sourceState = AUDIOSOURCE_AUDIBLE;
        }
        break;
    case AUDIO_NOTIFY_AVAILABLE: {
        int availableValidity = m_audioManagement->getAvailableValidity();
        int available = m_audioManagement->isAvailable();
        m_available = cleared;
        if (availableValidity == TTS_DATA_VALID) {
            m_available = available;
            if (available)
                trace.info(s_09711fc8);
        }
        break;
    }
    default:
        trace.warning(s_09712008, event->getId());
        break;
    }
}
