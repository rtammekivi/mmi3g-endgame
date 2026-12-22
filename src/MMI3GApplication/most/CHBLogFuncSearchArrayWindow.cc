/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN10CHBParaTagC1EiPK12CHBByteRange=0x0809ca50 _ZN17CHBSearchRequestsC1Ev=0x08c7df28 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZTV27CHBLogFuncSearchArrayWindow=0x098084c8 _ZN27CHBLogFuncSearchArrayWindowC1Ev=0x08c7df40 _ZN27CHBLogFuncSearchArrayWindow19readERRORACKMessageEP16CHBMessageStream=0x08c7e3b8 _ZN27CHBLogFuncSearchArrayWindow12createParamsEP16CHBMethodSession=0x08c7db40 _ZN27CHBLogFuncSearchArrayWindow10initParamsEP16CHBMethodSession=0x08c7dc30 _ZN27CHBLogFuncSearchArrayWindow20readRESULTACKMessageEP16CHBMessageStream=0x08c7e5f0 */
#include "CHBLogFuncArrayWindow.h"
#include "CHBMOSTConfigManager.h"

extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0ae58");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0ae64");
extern const int tagRange __asm__("d_09a6b9f8");
extern const CHBByteRange byteRange __asm__("d_09a6ba18");
extern const char msgReadHandleError[] __asm__("s_0980857c");
extern const char msgInvalidSession[] __asm__("s_09808598");

void CHBLogFuncSearchArrayWindow::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaByte *position = new CHBParaByte(0, &byteRange);
        session->m_params.append(position);
        CHBParaTag *windowId = new CHBParaTag(0, &tagRange);
        session->m_params.append(windowId);
        CHBParaString *text = new CHBParaString(CHBString(), 100, 0, 0, 0, '?');
        session->m_params.append(text);
        session->m_startResultParams.append(windowId);
        session->m_startResultParams.append(position);
        session->m_startResultParams.append(text);
        session->m_startMask.resize(4, 0);
    }
}

void CHBLogFuncSearchArrayWindow::initParams(CHBMethodSession *session)
{
    if (session) {
        resetAckProtocols(session->m_senderHandle);
        session->m_params.at(0)->initialize();
        session->m_params.at(1)->initialize();
        session->m_params.at(2)->initialize();
    }
}

CHBLogFuncSearchArrayWindow::CHBLogFuncSearchArrayWindow()
    : CHBLogFuncMethodUnclassified(CHBMOSTConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0)),
      m_position(0, &byteRange), m_windowId(0, &tagRange), m_result(0, &tagRange),
      m_text(CHBString(), 100, 0, 0, 0, '?')
{
    m_16 = 1;
    m_20 = 0;
    m_functionId = 147;
    m_flags = SUPPORTS_STARTRESULTACK | SUPPORTS_ABORTACK | SUPPORTS_ERRORACK | SUPPORTS_RESULTACK;
}

void CHBLogFuncSearchArrayWindow::readERRORACKMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadErrorAck);
    unsigned short senderHandle = 0xffff;
    CHBParaTag handle(0);
    if (!handle.read(stream, 0)) {
        trace.error(msgReadHandleError);
        return;
    }
    senderHandle = handle.currentValue();
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        stream->readByte(session->m_errorCode);
        session->m_errorInfo.clear();
        int size = stream->m_size - 3;
        if (size > 0) {
            unsigned char *data = new unsigned char[size];
            if (data) {
                int count = stream->read(data, size);
                if (count)
                    session->m_errorInfo.write(data, count);
                delete[] data;
            }
        }
        unsigned timeout = 0;
        if (session->m_errorCode == 64) {
            session->m_retryLimit = m_config->m_retries40;
            timeout = m_config->m_timeout40;
        } else if (session->m_errorCode == 65) {
            session->m_retryLimit = m_config->m_retries41;
            timeout = m_config->m_timeout41;
        } else if (session->m_errorCode == 66) {
            session->m_retryLimit = m_config->m_retries42;
            timeout = m_config->m_timeout42;
        }
        if (timeout && session->m_retryLimit && session->m_retries < session->m_retryLimit) {
            session->m_retryTimer.start(timeout, 1);
        } else {
            int index = m_requests.find(senderHandle);
            if (index >= 0) {
                CHBArrayWindowRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->sendViewError(4, m_functionId, session->m_errorCode, session->m_errorInfo);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    } else {
        trace.error(msgInvalidSession);
    }
}

void CHBLogFuncSearchArrayWindow::readRESULTACKMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadResultAck);
    if (supports(SUPPORTS_RESULTACK)) {
        unsigned short senderHandle = 0xffff;
        CHBParaTag handle(0);
        if (!handle.read(stream, 0)) {
            trace.error(msgReadHandleError);
            return;
        }
        senderHandle = handle.currentValue();
        if (session(senderHandle)) {
            int index = m_requests.find(senderHandle);
            if (index >= 0) {
                CHBArrayWindowRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->notifySearched(request->m_functionId);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    }
}
