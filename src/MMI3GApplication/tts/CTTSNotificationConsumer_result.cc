/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CTTSPresCtrl.h"

extern const char ttsConsumerFile[] __asm__("s_097120bc");
extern const CHBTraceInfo d_09d07f08 __asm__("d_09d07f08");
extern const CHBTraceInfo d_09d07efc __asm__("d_09d07efc");
extern const CHBTraceInfo d_09d07ef0 __asm__("d_09d07ef0");
extern const CHBTraceInfo d_09d07ee4 __asm__("d_09d07ee4");
extern const CHBTraceInfo d_09d07ed8 __asm__("d_09d07ed8");
extern const CHBTraceInfo d_09d07ecc __asm__("d_09d07ecc");
extern const CHBTraceInfo d_09d07ec0 __asm__("d_09d07ec0");
extern const char s_09712204[] __asm__("s_09712204");
extern const char s_09712230[] __asm__("s_09712230");
extern const char s_0971225c[] __asm__("s_0971225c");
extern const char s_09712298[] __asm__("s_09712298");
extern const char s_097122c0[] __asm__("s_097122c0");
extern const char s_097122ec[] __asm__("s_097122ec");
extern const char s_09712320[] __asm__("s_09712320");
extern const char s_0971239c[] __asm__("s_0971239c");
extern const char s_097123d0[] __asm__("s_097123d0");
extern const char s_09712408[] __asm__("s_09712408");
extern const char s_0971243c[] __asm__("s_0971243c");
extern const char s_09712480[] __asm__("s_09712480");
extern const char s_097124b4[] __asm__("s_097124b4");
extern const char s_09712500[] __asm__("s_09712500");
extern const char s_0971236c[] __asm__("s_0971236c");
extern const char s_0971233c[] __asm__("s_0971233c");

int CTTSNotificationConsumer::convertResult(unsigned result)
{
    CHBTrace trace(&d_09d07f08);
    int response = TTSRES_ERROR;
    switch (result) {
    case RESULT_OK:
        response = TTSRES_OK;
        break;
    case RESULT_RUNNING:
        response = TTSRES_ALREADY_RUNNING;
        trace.info(s_09712204);
        break;
    case RESULT_ABORTED:
        response = TTSRES_ABORTED;
        trace.info(s_09712230);
        break;
    case RESULT_ERROR:
    case RESULT_ERROR_STTS:
        response = TTSRES_ERROR;
        trace.info(s_0971225c);
        break;
    default:
        trace.error(s_09712298);
        hbFatal(322, ttsConsumerFile, s_09712298);
        break;
    }
    return response;
}

void CTTSNotificationConsumer::processResult(const int &result, const int &validity)
{
    CHBTrace trace(&d_09d07efc);
    trace.info(s_097122c0, result);
    if (validity != TTS_DATA_VALID) {
        trace.error(s_097122ec);
        hbFatal(341, ttsConsumerFile, s_097122ec);
        return;
    }
    trace.info(s_09712320);
    int response = convertResult(result);
    m_presCtrl->takeActiveSource();
    m_presCtrl->sendResponse(response);
}

void CTTSNotificationConsumer::processResultPlayTTS(const int &result, const int &validity)
{
    CHBTrace trace(&d_09d07ef0);
    trace.info(s_0971239c, result);
    if (validity != TTS_DATA_VALID) {
        trace.error(s_097122ec);
        hbFatal(364, ttsConsumerFile, s_097122ec);
        return;
    }
    if (result == RESULT_OK || result == RESULT_RUNNING) {
        m_presCtrl->setActive(1);
        if (m_presCtrl->getState() != TTSSTATE_RUNNING) {
            trace.warning(s_097123d0);
            m_presCtrl->setState(TTSSTATE_RUNNING);
        }
        m_device->wait(this, m_presCtrl->getDomain());
    } else {
        m_presCtrl->setActive(0);
        m_presCtrl->resetState();
        processResult(result, validity);
    }
}

void CTTSNotificationConsumer::processResultSetParam(const int &result, const int &validity)
{
    CHBTrace trace(&d_09d07ee4);
    trace.info(s_09712408, result);
    if (validity != TTS_DATA_VALID) {
        trace.error(s_097122ec);
        hbFatal(402, ttsConsumerFile, s_097122ec);
        return;
    }
    if (result == RESULT_OK)
        m_presCtrl->setParameter();
    else
        trace.error(s_0971243c);
    trace.info(s_09712320);
    int response = convertResult(result);
    m_presCtrl->sendResponse(response);
}

void CTTSNotificationConsumer::processResultGetParam(const int &result, const CHBString &value)
{
    CHBTrace trace(&d_09d07ed8);
    trace.info(s_09712480, result);
    if (result == RESULT_OK) {
        m_presCtrl->getParameter(value);
    } else {
        trace.error(s_097124b4, convertResult(result));
        CHBString error(s_09712500);
        m_presCtrl->getParameter(error);
    }
}

void CTTSNotificationConsumer::processResultAbort(const int &result, const int &validity)
{
    CHBTrace trace(&d_09d07ecc);
    trace.info(s_0971236c, result);
    if (validity != TTS_DATA_VALID) {
        trace.error(s_097122ec);
        hbFatal(458, ttsConsumerFile, s_097122ec);
        return;
    }
    if (isFinished(result)) {
        m_presCtrl->setActive(0);
        m_presCtrl->resetState();
    }
    processResult(result, validity);
}

void CTTSNotificationConsumer::processResultWait(const int &result, const int &validity)
{
    CHBTrace trace(&d_09d07ec0);
    trace.info(s_0971233c, result);
    if (validity != TTS_DATA_VALID) {
        trace.error(s_097122ec);
        hbFatal(486, ttsConsumerFile, s_097122ec);
        return;
    }
    if (isFinished(result)) {
        m_presCtrl->setActive(0);
        m_presCtrl->resetState();
    }
    processResult(result, validity);
}
