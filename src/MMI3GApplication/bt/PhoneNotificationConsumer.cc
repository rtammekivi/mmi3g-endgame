/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CallInfoC1ERKS_=0x08f7cbb8 _ZN8CallInfoD1Ev=0x08f7c3f8 _ZN15NetworkOperatorC1ERKS_=0x08f7bfb4 _ZN15NetworkOperatorD1Ev=0x08f7bfd8 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo telephonyTrace __asm__("d_09cde7c8");
extern const char msgBusy[] __asm__("s_0953a2fc");
extern const char msgReadOperatorListResult[] __asm__("s_0953a328");
extern const char msgSelectNetworkOperator[] __asm__("s_0953a36c");
extern const char msgCancelOperatorList[] __asm__("s_0953a3a8");
extern const char msgDial[] __asm__("s_0953a3dc");
extern const char msgHangup[] __asm__("s_0953a414");
extern const char msgHangupAll[] __asm__("s_0953a444");
extern const char msgPINCount[] __asm__("s_0953a474");
extern const char msgSSUnlock[] __asm__("s_0953a4b0");
extern const char msgSuppServiceInfo[] __asm__("s_0953a4e0");
extern const char msgAccept[] __asm__("s_0953a51c");
extern const char msgMemoryDial[] __asm__("s_0953a54c");
extern const char msgHold[] __asm__("s_0953a588");
extern const char msgResume[] __asm__("s_0953a5b4");
extern const char msgRHHold[] __asm__("s_0953a5e4");
extern const char msgRHAccept[] __asm__("s_0953a614");
extern const char msgRHReject[] __asm__("s_0953a644");
extern const char msgMPYSwap[] __asm__("s_0953a674");
extern const char msgMPYConference[] __asm__("s_0953a6a4");
extern const char msgMPYReject[] __asm__("s_0953a6dc");
extern const char msgMPYReplace[] __asm__("s_0953a710");
extern const char msgMPYSelect[] __asm__("s_0953a744");
extern const char msgMPYCallTransfer[] __asm__("s_0953a778");
extern const char msgSetHandsfree[] __asm__("s_0953a7b0");
extern const char msgUnexpectedEvent[] __asm__("s_0953a7d8");
extern const char msgStateNotOk[] __asm__("s_0953a7ec");
extern const char msgSeparator[] __asm__("s_0953a808");
extern const char msgCallIdList[] __asm__("s_0953a860");
extern const char msgCallStateList[] __asm__("s_0953a87c");
extern const char msgCallTypeList[] __asm__("s_0953a898");
extern const char msgNumberList[] __asm__("s_0953a8b4");
extern const char msgNumberTypeList[] __asm__("s_0953a8d0");
extern const char msgNameList[] __asm__("s_0953a8ec");
extern const char msgConferenceList[] __asm__("s_0953a908");
extern const char msgRhStateList[] __asm__("s_0953a924");
extern const char msgReleaseCauseList[] __asm__("s_0953a940");
extern const char msgModeList[] __asm__("s_0953a95c");
extern const char msgExtendedReleaseCause[] __asm__("s_0953a978");
extern const char msgOperatorCode[] __asm__("s_0953a990");
extern const char msgOperatorName[] __asm__("s_0953a9b0");
extern const char msgOperatorShortName[] __asm__("s_0953a9d0");
extern const char msgOperatorState[] __asm__("s_0953a9f0");
extern const char msgOperatorMode[] __asm__("s_0953aa10");
extern const char msgNetworkMode[] __asm__("s_0953aa30");
extern const char msgRegisterState[] __asm__("s_0953aa40");
extern const char dataInvalid[] __asm__("s_0953aa54");
extern const char dataNotAvailable[] __asm__("s_0953aa64");
extern const char dataOk[] __asm__("s_0953aa78");
extern const char unknown[] __asm__("s_0953aa80");
extern const char handsfreeOff[] __asm__("s_0953aa8c");
extern const char handsfreeOn[] __asm__("s_0953aaa0");
extern const char msgHandsfree[] __asm__("s_0953aab4");

class IntList {
public:
    int count() const { return m_count; }
    const int &at(int i) const __asm__("FUN_08073230");

private:
    int m_count;
    int m_4[3];
};

class StringList {
public:
    const CHBString &at(int i) const __asm__("FUN_080643b4");

private:
    int m_0[4];
};

class CallStateList {
public:
    const int &at(int i) const __asm__("FUN_084ab100");

private:
    int m_0[4];
};

class CallTypeList {
public:
    const int &at(int i) const __asm__("FUN_084c3140");

private:
    int m_0[4];
};

class RhStateList {
public:
    const int &at(int i) const __asm__("FUN_084c3174");

private:
    int m_0[4];
};

