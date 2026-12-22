/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN13CHBParaStreamC1Ev=0x0809b87c _ZN13CHBParaStreamD1Ev=0x0809b908 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN17CHBDeleteRequestsC1Ev=0x08c6ac8c _ZN17CHBDeleteRequestsD1Ev=0x08c6ac34 _ZTV21CHBLogFuncDynArrayDel=0x098047f4 _ZN21CHBLogFuncDynArrayDel12createParamsEP16CHBMethodSession=0x08c6a7b4 _ZN21CHBLogFuncDynArrayDel10initParamsEP16CHBMethodSession=0x08c6a888 _ZN21CHBLogFuncDynArrayDelC1Ev=0x08c6aca4 _ZN21CHBLogFuncDynArrayDel19readERRORACKMessageEP16CHBMessageStream=0x08c6b0d0 _ZN21CHBLogFuncDynArrayDel20readRESULTACKMessageEP16CHBMessageStream=0x08c6b390 _ZN21CHBLogFuncDynArrayDelD0Ev=0x08c6b4b4 _ZN21CHBLogFuncDynArrayDelD1Ev=0x08c6b58c _ZN21CHBLogFuncDynArrayDel5startEP34CHBLogFuncPropDynamicArrayOfRecordttt=0x08c6b8f4 */
#include "CHBLogFuncDynArray.h"
#include "CHBLogFuncConfigManager.h"
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0ab4c");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0ab58");
extern const int tagRange __asm__("d_09a6b9f8");
extern const int functionIdRange __asm__("d_09a6b998");
extern const char msgReadHandleError[] __asm__("s_098048a8");
extern const char msgInvalidSession[] __asm__("s_098048c4");

enum {
    EVENT_ERRORACK = 0
};

void CHBLogFuncDynArrayDel::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaTag *tag = new CHBParaTag(0, &tagRange);
        session->m_params.append(tag);
        CHBParaTag *functionId = new CHBParaTag(0, &functionIdRange);
        session->m_params.append(functionId);
        CHBParaTag *count = new CHBParaTag(0, &tagRange);
        session->m_params.append(count);
        session->m_startResultParams.append(functionId);
        session->m_startResultParams.append(tag);
        session->m_startResultParams.append(count);
        session->m_startMask.resize(3, 0);
    }
}

void CHBLogFuncDynArrayDel::initParams(CHBMethodSession *session)
{
    if (session) {
        resetAckProtocols(session->m_senderHandle);
        session->m_params.at(0)->initialize();
        session->m_params.at(1)->initialize();
        session->m_params.at(2)->initialize();
    }
}

CHBLogFuncDynArrayDel::CHBLogFuncDynArrayDel()
    : CHBLogFuncMethodUnclassified(CHBLogFuncConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0)),
      m_432(0, &tagRange), m_456(0, &tagRange), m_480(0, &functionIdRange), m_504(0, &tagRange)
{
    m_16 = 1;
    m_20 = 0;
    m_functionId = 129;
    m_flags = SUPPORTS_STARTRESULTACK | SUPPORTS_ABORTACK | SUPPORTS_ERRORACK | SUPPORTS_RESULTACK;
}

void CHBLogFuncDynArrayDel::readERRORACKMessage(CHBMessageStream *stream)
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
                CHBDeleteRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->sendTaggedError(4, m_functionId, session->m_errorCode, session->m_errorInfo);
                    m_requests.remove(senderHandle);
                    delete request;
                }
                removeSession(senderHandle);
            } else {
                CHBLogFuncEvent event(EVENT_ERRORACK);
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

void CHBLogFuncDynArrayDel::readRESULTACKMessage(CHBMessageStream *stream)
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
                CHBDeleteRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->removeRecord(request->m_tag);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    }
}

CHBLogFuncDynArrayDel::~CHBLogFuncDynArrayDel()
{
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        CHBDeleteRequest *request = m_requests.at(i).m_request;
        m_requests.remove(m_requests.at(i).m_senderHandle);
        if (request)
            delete request;
    }
    CHBLogFuncConfigManager::instance()->release(m_config);
}

int CHBLogFuncDynArrayDel::start(CHBLogFuncPropDynamicArrayOfRecord *array, unsigned short functionId,
    unsigned short tag, unsigned short count)
{
    unsigned short senderHandle = createSession();
    CHBDeleteRequest *request = new CHBDeleteRequest();
    request->m_array = array;
    request->m_tag = tag;
    request->m_count = count;
    m_requests.insert(senderHandle, request);
    int result = setFunctionId(senderHandle, functionId);
    if (result) {
        result = setTag(senderHandle, tag);
        if (result) {
            result = setCount(senderHandle, count);
                if (result) {
                    result = result && selectResultParams(senderHandle);
                    if (result)
                        sendAck(senderHandle);
                }
        }
    }
    return result;
}
