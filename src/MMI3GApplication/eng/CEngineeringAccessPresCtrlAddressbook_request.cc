/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlAddressbook.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d048b8");
extern const char sRequestWriteIntKeyValue[] __asm__("s_096da968");
extern const char sOadbCancelling[] __asm__("s_096da9b8");
extern const char sNotInTheSwitch[] __asm__("s_096da9c8");

extern const CHBTraceInfo traceProcessEvent __asm__("d_09d048a0");
extern const char sProcessEventCancelling[] __asm__("s_096da9dc");

extern const CHBTraceInfo traceRequestReadInt __asm__("d_09d048ac");
extern const char sRequestReadIntKey[] __asm__("s_096daa24");
extern const char sCancellingNotAvailable[] __asm__("s_096daa68");
extern const char sReadNotInTheSwitch[] __asm__("s_096daab4");
extern const EngKey cancellingId __asm__("d_096daacc");

class CSPProfMgrEngineeringNotificationEvent : public CEngineeringNotificationEvent {
};

enum {
    OADB_CANCELLING = 0xc0000
};

void CEngineeringAccessPresCtrlAddressbook::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKeyValue, key, value);
    switch (key) {
    case OADB_CANCELLING:
        trace.info(sOadbCancelling);
        mSPProfMgrEngineeringProxyPtr->requestCancelImport(value != 0);
        m_listener->responseWriteInt(1, key, ENG_OK);
        break;
    default:
        trace.info(sNotInTheSwitch);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlAddressbook::processEvent(const CSPProfMgrEngineeringNotificationEvent &event)
{
    CHBTrace trace(&traceProcessEvent);
    if (event.m_id == 0xc0000000) {
        trace.info(sProcessEventCancelling);
        int state;
        int cancelling = mSPProfMgrEngineeringProxyPtr->getCancelling(state);
        if (state == 2) {
            int yes = 1;
            int no = 0;
            m_listener->responseReadInt(1, OADB_CANCELLING, (int)(cancelling ? yes : no), ENG_OK);
        } else {
            m_listener->responseReadInt(1, OADB_CANCELLING, 0, 6);
        }
    }
}

void CEngineeringAccessPresCtrlAddressbook::requestReadInt(const EngKey &key)
{
    CHBTrace trace(&traceRequestReadInt);
    trace.info(sRequestReadIntKey, key);
    switch (key) {
    case OADB_CANCELLING: {
        trace.info(sOadbCancelling);
        int state;
        int cancelling = mSPProfMgrEngineeringProxyPtr->getCancelling(state);
        int yes = 1;
        int no = 0;
        if (state == 2) {
            m_listener->responseReadInt(1, key, (int)(cancelling ? yes : no), ENG_OK);
            break;
        }
        trace.info(sCancellingNotAvailable);
        m_event = ((EngKey)(int)mSPProfMgrEngineeringProxyPtr << 32) + cancellingId;
        m_request.key = key;
        m_request.type = ENG_READ_INT;
        m_pending.insert(m_event, m_request);
        mSPProfMgrEngineeringProxyPtr->requestNotification(0xc0000000, this);
        return;
    }
    default:
        trace.info(sReadNotInTheSwitch);
        m_listener->responseReadInt(1, key, 0, ENG_INVALID_KEY);
        break;
    }
}
