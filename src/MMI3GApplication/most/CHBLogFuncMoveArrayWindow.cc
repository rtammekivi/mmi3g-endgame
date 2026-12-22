/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN10CHBParaTagC1EiPK12CHBByteRange=0x0809ca50 _ZN15CHBMoveRequestsC1Ev=0x08c7f918 _ZTV25CHBLogFuncMoveArrayWindow=0x09808800 _ZN25CHBLogFuncMoveArrayWindowC1Ev=0x08c7f930 _ZN25CHBLogFuncMoveArrayWindow19readERRORACKMessageEP16CHBMessageStream=0x08c7fd90 _ZN25CHBLogFuncMoveArrayWindow12createParamsEP16CHBMethodSession=0x08c7f390 _ZN25CHBLogFuncMoveArrayWindow10initParamsEP16CHBMethodSession=0x08c7f48c _ZN25CHBLogFuncMoveArrayWindow20readRESULTACKMessageEP16CHBMessageStream=0x08c80050 _ZN15CHBMoveRequestsD1Ev=0x08c7f8c0 _ZN25CHBLogFuncMoveArrayWindowD0Ev=0x08c801a4 _ZN25CHBLogFuncMoveArrayWindowD1Ev=0x08c8027c */
#include "CHBLogFuncArrayWindow.h"
#include "CHBMOSTConfigManager.h"
#include "CHBValueParameter.h"

extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0aea0");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0aeac");
extern const int tagRange __asm__("d_09a6b9f8");
extern const CHBByteRange directionRange __asm__("d_09a6b9a8");
extern const char fileName[] __asm__("s_09808898");
extern const char msgReadHandleError[] __asm__("s_098088b8");
extern const char msgInvalidSession[] __asm__("s_098088d4");

void CHBLogFuncMoveArrayWindow::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaTag *steps = new CHBParaTag(0, &tagRange);
        session->m_params.append(steps);
        CHBParaTag *position = new CHBParaTag(0, &tagRange);
        session->m_params.append(position);
        CHBParaTag *windowId = new CHBParaTag(0, &tagRange);
        session->m_params.append(windowId);
        CHBParaByte *direction = new CHBParaByte(0, &directionRange);
        session->m_params.append(direction);
        session->m_startResultParams.append(windowId);
        session->m_startResultParams.append(direction);
        session->m_startResultParams.append(position);
        session->m_startResultParams.append(steps);
        session->m_startMask.resize(4, 0);
    }
}

void CHBLogFuncMoveArrayWindow::initParams(CHBMethodSession *session)
{
    if (session) {
        resetAckProtocols(session->m_senderHandle);
        session->m_params.at(0)->initialize();
        session->m_params.at(1)->initialize();
        session->m_params.at(2)->initialize();
        session->m_params.at(3)->initialize();
    }
}

int CHBLogFuncMoveArrayWindow::setDirection(unsigned short senderHandle, int direction)
{
    int result = 0;
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        CHBValueParameter *parameter = (CHBValueParameter *)session->m_startResultParams.at(1);
        if (!parameter) {
            hbAssertFailed(235, fileName);
        } else if (parameter->vf40((unsigned char)direction)) {
            session->m_startMask.set(1);
            result = addStartAckParam(senderHandle, parameter);
        }
    }
    return result;
}

CHBLogFuncMoveArrayWindow::CHBLogFuncMoveArrayWindow()
    : CHBLogFuncMethodUnclassified(CHBMOSTConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0)),
      m_windowId(0, &tagRange), m_position(0, &tagRange), m_steps(0, &tagRange), m_result(0, &tagRange),
      m_direction(0, &directionRange)
{
    m_16 = 1;
    m_20 = 0;
    m_functionId = 146;
    m_flags = SUPPORTS_STARTRESULTACK | SUPPORTS_ABORTACK | SUPPORTS_ERRORACK | SUPPORTS_RESULTACK;
}

void CHBLogFuncMoveArrayWindow::readERRORACKMessage(CHBMessageStream *stream)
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
                CHBMoveArrayWindowRequest *request = m_requests.at(index).m_request;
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

void CHBLogFuncMoveArrayWindow::readRESULTACKMessage(CHBMessageStream *stream)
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
                CHBMoveArrayWindowRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->notifyMoved(request->m_functionId, request->m_direction, request->m_position,
                        request->m_steps);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    }
}

CHBLogFuncMoveArrayWindow::~CHBLogFuncMoveArrayWindow()
{
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        CHBMoveArrayWindowRequest *request = m_requests.at(i).m_request;
        m_requests.removeAt(i);
        if (request)
            delete request;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

int CHBLogFuncMoveArrayWindow::start(CHBLogFuncPropMotherArray *array, unsigned short functionId,
    unsigned short position, int direction, unsigned short steps)
{
    unsigned short senderHandle = createSession();
    CHBMoveArrayWindowRequest *request = new CHBMoveArrayWindowRequest;
    request->m_array = array;
    request->m_functionId = functionId;
    request->m_position = position;
    request->m_direction = direction;
    request->m_steps = steps;
    m_requests.insert(senderHandle, request);
    int result = setWindowId(senderHandle, functionId);
    if (result) {
        result = setPosition(senderHandle, position);
        if (result) {
            result = setDirection(senderHandle, direction);
            if (result) {
                result = setSteps(senderHandle, steps);
                if (result) {
                    result = selectResultParams(senderHandle);
                    if (result)
                        sendAck(senderHandle);
                }
            }
        }
    }
    return result;
}
