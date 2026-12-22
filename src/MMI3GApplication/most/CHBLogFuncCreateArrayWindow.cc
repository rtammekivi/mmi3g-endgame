/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN10CHBParaTagC1EiPK12CHBByteRange=0x0809ca50 _ZN28CHBCreateArrayWindowRequestsC1Ev=0x08c828b0 _ZN28CHBCreateArrayWindowRequestsD1Ev=0x08c82858 _ZTV27CHBLogFuncCreateArrayWindow=0x09808c04 _ZN27CHBLogFuncCreateArrayWindowC1Ev=0x08c828c8 _ZN27CHBLogFuncCreateArrayWindow19readERRORACKMessageEP16CHBMessageStream=0x08c82d28 _ZN27CHBLogFuncCreateArrayWindow12createParamsEP16CHBMethodSession=0x08c822d0 _ZN27CHBLogFuncCreateArrayWindow10initParamsEP16CHBMethodSession=0x08c823e0 _ZN27CHBLogFuncCreateArrayWindowD0Ev=0x08c8320c _ZN27CHBLogFuncCreateArrayWindowD1Ev=0x08c832e4 _ZN27CHBLogFuncCreateArrayWindow5startEP25CHBLogFuncPropMotherArrayth=0x08c8364c */
#include "CHBLogFuncArrayWindow.h"
#include "CHBMOSTConfigManager.h"

extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0aed0");
extern const int tagRange __asm__("d_09a6b9f8");
extern const CHBByteRange positionRange __asm__("d_09a6b9b8");
extern const char fileName[] __asm__("s_09808c9c");
extern const char msgReadHandleError[] __asm__("s_09808cbc");
extern const char msgInvalidSession[] __asm__("s_09808cd8");

void CHBLogFuncCreateArrayWindow::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaTag *functionId = new CHBParaTag(0, &tagRange);
        session->m_params.append(functionId);
        CHBParaTag *size = new CHBParaTag(0, &tagRange);
        session->m_params.append(size);
        CHBParaTag *windowId = new CHBParaTag(0, &tagRange);
        session->m_params.append(windowId);
        CHBParaByte *position = new CHBParaByte(1, &positionRange);
        session->m_params.append(position);
        session->m_resultParams.append(windowId);
        session->m_startResultParams.append(size);
        session->m_startResultParams.append(functionId);
        session->m_startResultParams.append(position);
        session->m_resultMask.resize(1, 0);
        session->m_startMask.resize(3, 0);
    }
}

void CHBLogFuncCreateArrayWindow::initParams(CHBMethodSession *session)
{
    if (session) {
        resetAckProtocols(session->m_senderHandle);
        session->m_params.at(0)->initialize();
        session->m_params.at(1)->initialize();
        session->m_params.at(2)->initialize();
        session->m_params.at(3)->initialize();
    }
}

int CHBLogFuncCreateArrayWindow::selectWindowId(unsigned short senderHandle)
{
    int result = 0;
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        CHBParameter *parameter = session->m_resultParams.at(0);
        if (!parameter) {
            hbAssertFailed(284, fileName);
        } else if (addResultAckParam(senderHandle, parameter)) {
            session->m_resultMask.set(0);
            result = 1;
        }
    }
    return result;
}

unsigned short CHBLogFuncCreateArrayWindow::windowId(unsigned short senderHandle)
{
    unsigned short result = 0;
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        CHBParaTag *parameter = (CHBParaTag *)session->m_resultParams.at(0);
        if (!parameter)
            hbAssertFailed(360, fileName);
        else
            result = parameter->value();
    }
    return result;
}

CHBLogFuncCreateArrayWindow::CHBLogFuncCreateArrayWindow()
    : CHBLogFuncMethodUnclassified(CHBMOSTConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0)),
      m_432(0, &tagRange), m_456(0, &tagRange), m_480(0, &tagRange), m_504(0, &tagRange), m_position(1, &positionRange)
{
    m_16 = 1;
    m_20 = 0;
    m_functionId = 144;
    m_flags = SUPPORTS_STARTRESULTACK | SUPPORTS_ABORTACK | SUPPORTS_ERRORACK | SUPPORTS_RESULTACK;
}

void CHBLogFuncCreateArrayWindow::readERRORACKMessage(CHBMessageStream *stream)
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
                CHBCreateArrayWindowRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->sendViewError(4, m_functionId, session->m_errorCode, session->m_errorInfo);
                    m_requests.remove(senderHandle);
                    delete request;
                }
                removeSession(senderHandle);
            } else {
                CHBLogFuncEvent event(0);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_16 = senderHandle;
                if (session->m_retryLimit) {
                    session->m_retries = 0;
                    session->m_retryTimer.stop();
                }
                notify(&event);
            }
        }
    } else {
        trace.error(msgInvalidSession);
    }
}

CHBLogFuncCreateArrayWindow::~CHBLogFuncCreateArrayWindow()
{
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        CHBCreateArrayWindowRequest *request = m_requests.at(i).m_request;
        m_requests.removeAt(i);
        if (request)
            delete request;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

unsigned short CHBLogFuncCreateArrayWindow::start(CHBLogFuncPropMotherArray *array, unsigned short size,
    unsigned char position)
{
    int result = 0;
    unsigned short senderHandle = 0;
    if (array) {
        senderHandle = createSession();
        CHBCreateArrayWindowRequest *request = new CHBCreateArrayWindowRequest;
        request->m_array = array;
        request->m_size = size;
        request->m_position = position;
        m_requests.insert(senderHandle, request);
        result = setFunctionId(senderHandle, array->functionId());
        if (result) {
            result = setSize(senderHandle, size);
            if (result) {
                result = setPosition(senderHandle, position);
                if (result) {
                    result = selectWindowId(senderHandle);
                    if (result) {
                        result = result && selectResultParams(senderHandle);
                        if (result)
                            sendAck(senderHandle);
                    }
                }
            }
        }
    }
    return senderHandle;
}
