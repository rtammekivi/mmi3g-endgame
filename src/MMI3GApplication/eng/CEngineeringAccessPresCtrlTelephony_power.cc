/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZThn100_N35CEngineeringAccessPresCtrlTelephony12processEventERK30CSPHTelephonyNotificationEvent=0x08940024 _ZThn212_N35CEngineeringAccessPresCtrlTelephony12processEventERK31CSPHBtPresCtrlNotificationEvent=0x089401c4 */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04a90");
extern const CHBTraceInfo traceProcessTelephonyEvent __asm__("d_09d04a54");
extern const CHBTraceInfo traceProcessBtPresCtrlEvent __asm__("d_09d04a54");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096ddd70");
extern const char sRequestWriteIntAcceptCallIsAvailable[] __asm__("s_096dddbc");
extern const char sRequestWriteIntGsmOnOffActual[] __asm__("s_096dde0c");
extern const char sSetGsmOn[] __asm__("s_096dde30");
extern const char sSetGsmOff[] __asm__("s_096dde3c");
extern const char sRequestWriteIntGsmOnOffStored[] __asm__("s_096dde48");
extern const char sSetGsmOnPersist[] __asm__("s_096dde6c");
extern const char sSetGsmOffPersist[] __asm__("s_096dde80");
extern const char sRequestWriteIntUnknownKeyOrNotInThe[] __asm__("s_096dde94");
extern const char sProccessEventGotEventWithUpdIdAcceptCall[] __asm__("s_096deda4");
extern const char sProccessEventGotEventWithUpdIdResponseTelPower[] __asm__("s_096dedfc");
extern const char sProccessEventForGsmOnOffActual[] __asm__("s_096dee58");
extern const char sGotAnUnexpectedEventInCSPHTelephonyNotificationEventX[] __asm__("s_096deea4");
extern const char sProccessEventGotEventWithUpdIdResponseGetCradleCount[] __asm__("s_096deee4");
extern const char sProccessEventMCountOfHUCIs[] __asm__("s_096def48");
extern const char sProccessEventGotEventWithUpdIdResponseGetBthsInCradleCount[] __asm__("s_096def90");
extern const char sRequestReadIntDataForNbOfConnectedHuc[] __asm__("s_096deff8");
extern const char sRequestReadIntDataForNbOfConnectedHuc2[] __asm__("s_096df05c");
extern const char sProccessEventMCountOfHUCIsAndCountOfHandsetIs[] __asm__("s_096df0d4");
extern const char sGotAnUnexpectedEventInCSPHBtPresCtrlNotificationEventX[] __asm__("s_096df138");

class CSPHTelephonyNotificationEvent : public CEngineeringNotificationEvent {
};

class CSPHBtPresCtrlNotificationEvent : public CEngineeringNotificationEvent {
};

void CEngineeringAccessPresCtrlTelephony::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch (key) {
    case 0x60041: {
        trace.info(sRequestWriteIntAcceptCallIsAvailable);
        int mode;
        switch (value) {
        case 1:
            mode = 0;
            break;
        case 2:
            mode = 1;
            break;
        case 3:
            mode = 2;
            break;
        default:
            m_listener->responseWriteInt(1, key, 4);
            return;
        }
        mSPHTelephonyProxyPtr->requestAcceptCall(this, mode);
        break;
    }
    case 0x6003f:
        trace.info(sRequestWriteIntGsmOnOffActual);
        if (value == 1) {
            trace.info(sSetGsmOn);
            mSPHTelephonyProxyPtr->requestTelPower(this, 1);
        } else {
            trace.info(sSetGsmOff);
            mSPHTelephonyProxyPtr->requestTelPower(this, 0);
        }
        break;
    case 0x60040:
        trace.info(sRequestWriteIntGsmOnOffStored);
        if (value == 1) {
            trace.info(sSetGsmOnPersist);
            mSCradleDiagnoseProxyPtr->requestSetGsmPersistent(1);
        } else {
            trace.info(sSetGsmOffPersist);
            mSCradleDiagnoseProxyPtr->requestSetGsmPersistent(0);
        }
        m_listener->responseWriteInt(1, 0x60040, ENG_OK);
        break;
    default:
        trace.info(sRequestWriteIntUnknownKeyOrNotInThe);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlTelephony::processEvent(const CSPHTelephonyNotificationEvent &event)
{
    CHBTrace trace(&traceProcessTelephonyEvent);
    switch (event.m_id) {
    case 0x80000005:
        trace.info(sProccessEventGotEventWithUpdIdAcceptCall);
        m_listener->responseWriteInt(1, 0x60041, ENG_OK);
        break;
    case 0x8000000b:
        trace.info(sProccessEventGotEventWithUpdIdResponseTelPower);
        trace.info(sProccessEventForGsmOnOffActual);
        m_listener->responseWriteInt(1, 0x6003f, ENG_OK);
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEventInCSPHTelephonyNotificationEventX, event.m_id);
        break;
    }
}

void CEngineeringAccessPresCtrlTelephony::processEvent(const CSPHBtPresCtrlNotificationEvent &event)
{
    CHBTrace trace(&traceProcessBtPresCtrlEvent);
    int connected = 0;
    switch (event.m_id) {
    case 0x80000002:
        trace.info(sProccessEventGotEventWithUpdIdResponseGetCradleCount);
        m_304 = mSPHBtPresCtrlProxyPtr->getCount(m_60);
        if (m_60 != 2)
            m_304 = 0;
        trace.info(sProccessEventMCountOfHUCIs, m_304);
        break;
    case 0x80000001: {
        trace.info(sProccessEventGotEventWithUpdIdResponseGetBthsInCradleCount);
        int handsets = mSPHBtPresCtrlProxyPtr->getCount(m_60);
        trace.info(sProccessEventMCountOfHUCIs, m_304);
        if (m_60 == 2) {
            if (m_304 != 2)
                connected = m_304 + handsets;
            else
                connected = handsets + 3;
            trace.info(sRequestReadIntDataForNbOfConnectedHuc, connected);
            m_listener->responseReadInt(1, 0x60050, connected, ENG_OK);
        } else {
            trace.info(sRequestReadIntDataForNbOfConnectedHuc2, connected);
            m_listener->responseReadInt(1, 0x60050, connected, 4);
        }
        trace.info(sProccessEventMCountOfHUCIsAndCountOfHandsetIs, m_304, handsets);
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sGotAnUnexpectedEventInCSPHBtPresCtrlNotificationEventX, event.m_id);
        break;
    }
}