class ReleaseCauseList {
public:
    const int &at(int i) const __asm__("FUN_084c31a8");

private:
    int m_0[4];
};

class ModeList {
public:
    const int &at(int i) const __asm__("FUN_084c31dc");

private:
    int m_0[4];
};

struct CallInfo {
    CallInfo(const CallInfo &other);
    ~CallInfo();
    IntList m_callIds;
    CallStateList m_callStates;
    CallTypeList m_callTypes;
    StringList m_numbers;
    IntList m_numberTypes;
    StringList m_names;
    IntList m_conferences;
    RhStateList m_rhStates;
    ReleaseCauseList m_releaseCauses;
    ModeList m_modes;
};

struct NetworkOperator {
    NetworkOperator(const NetworkOperator &other);
    ~NetworkOperator();
    CHBString m_code;
    CHBString m_name;
    CHBString m_shortName;
    int m_state;
    int m_mode;
};

class CSGTelephonyDevicePhoneClientBase {
public:
    const NetworkOperator &networkOperator() const { return m_networkOperator; }
    const int &operatorMode() const { return m_operatorMode; }
    const CallInfo &callInfo() const { return m_callInfo; }
    const int &extendedReleaseCause() const { return m_extendedReleaseCause; }
    const int &registerState() const { return m_registerState; }
    const int &handsfree() const { return m_handsfree; }
    const int &operatorModeState() const { return m_operatorModeState; }
    const int &networkOperatorState() const { return m_networkOperatorState; }
    const int &callInfoState() const { return m_callInfoState; }
    const int &extendedReleaseCauseState() const { return m_extendedReleaseCauseState; }
    const int &registerStateState() const { return m_registerStateState; }
    const int &handsfreeState() const { return m_handsfreeState; }
    const int &result() const { return m_result; }
    const int &pinCount() const { return m_pinCount; }
    const int &reason() const { return m_reason; }
    const int &operatorCount() const { return m_operatorCount; }
    const int &suppServiceType() const { return m_suppServiceType; }
    const int &suppServiceAction() const { return m_suppServiceAction; }
    const int &callId() const { return m_callId; }

private:
    char m_pad0[120];
    NetworkOperator m_networkOperator;
    int m_operatorMode;
    char m_pad144[12];
    CallInfo m_callInfo;
    int m_extendedReleaseCause;
    char m_pad320[52];
    int m_registerState;
    int m_handsfree;
    char m_pad380[8];
    int m_operatorModeState;
    int m_networkOperatorState;
    char m_pad396[8];
    int m_callInfoState;
    int m_extendedReleaseCauseState;
    char m_pad412[20];
    int m_registerStateState;
    int m_handsfreeState;
    char m_pad440[128];
    int m_result;
    int m_pinCount;
    char m_pad576[4];
    int m_reason;
    int m_operatorCount;
    char m_pad588[120];
    int m_suppServiceType;
    int m_suppServiceAction;
    char m_pad716[20];
    int m_callId;
};

extern CSGTelephonyDevicePhoneClientBase *phoneProxy __asm__("d_09a37944");

class CHBEvent {
public:
    enum { Response = 512, Attribute = 514, Busy = 517 };
    int type() const { return m_type; }
    unsigned id() const { return m_id; }

private:
    char m_0[24];
    int m_type;
    unsigned m_id;
};

enum { DATA_NOT_AVAILABLE, DATA_INVALID, DATA_OK };

inline const char *dataStateName(int state)
{
    switch (state) {
    case DATA_INVALID:
        return dataInvalid;
    case DATA_NOT_AVAILABLE:
        return dataNotAvailable;
    case DATA_OK:
        return dataOk;
    default:
        return unknown;
    }
}

inline const char *handsfreeName(int handsfree)
{
    switch (handsfree) {
    case 0:
        return handsfreeOff;
    case 1:
        return handsfreeOn;
    default:
        return unknown;
    }
}

class PhoneNotificationConsumer {
public:
    void processEvent(const CHBEvent &event) __asm__("FUN_084c3210");
};

