/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 __movstrSI12_i4=0x0804d180 _ZThn100_N30CEngineeringAccessPresCtrlNavi12processEventERK31CSPHNavigationNotificationEvent=0x089470ec _ZThn116_N30CEngineeringAccessPresCtrlNavi12processEventERK23CSGNavNotificationEvent=0x08946f34 _ZThn132_N30CEngineeringAccessPresCtrlNavi12processEventERK32CSPHNavDiagInfoNotificationEvent=0x08946d64 _ZThn148_N30CEngineeringAccessPresCtrlNavi12processEventERK35CSPHMapEngineeringNotificationEvent=0x089472a4 _ZThn164_N30CEngineeringAccessPresCtrlNavi12processEventERK35CSPHTmcEngineeringNotificationEvent=0x08946a30 */
#include "CEngineeringAccessPresCtrlNavi.h"

extern const CHBTraceInfo traceRequestWriteString __asm__("d_09d04bdc");
extern const CHBTraceInfo traceProcessSPHTmcEngineeringEvent __asm__("d_09d04b88");
extern const CHBTraceInfo traceProcessSPHNavDiagInfoEvent __asm__("d_09d04ba0");
extern const CHBTraceInfo traceProcessSGNavEvent __asm__("d_09d04bac");
extern const CHBTraceInfo traceProcessSPHNavigationEvent __asm__("d_09d04bb8");
extern const CHBTraceInfo traceProcessSPHMapEngineeringEvent __asm__("d_09d04bc4");
extern const char sRequestWriteStringNoNaviValue0x[] __asm__("s_096e1d34");
extern const char sRequestWriteStringKey[] __asm__("s_096e1d84");
extern const char sAcLineCommand[] __asm__("s_096e1dc4");
extern const char sAdas1[] __asm__("s_096e1dd8");
extern const char sDeleteWheelCalibration[] __asm__("s_096e1de0");
extern const char sSekres[] __asm__("s_096e1e00");
extern const char sInvalidKeyKey[] __asm__("s_096e1e08");
extern const char sGotEventWithId0x[] __asm__("s_096e1ffc");
extern const char sRequestDataOk[] __asm__("s_096e2018");
extern const char sProcessEventUpdIdResponseSetTmcDisabled[] __asm__("s_096e2030");
extern const char sTheCallingIdIs[] __asm__("s_096e205c");
extern const char sProcessResponseToSetTmcDisabledImplementationForKeyMissingInProcessEvent[] __asm__("s_096e2078");
extern const char sProcessEventUpdIdResponseGetTmcDisabled[] __asm__("s_096e20f8");
extern const char sProcessResponseToCSPHNavDiagInfo0xEventIsNotAllowed[] __asm__("s_096e1f98");
extern const char sRequestDataInvalid[] __asm__("s_096e2124");
extern const char sAttributeDataOk[] __asm__("s_096e2140");
extern const char sProcessEventInvalidCallerDataRequestTypeMustNot[] __asm__("s_096e2158");
extern const char sAttributeInvalid[] __asm__("s_096e21d4");
extern const char sRequestBusy[] __asm__("s_096e21ec");
extern const char sAnUnhandledErrorOccured[] __asm__("s_096e2200");

class CSGNavNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHNavigationNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHMapEngineeringNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHNavDiagInfoNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHTmcEngineeringNotificationEvent : public CEngineeringNotificationEvent {
};

int naviCoding() __asm__("FUN_085ffa4c");

