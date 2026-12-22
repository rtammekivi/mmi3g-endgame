#ifndef CTELEPHONYCALLLISTACTIONHANDLERIMPL_H
#define CTELEPHONYCALLLISTACTIONHANDLERIMPL_H

#pragma interface

#include "CTelephonyPhone.h"

enum TelATCallState {
    AT_CALLSTATE_IDLE = 0,
    AT_CALLSTATE_INCOMING = 1,
    AT_CALLSTATE_DIALLING = 2,
    AT_CALLSTATE_ALERTING = 3,
    AT_CALLSTATE_ACTIVE = 4,
    AT_CALLSTATE_HOLD = 5,
    AT_CALLSTATE_WAITING = 6
};

enum TelATCallType {
    AT_CALLTYPE_VOICE = 1,
    AT_CALLTYPE_EMERGENCY = 2
};

enum TelReleaseCause {
    RELEASE_BUSY = 1,
    RELEASE_NORMAL = 2,
    RELEASE_NO_CARRIER = 3,
    RELEASE_NO_ANSWER = 4,
    RELEASE_DELAYED = 5,
    RELEASE_BLACKLISTED = 6,
    RELEASE_USER_REJECTED = 7
};

enum TelBearer {
    BEARER_VOICE = 0,
    BEARER_ALTERNATING_VOICE = 3,
    BEARER_ALTERNATING_DATA = 4,
    BEARER_VOICE_FOLLOWED_BY_DATA = 5
};

enum TelNumberType {
    NTYPE_NOINT = 0x81,
    NTYPE_INT = 0x91
};

enum TelResponseHold {
    RESPONSE_HOLD_NONE = 0,
    RESPONSE_HOLD_ACTIVE = 1
};

enum TelNetworkMode {
    NETWORK_CDMA = 0
};

enum CallListState {
    WAITING_CALLLIST_UPDATE = 0,
    PROCESSING_CALLLIST = 1,
    RECHECKING_CALLLIST = 2,
    SENDING_CALLLIST = 3,
    WAITING_DISCONNECT_TIMEOUT = 5,
    WAITING_RELEASE_CAUSE = 6,
    WAITING_NAME_RESOLUTION = 8,
    EMERGENCY_CALL = 11
};

typedef CTelList<CTelCallInformation> CTelCallList;
typedef CTelList<CTelCallDuration> CTelCallDurationList;

class CTelephonyCallListActionHandler {
public:
    virtual ~CTelephonyCallListActionHandler();
    virtual void checkCallListChanged() = 0;
    virtual void checkLastDisconnectReason() = 0;
    virtual void getCallList() = 0;
    virtual void hangupDataCalls() = 0;
    virtual void resetCallList() = 0;
    virtual void saveLastDisconnectReason(const int &reason) = 0;
    virtual void sendCallListUpdate() = 0;
    virtual void sendDisconnectResonUpdate() = 0;
    virtual void setCallListProcessingState(const int &state) = 0;
    virtual void startNameResolution() = 0;
    virtual void updateCallDurationList() = 0;
    virtual void updateCallDurationTimer() = 0;
    virtual void updateCallStates() = 0;
    virtual void updateConferenceCall() = 0;
    virtual void updateNewCall() = 0;
    virtual void processHangupAllResult(const int &result) = 0;
    virtual void processRequestResult(const int &state, const int &result) = 0;
    virtual void sendRequestResults(const int &result) = 0;
    virtual void processCallListReleaseCause() = 0;
    void switchState(int state) __asm__("FUN_0921a778");

private:
    int m_4;
};

class CTelephonyCallListActionHandlerImpl : public CTelephonyCallListActionHandler {
public:
    virtual void updateCallDurationTimer() __asm__("FUN_08995694");
    CTelCallInformation convertCallInformation(int id, int state, int callType, int mpty,
        CHBString number, int numberType, CHBString name) __asm__("FUN_0899572c");
    void logDrop(const char *reason, const char *provider) __asm__("FUN_08995964");
    virtual void setCallListProcessingState(const int &state) __asm__("FUN_08995a50");
    void finishEmergencyCall() __asm__("FUN_08995b50");
    virtual void checkCallListChanged() __asm__("FUN_08995c64");
    void checkNameResolutionNeeded() __asm__("FUN_08995d44");
    int checkEmergency(const CHBString &number) __asm__("FUN_08995e28");
    virtual void checkLastDisconnectReason() __asm__("FUN_08995ecc");
    virtual void processRequestResult(const int &state, const int &result) __asm__("FUN_08996024");
    virtual void hangupDataCalls() __asm__("FUN_08996120");
    virtual void processCallListReleaseCause() __asm__("FUN_0899620c");
    virtual void sendDisconnectResonUpdate() __asm__("FUN_0899636c");
    virtual void saveLastDisconnectReason(const int &reason) __asm__("FUN_08996664");
    virtual void getCallList() __asm__("FUN_08996704");
    virtual void updateNewCall() __asm__("FUN_08996934");
    virtual void startNameResolution() __asm__("FUN_08996b70");
    void cleanCallListForCDMA() __asm__("FUN_08996d40");
    virtual void updateConferenceCall() __asm__("FUN_08996ed0");
    virtual void sendRequestResults(const int &result) __asm__("FUN_0899706c");
    void printCallLists() __asm__("FUN_089971bc");
    virtual void sendCallListUpdate() __asm__("FUN_08997400");
    virtual void updateCallStates() __asm__("FUN_08997504");
    virtual void updateCallDurationList() __asm__("FUN_08997ed4");
    void prepareEmergencyCall() __asm__("FUN_0899810c");
    virtual void resetCallList() __asm__("FUN_089981d0");

private:
    CTelephonyPhone *m_phone;
    CTelList<int> m_ids;
    CTelList<TelATCallState> m_states;
    CTelList<TelATCallType> m_callTypes;
    CTelList<CHBString> m_numbers;
    CTelList<int> m_numberTypes;
    CTelList<int> m_5c;
    CTelList<int> m_mpty;
    CTelList<TelResponseHold> m_responseHold;
    CTelList<TelReleaseCause> m_releaseCauses;
    CTelList<TelBearer> m_bearers;
    CTelCallList m_callList;
};

extern const unsigned char invalidCallId __asm__("d_096f886c");
extern const CHBString emptyCallString __asm__("d_09a6b4c0");

#endif