void PhoneNotificationConsumer::processEvent(const CHBEvent &event)
{
    CHBTrace trace(&telephonyTrace);
    switch (event.type()) {
    case CHBEvent::Busy:
        trace.info(msgBusy);
        break;
    case CHBEvent::Response:
        switch (event.id()) {
        case 0x80000003:
            trace.info(msgReadOperatorListResult, phoneProxy->result(), phoneProxy->reason(), phoneProxy->operatorCount());
            break;
        case 0x80000002:
            trace.info(msgSelectNetworkOperator, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000000f:
            trace.info(msgCancelOperatorList, phoneProxy->result());
            break;
        case 0x80000022: {
            int callId = phoneProxy->callId();
            int result = phoneProxy->result();
            int reason = phoneProxy->reason();
            trace.info(msgDial, result, reason, callId);
            break;
        }
        case 0x80000023:
            trace.info(msgHangup, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000024:
            trace.info(msgHangupAll, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000000:
            trace.info(msgPINCount, phoneProxy->result(), phoneProxy->pinCount());
            break;
        case 0x80000017:
            trace.info(msgSSUnlock, phoneProxy->result());
            break;
        case 0x80000018:
            trace.info(msgSuppServiceInfo, phoneProxy->suppServiceType(), phoneProxy->suppServiceAction());
            break;
        case 0x80000025:
            trace.info(msgAccept, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000026: {
            int result = phoneProxy->result();
            int reason = phoneProxy->reason();
            int callId = phoneProxy->callId();
            trace.info(msgMemoryDial, result, reason, callId);
            break;
        }
        case 0x80000027:
            trace.info(msgHold, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000028:
            trace.info(msgResume, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000029:
            trace.info(msgRHHold, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000002a:
            trace.info(msgRHAccept, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000002b:
            trace.info(msgRHReject, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000002c:
            trace.info(msgMPYSwap, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000002d:
            trace.info(msgMPYConference, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000002e:
            trace.info(msgMPYReject, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x8000002f:
            trace.info(msgMPYReplace, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000030:
            trace.info(msgMPYSelect, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000031:
            trace.info(msgMPYCallTransfer, phoneProxy->result(), phoneProxy->reason());
            break;
        case 0x80000032:
            trace.info(msgSetHandsfree, phoneProxy->result());
            break;
        default:
            trace.info(msgUnexpectedEvent);
            break;
        }
        break;
    case CHBEvent::Attribute:
        switch (event.id()) {
        case 0xc0000006: {
            int state = phoneProxy->callInfoState();
            CallInfo info = phoneProxy->callInfo();
            if (state != DATA_OK)
                trace.info(msgStateNotOk);
            trace.info(msgSeparator);
            for (int i = 0; i < info.m_callIds.count(); i++) {
                trace.info(msgCallIdList, i, info.m_callIds.at(i));
                trace.info(msgCallStateList, i, info.m_callStates.at(i));
                trace.info(msgCallTypeList, i, info.m_callTypes.at(i));
                trace.info(msgNumberList, i, info.m_numbers.at(i).c_str());
                trace.info(msgNumberTypeList, i, info.m_numberTypes.at(i));
                trace.info(msgNameList, i, info.m_names.at(i).c_str());
                trace.info(msgConferenceList, i, info.m_conferences.at(i));
                trace.info(msgRhStateList, i, info.m_rhStates.at(i));
                trace.info(msgReleaseCauseList, i, info.m_releaseCauses.at(i));
                trace.info(msgModeList, i, info.m_modes.at(i));
                trace.info(msgSeparator);
            }
            break;
        }
        case 0xc0000007: {
            int state = phoneProxy->extendedReleaseCauseState();
            int value = phoneProxy->extendedReleaseCause();
            if (state != DATA_OK)
                trace.info(msgStateNotOk);
            trace.info(msgExtendedReleaseCause, value);
            break;
        }
        case 0xc0000003: {
            int state = phoneProxy->networkOperatorState();
            NetworkOperator networkOperator = phoneProxy->networkOperator();
            if (state != DATA_OK)
                trace.info(msgStateNotOk);
            trace.info(msgOperatorCode, networkOperator.m_code.c_str());
            trace.info(msgOperatorName, networkOperator.m_name.c_str());
            trace.info(msgOperatorShortName, networkOperator.m_shortName.c_str());
            trace.info(msgOperatorState, networkOperator.m_state);
            trace.info(msgOperatorMode, networkOperator.m_mode);
            break;
        }
        case 0xc0000002: {
            int state = phoneProxy->operatorModeState();
            int value = phoneProxy->operatorMode();
            if (state != DATA_OK)
                trace.info(msgStateNotOk);
            trace.info(msgNetworkMode, value);
            break;
        }
        case 0xc000000d: {
            int state = phoneProxy->registerStateState();
            int value = phoneProxy->registerState();
            if (state != DATA_OK)
                trace.info(msgStateNotOk);
            trace.info(msgRegisterState, value);
            break;
        }
        case 0xc000000e: {
            int state = phoneProxy->handsfreeState();
            int handsfree = phoneProxy->handsfree();
            trace.info(msgHandsfree, dataStateName(state), handsfreeName(handsfree));
            break;
        }
        }
        break;
    }
}