void CEngineeringAccessPresCtrlNavi::requestWriteString(const EngKey &key, const CHBString &value)
{
    CHBTrace trace(&traceRequestWriteString);
    int coding = naviCoding();
    bool noNavi = coding == 0xff || coding == 1;
    if (noNavi || coding == 2) {
        trace.warning(sRequestWriteStringNoNaviValue0x, coding);
        m_listener->responseWriteString(1, key, 6);
        return;
    }
    trace.info(sRequestWriteStringKey, key);
    switch (key) {
    case 0x30065:
        trace.info(sAcLineCommand);
        mSGNavProxyPtr->requestLineCommand(this, CHBString(sAdas1));
        break;
    case 0x3006a:
        trace.info(sDeleteWheelCalibration);
        mSGNavProxyPtr->requestLineCommand(this, CHBString(sSekres));
        m_listener->responseWriteString(1, key, ENG_OK);
        break;
    default:
        trace.warning(sInvalidKeyKey, key);
        m_listener->responseWriteString(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlNavi::processEvent(const CSPHTmcEngineeringNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSPHTmcEngineeringEvent);
    signed char index;
    const EngKey eventKey = ((EngKey)event.m_proxy << 32) + event.m_id;
    trace.info(sGotEventWithId0x, event.m_id);
    switch (event.m_type) {
    case ENG_EVENT_REQUEST_OK:
        trace.info(sRequestDataOk);
        switch (event.currentId()) {
        case 0x80000000: {
            trace.info(sProcessEventUpdIdResponseSetTmcDisabled);
            int result = mSPHTmcEngineeringProxyPtr->getSetResult();
            for (;;) {
                index = m_pending.find(eventKey);
                if (index == -1)
                    break;
                m_request = m_pending.at(index);
                m_pending.remove(index);
                switch (m_request.key) {
                case 0x3006d:
                case 0x3006e:
                    trace.info(sTheCallingIdIs, m_request.key);
                    if (result)
                        m_status = ENG_OK;
                    else
                        m_status = ENG_TRANSACTION_FAILED;
                    m_listener->responseWriteInt(1, m_request.key, m_status);
                    break;
                default:
                    trace.error(sProcessResponseToSetTmcDisabledImplementationForKeyMissingInProcessEvent, m_request.key);
                    abortRequest(m_request, ENG_TRANSACTION_FAILED);
                    break;
                }
            }
            break;
        }
        case 0x80000001:
            trace.info(sProcessEventUpdIdResponseGetTmcDisabled);
            for (;;) {
                index = m_pending.find(eventKey);
                if (index == -1)
                    break;
                m_request = m_pending.at(index);
                m_pending.remove(index);
                int disabled;
                if (mSPHTmcEngineeringProxyPtr->getDisabled())
                    disabled = 1;
                else
                    disabled = 0;
                m_int = disabled;
                m_status = ENG_OK;
                sendInt(m_request.key);
            }
            break;
        default:
            trace.error(sProcessResponseToCSPHNavDiagInfo0xEventIsNotAllowed, event.m_id);
            break;
        }
        break;
    case ENG_EVENT_REQUEST_INVALID:
        trace.info(sRequestDataInvalid);
        abortInvalidRequest(eventKey);
        break;
    case ENG_EVENT_ATTRIBUTE_OK: {
        trace.info(sAttributeDataOk);
        for (;;) {
            index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            switch (m_request.type) {
            case ENG_READ_INT:
                requestReadInt(m_request.key);
                break;
            case ENG_READ_BUFFER:
                requestReadBuffer(m_request.key);
                break;
            case ENG_READ_STRING:
                requestReadString(m_request.key);
                break;
            default:
                trace.error(sProcessEventInvalidCallerDataRequestTypeMustNot, m_request.type);
                break;
            }
        }
        break;
    }
    case ENG_EVENT_ATTRIBUTE_INVALID:
        trace.info(sAttributeInvalid);
        abortInvalidAttribute(eventKey);
        break;
    case ENG_EVENT_BUSY:
        trace.info(sRequestBusy);
        abortBusy(eventKey);
        break;
    case ENG_EVENT_ERROR:
    default:
        trace.info(sAnUnhandledErrorOccured);
        abortFailed(eventKey);
        break;
    }
}

void CEngineeringAccessPresCtrlNavi::processEvent(const CSPHNavDiagInfoNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSPHNavDiagInfoEvent);
    const EngKey eventKey = ((EngKey)event.m_proxy << 32) + event.m_id;
    trace.info(sGotEventWithId0x, event.m_id);
    switch (event.m_type) {
    case ENG_EVENT_REQUEST_OK:
        trace.info(sRequestDataOk);
        processResponseToCSPHNavDiagInfo(event);
        break;
    case ENG_EVENT_REQUEST_INVALID:
        trace.info(sRequestDataInvalid);
        abortInvalidRequest(eventKey);
        break;
    case ENG_EVENT_ATTRIBUTE_OK: {
        trace.info(sAttributeDataOk);
        for (;;) {
            signed char index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            switch (m_request.type) {
            case ENG_READ_INT:
                requestReadInt(m_request.key);
                break;
            case ENG_READ_BUFFER:
                requestReadBuffer(m_request.key);
                break;
            case ENG_READ_STRING:
                requestReadString(m_request.key);
                break;
            default:
                trace.error(sProcessEventInvalidCallerDataRequestTypeMustNot, m_request.type);
                break;
            }
        }
        break;
    }
    case ENG_EVENT_ATTRIBUTE_INVALID:
        trace.info(sAttributeInvalid);
        abortInvalidAttribute(eventKey);
        break;
    case ENG_EVENT_BUSY:
        trace.info(sRequestBusy);
        abortBusy(eventKey);
        break;
    case ENG_EVENT_ERROR:
    default:
        trace.info(sAnUnhandledErrorOccured);
        abortFailed(eventKey);
        break;
    }
}

void CEngineeringAccessPresCtrlNavi::processEvent(const CSGNavNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSGNavEvent);
    const EngKey eventKey = ((EngKey)event.m_proxy << 32) + event.m_id;
    trace.info(sGotEventWithId0x, event.m_id);
    switch (event.m_type) {
    case ENG_EVENT_REQUEST_OK:
        trace.info(sRequestDataOk);
        break;
    case ENG_EVENT_REQUEST_INVALID:
        trace.info(sRequestDataInvalid);
        abortInvalidRequest(eventKey);
        break;
    case ENG_EVENT_ATTRIBUTE_OK: {
        trace.info(sAttributeDataOk);
        for (;;) {
            signed char index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            switch (m_request.type) {
            case ENG_READ_INT:
                requestReadInt(m_request.key);
                break;
            case ENG_READ_BUFFER:
                requestReadBuffer(m_request.key);
                break;
            case ENG_READ_STRING:
                requestReadString(m_request.key);
                break;
            default:
                trace.error(sProcessEventInvalidCallerDataRequestTypeMustNot, m_request.type);
                break;
            }
        }
        break;
    }
    case ENG_EVENT_ATTRIBUTE_INVALID:
        trace.info(sAttributeInvalid);
        abortInvalidAttribute(eventKey);
        break;
    case ENG_EVENT_BUSY:
        trace.info(sRequestBusy);
        abortBusy(eventKey);
        break;
    case ENG_EVENT_ERROR:
    default:
        trace.info(sAnUnhandledErrorOccured);
        abortFailed(eventKey);
        break;
    }
}

