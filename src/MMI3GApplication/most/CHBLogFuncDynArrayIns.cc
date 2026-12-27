/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN13CHBParaStreamC1Ev=0x0809b87c _ZN13CHBParaStreamD1Ev=0x0809b908 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN17CHBInsertRequestsC1Ev=0x08c69904 _ZN17CHBInsertRequestsD1Ev=0x08c698ac _ZTV21CHBLogFuncDynArrayIns=0x09804674 _ZN21CHBLogFuncDynArrayIns12createParamsEP16CHBMethodSession=0x08c6933c _ZN21CHBLogFuncDynArrayIns10initParamsEP16CHBMethodSession=0x08c69430 _ZN21CHBLogFuncDynArrayInsC1Ev=0x08c6991c _ZN21CHBLogFuncDynArrayIns19readERRORACKMessageEP16CHBMessageStream=0x08c69d58 _ZN21CHBLogFuncDynArrayIns20readRESULTACKMessageEP16CHBMessageStream=0x08c69f98 _ZN21CHBLogFuncDynArrayInsD0Ev=0x08c6a0f8 _ZN21CHBLogFuncDynArrayInsD1Ev=0x08c6a1ec _ZN21CHBLogFuncDynArrayIns5startEP34CHBLogFuncPropDynamicArrayOfRecordtttP16CHBMessageStream=0x08c6a570 _ZN16CHBInsertRequestC1Ev=0x08c69724 _ZN16CHBMessageStreamaSERKS_=0x0807d6b4 */
#include "CHBLogFuncDynArray.h"
#include "CHBMOSTConfigManager.h"
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

extern const CHBTraceInfo traceReadErrorAck __asm__("d_09d0ab34");
extern const CHBTraceInfo traceReadResultAck __asm__("d_09d0ab40");
extern const int tagRange __asm__("d_09a6b9f8");
extern const char fileName[] __asm__("s_0980470c");
extern const char msgReadHandleError[] __asm__("s_09804728");
extern const char msgInvalidSession[] __asm__("s_09804744");

void CHBLogFuncDynArrayIns::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaTag *tag = new CHBParaTag(0, &tagRange);
        session->m_params.append(tag);
        CHBParaStream *records = new CHBParaStream;
        session->m_params.append(records);
        CHBParaTag *functionId = new CHBParaTag(0, &tagRange);
        session->m_params.append(functionId);
        CHBParaTag *count = new CHBParaTag(0, &tagRange);
        session->m_params.append(count);
        session->m_startResultParams.append(functionId);
        session->m_startResultParams.append(tag);
        session->m_startResultParams.append(count);
        session->m_startResultParams.append(records);
        session->m_startMask.resize(4, 0);
    }
}

void CHBLogFuncDynArrayIns::initParams(CHBMethodSession *session)
{
    if (session) {
        resetAckProtocols(session->m_senderHandle);
        session->m_params.at(0)->initialize();
        session->m_params.at(1)->initialize();
        session->m_params.at(2)->initialize();
        session->m_params.at(3)->initialize();
    }
}

int CHBLogFuncDynArrayIns::setRecords(unsigned short senderHandle, CHBMessageStream records)
{
    int result = 0;
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        CHBParaStream *parameter = (CHBParaStream *)session->m_startResultParams.at(3);
        if (!parameter) {
            hbAssertFailed(284, fileName);
        } else if (parameter->setValue(records)) {
            session->m_startMask.set(3);
            result = addStartAckParam(senderHandle, parameter);
        }
    }
    return result;
}

CHBLogFuncDynArrayIns::CHBLogFuncDynArrayIns()
    : CHBLogFuncMethodUnclassified(CHBMOSTConfigManager::instance()->config(
          mostConfiguration()->notificationTimeout(), mostConfiguration()->maxNotifications(),
          mostConfiguration()->timeout(), mostConfiguration()->methodTimeout(), mostConfiguration()->timeout40(),
          mostConfiguration()->retries40(), mostConfiguration()->timeout41(), mostConfiguration()->retries41(),
          mostConfiguration()->timeout42(), mostConfiguration()->retries42(), mostConfiguration()->timeout7(),
          mostConfiguration()->retries7(), mostConfiguration()->timeout6(), mostConfiguration()->retries6(),
          mostConfiguration()->busyTimeout(), mostConfiguration()->maxBusyRetries(),
          mostConfiguration()->processingTimeout(), mostConfiguration()->processingMessageTimeout(), 0, 0)),
      m_460(0, &tagRange), m_484(0, &tagRange), m_576(0, &tagRange), m_600(0, &tagRange)
{
    m_16 = 1;
    m_20 = 0;
    m_functionId = 128;
    m_flags = SUPPORTS_STARTRESULTACK | SUPPORTS_ABORTACK | SUPPORTS_ERRORACK | SUPPORTS_RESULTACK;
}

void CHBLogFuncDynArrayIns::readERRORACKMessage(CHBMessageStream *stream)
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
                CHBInsertRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->sendTaggedError(4, m_functionId, session->m_errorCode, session->m_errorInfo);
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

void CHBLogFuncDynArrayIns::readRESULTACKMessage(CHBMessageStream *stream)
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
                CHBInsertRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_array->readInserted(request->m_tag, request->m_records);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    }
}

CHBLogFuncDynArrayIns::~CHBLogFuncDynArrayIns()
{
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        CHBInsertRequest *request = m_requests.at(i).m_request;
        m_requests.remove(m_requests.at(i).m_senderHandle);
        delete request;
    }
    CHBMOSTConfigManager::instance()->release(m_config);
}

int CHBLogFuncDynArrayIns::start(CHBLogFuncPropDynamicArrayOfRecord *array, unsigned short functionId,
    unsigned short tag, const unsigned short count, CHBMessageStream *const records)
{
    unsigned short senderHandle = createSession();
    CHBInsertRequest *request = new CHBInsertRequest();
    request->m_array = array;
    request->m_tag = tag;
    request->m_count = count;
    request->m_records = *records;
    m_requests.insert(senderHandle, request);
    int result = setFunctionId(senderHandle, functionId);
    if (result) {
        result = setTag(senderHandle, tag);
        if (result) {
            result = setCount(senderHandle, count);
            if (result) {
                result = setRecords(senderHandle, *records);
                if (result) {
                    result = result && selectResultParams(senderHandle);
                    if (result)
                        sendAck(senderHandle);
                }
            }
        }
    }
    return result;
}
