/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTTSPresCtrl.h"

extern const char ttsConsumerFile[] __asm__("s_097120bc");
extern const CHBTraceInfo d_09d07f20 __asm__("d_09d07f20");
extern const char s_09712508[] __asm__("s_09712508");
extern const char s_09712530[] __asm__("s_09712530");
extern const char s_0971255c[] __asm__("s_0971255c");
extern const char s_09712584[] __asm__("s_09712584");
extern const char s_097125bc[] __asm__("s_097125bc");
extern const char s_097125e0[] __asm__("s_097125e0");
extern const char s_09712500[] __asm__("s_09712500");
extern const char s_097125e8[] __asm__("s_097125e8");
extern const char s_097125f0[] __asm__("s_097125f0");
extern const char s_09712610[] __asm__("s_09712610");
extern const char s_09712634[] __asm__("s_09712634");
extern const char s_09712668[] __asm__("s_09712668");
extern const char s_0971268c[] __asm__("s_0971268c");
extern const char s_097126b0[] __asm__("s_097126b0");
extern const char s_097126d0[] __asm__("s_097126d0");
extern const char s_09712710[] __asm__("s_09712710");
extern const char s_09712744[] __asm__("s_09712744");

void CTTSNotificationConsumer::processTTSDeviceEvent(const CDeviceNotificationEvent *event)
{
    CHBTrace trace(&d_09d07f20);
    int result = event->m_result;
    int id = event->m_id;
    trace.info(s_09712508, id, result);
    int validity = 0;
    switch (result) {
    case RESULT_DATA_INVALID:
        switch (id) {
        case TTS_NOTIFY_DEVICE_STATE:
            trace.error(s_09712530);
            break;
        case TTS_NOTIFY_CALL_STATE:
            trace.error(s_0971255c);
            break;
        default:
            trace.info(s_09712584, id);
            break;
        }
        break;
    case RESULT_DATA_VALID:
        switch (id) {
        case TTS_NOTIFY_DEVICE_STATE: {
            validity = m_device->m_connectionValidity;
            const int &state = m_device->getConnectionState();
            if (validity != TTS_DATA_VALID)
                hbAssertFailed(122, ttsConsumerFile);
            trace.info(s_097125bc, state);
            if (state == TTS_CONNECTED)
                m_presCtrl->initTTS();
            break;
        }
        case TTS_NOTIFY_CALL_STATE: {
            validity = m_device->m_callState;
            const int &state = m_device->getBusyState();
            if (validity != TTS_DATA_VALID)
                hbAssertFailed(136, ttsConsumerFile);
            CHBString name;
            switch (state) {
            case CALLSTATE_RUNNING:
                name = CHBString(s_097125e0);
                break;
            case CALLSTATE_ERROR:
                name = CHBString(s_09712500);
                break;
            case CALLSTATE_READY:
                name = CHBString(s_097125e8);
                break;
            default:
                name = CHBString(s_097125f0);
                break;
            }
            if (trace.isEnabled(64))
                trace.debug(s_09712610, state, name.c_str());
            break;
        }
        default:
            trace.info(s_09712634, id);
            break;
        }
        break;
    case RESULT_REQUEST_BUSY:
        switch (id) {
        case TTS_RESPONSE_GET_PARAMETER:
            trace.info(s_09712668);
            hbSleep(100);
            m_presCtrl->requestGetParameter();
            break;
        case TTS_RESPONSE_SET_PARAMETER:
            trace.info(s_0971268c);
            hbSleep(100);
            m_presCtrl->repeatBusy();
            break;
        default:
            trace.info(s_097126b0);
            processError(result, id);
            break;
        }
        break;
    case RESULT_REQUEST_ERROR:
        processError(result, id);
        break;
    case RESULT_INVALID:
        processError(result, id);
        break;
    case RESULT_OK_EVENT:
        switch (id) {
        case TTS_RESPONSE_PLAY_TEXT:
            validity = m_device->m_playTextValidity;
            processResultPlayTTS(m_device->getPlayTextResult(), validity);
            break;
        case TTS_RESPONSE_PLAY_SMS:
            validity = m_device->m_playSMSValidity;
            processResultPlayTTS(m_device->getPlaySMSResult(), validity);
            break;
        case TTS_RESPONSE_SET_PARAMETER:
            validity = m_device->m_setResultValidity;
            processResultSetParam(m_device->getSetResult(), validity);
            break;
        case TTS_RESPONSE_GET_PARAMETER: {
            validity = m_device->m_valueValidity;
            const CHBString &value = m_device->getValue();
            if (validity != TTS_DATA_VALID)
                hbAssertFailed(220, ttsConsumerFile);
            validity = m_device->m_getResultValidity;
            const int &status = m_device->getGetResult();
            if (validity != TTS_DATA_VALID)
                hbAssertFailed(222, ttsConsumerFile);
            processResultGetParam(status, value);
            break;
        }
        case TTS_RESPONSE_ABORT:
            validity = m_device->m_abortValidity;
            processResultAbort(m_device->getAbortResult(), validity);
            break;
        case TTS_RESPONSE_WAIT:
            validity = m_device->m_waitValidity;
            processResultWait(m_device->getWaitResult(), validity);
            break;
        default:
            trace.error(s_097126d0, id);
            hbFatal(238, ttsConsumerFile, s_09712710);
            break;
        }
        break;
    default:
        hbFatal(244, ttsConsumerFile, s_09712744);
        break;
    }
}
