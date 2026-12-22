/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN11CHBParaByteC1EiPKv=0x0809ca50 _ZN11CHBParaByteD1Ev=0x0809cfb4 _ZN18CHBDestroyRequestsC1Ev=0x08c81564 _ZN18CHBDestroyRequestsD1Ev=0x08c8150c _ZTV28CHBLogFuncDestroyArrayWindow=0x09808a70 _ZN28CHBLogFuncDestroyArrayWindowC1Ev=0x08c8157c _ZN28CHBLogFuncDestroyArrayWindow19readERRORACKMessageEP16CHBMessageStream=0x08c819a8 _ZN28CHBLogFuncDestroyArrayWindow12createParamsEP16CHBMethodSession=0x08c81260 _ZN28CHBLogFuncDestroyArrayWindow10initParamsEP16CHBMethodSession=0x08c812d8 _ZN28CHBLogFuncDestroyArrayWindow20readRESULTACKMessageEP16CHBMessageStream=0x08c81be0 _ZN28CHBLogFuncDestroyArrayWindowD0Ev=0x08c81d1c _ZN28CHBLogFuncDestroyArrayWindowD1Ev=0x08c81dd4 _ZN28CHBLogFuncDestroyArrayWindow5startEP25CHBLogFuncPropMotherArrayt=0x08c8211c */
#include "CHBLogFuncArrayWindow.h"
#include "CHBMOSTConfigManager.h"

extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0aeb8");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0aec4");
extern const int tagRange __asm__("d_09a6b9f8");
extern const char msgReadHandleError[] __asm__("s_09808b2c");
extern const char msgInvalidSession[] __asm__("s_09808b48");

CHBLogFuncDestroyArrayWindow::CHBLogFuncDestroyArrayWindow()
    : CHBLogFuncMethodUnclassified(CHBMOSTConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0)),
      m_windowId(0, &tagRange), m_result(0, &tagRange)
{
    m_16 = 1;
    m_20 = 0;
    m_functionId = 145;
    m_flags = SUPPORTS_STARTRESULTACK | SUPPORTS_ABORTACK | SUPPORTS_ERRORACK | SUPPORTS_RESULTACK;
}

void CHBLogFuncDestroyArrayWindow::readERRORACKMessage(CHBMessageStream *stream)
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

void CHBLogFuncDestroyArrayWindow::readRESULTACKMessage(CHBMessageStream *stream)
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
                    request->m_array->removeWindow(request->m_functionId);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    }
}

CHBLogFuncDestroyArrayWindow::~CHBLogFuncDestroyArrayWindow()
{
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        CHBArrayWindowRequest *request = m_requests.at(i).m_request;
        m_requests.removeAt(i);
        if (request)
            delete request;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

int CHBLogFuncDestroyArrayWindow::start(CHBLogFuncPropMotherArray *array, unsigned short functionId)
{
    unsigned short senderHandle = createSession();
    CHBArrayWindowRequest *request = new CHBArrayWindowRequest;
    request->m_array = array;
    request->m_functionId = functionId;
    m_requests.insert(senderHandle, request);
    int result = setWindowId(senderHandle, functionId);
    if (result) {
        result = result && selectResultParams(senderHandle);
        if (result)
            sendAck(senderHandle);
    }
    return result;
}