void CEngineeringAccessPresCtrlNavi::processEvent(const CSPHNavigationNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSPHNavigationEvent);
    const EngKey eventKey = ((EngKey)event.m_proxy << 32) + event.m_id;
    trace.info(sGotEventWithId0x, event.m_id);
    switch (event.m_type) {
    case ENG_EVENT_REQUEST_OK:
        trace.info(sRequestDataOk);
        break;
    case ENG_EVENT_REQUEST_INVALID:
        trace.info(sRequestDataInvalid);
        abortInvalidRequest(eventKey);
        break;
    case ENG_EVENT_ATTRIBUTE_OK: {
        trace.info(sAttributeDataOk);
        for (;;) {
            signed char index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            switch (m_request.type) {
            case ENG_READ_INT:
                requestReadInt(m_request.key);
                break;
            case ENG_READ_BUFFER:
                requestReadBuffer(m_request.key);
                break;
            case ENG_READ_STRING:
                requestReadString(m_request.key);
                break;
            default:
                trace.error(sProcessEventInvalidCallerDataRequestTypeMustNot, m_request.type);
                break;
            }
        }
        break;
    }
    case ENG_EVENT_ATTRIBUTE_INVALID:
        trace.info(sAttributeInvalid);
        abortInvalidAttribute(eventKey);
        break;
    case ENG_EVENT_BUSY:
        trace.info(sRequestBusy);
        abortBusy(eventKey);
        break;
    case ENG_EVENT_ERROR:
    default:
        trace.info(sAnUnhandledErrorOccured);
        abortFailed(eventKey);
        break;
    }
}

void CEngineeringAccessPresCtrlNavi::processEvent(const CSPHMapEngineeringNotificationEvent &event)
{
    CHBTrace trace(&traceProcessSPHMapEngineeringEvent);
    const EngKey eventKey = ((EngKey)event.m_proxy << 32) + event.m_id;
    trace.info(sGotEventWithId0x, event.m_id);
    switch (event.m_type) {
    case ENG_EVENT_REQUEST_OK:
        trace.info(sRequestDataOk);
        break;
    case ENG_EVENT_REQUEST_INVALID:
        trace.info(sRequestDataInvalid);
        abortInvalidRequest(eventKey);
        break;
    case ENG_EVENT_ATTRIBUTE_OK: {
        trace.info(sAttributeDataOk);
        for (;;) {
            signed char index = m_pending.find(eventKey);
            if (index == -1)
                break;
            m_request = m_pending.at(index);
            m_pending.remove(index);
            switch (m_request.type) {
            case ENG_READ_INT:
                requestReadInt(m_request.key);
                break;
            case ENG_READ_BUFFER:
                requestReadBuffer(m_request.key);
                break;
            case ENG_READ_STRING:
                requestReadString(m_request.key);
                break;
            default:
                trace.error(sProcessEventInvalidCallerDataRequestTypeMustNot, m_request.type);
                break;
            }
        }
        break;
    }
    case ENG_EVENT_ATTRIBUTE_INVALID:
        trace.info(sAttributeInvalid);
        abortInvalidAttribute(eventKey);
        break;
    case ENG_EVENT_BUSY:
        trace.info(sRequestBusy);
        abortBusy(eventKey);
        break;
    case ENG_EVENT_ERROR:
    default:
        trace.info(sAnUnhandledErrorOccured);
        abortFailed(eventKey);
        break;
    }
}
