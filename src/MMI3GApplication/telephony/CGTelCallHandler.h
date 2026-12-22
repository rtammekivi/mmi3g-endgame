#ifndef CGTELCALLHANDLER_H
#define CGTELCALLHANDLER_H

#pragma interface
#include "../hb/CHBString.h"
#include "../hb/CHBTrace.h"
#include "CTelList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbCheckFailed(int line, const char *file, const char *message) __asm__("FUN_0807eea8");

extern const CHBTraceInfo traceTelCallHandler __asm__("d_09cdb4c4");
extern const char sourceFileTelCallHandler[] __asm__("s_095090ac");
extern const unsigned char invalidCallId __asm__("d_099366fc");
extern const int invalidTypeOfEntry __asm__("d_099366f8");

enum {
    ATTRIBUTE_CALL_STATE = 0xc0000004,
    ATTRIBUTE_RINGING_CALLS = 0xc000000a,
    ATTRIBUTE_DIALING_CALLS = 0xc000000b,
    ATTRIBUTE_ACTIVE_CALLS = 0xc000000c,
    ATTRIBUTE_ON_HOLD_CALLS = 0xc000000d,
    ATTRIBUTE_DISCONNECTING_CALLS = 0xc000000e,
    ATTRIBUTE_ACTIVE_DURATIONS = 0xc000000f,
    ATTRIBUTE_ON_HOLD_DURATIONS = 0xc0000010,
    ATTRIBUTE_ESTABLISHING_CALLS = 0xc0000016,
    ATTRIBUTE_DISCONNECT_REASON = 0xc0000019
};

enum { ATTRIBUTE_VALID = 2 };

enum { CALL_UNRESOLVED = 0, CALL_RESOLVING = 1, CALL_RESOLVED = 2 };

class CTelCallInfo {
public:
    CTelCallInfo();
    CTelCallInfo(const CTelCallInfo &other);
    virtual ~CTelCallInfo();
    CTelCallInfo &operator=(const CTelCallInfo &other) __asm__("FUN_08f7df60");
    int operator!=(const CTelCallInfo &other) const __asm__("FUN_08f7e020");
    void clear() __asm__("FUN_08f7e088");

    CHBString m_number;
    CHBString m_name;
    int m_typeOfEntry;
    int m_resolved;
    int m_multiparty;
    unsigned char m_callId;
};

class CTelCallInfoArray {
public:
    void removeAll() __asm__("FUN_08410690");
    void append(const CTelCallInfo &info) __asm__("FUN_08410a68");
    void removeLast() __asm__("FUN_0840d0a0");

    int m_count;
    int m_capacity;
    CTelCallInfo *m_data;
    CTelCallInfo m_default;
};

class CTelCallInfoList {
public:
    CTelCallInfoList();
    CTelCallInfoList(int capacity);
    int count() const { return m_calls.m_count; }
    CTelCallInfo &operator[](int i) __asm__("FUN_08409614");
    int removeAt(int i) __asm__("FUN_08f7e6f8");
    void removeAll() { m_calls.removeAll(); }
    void removeLast() { m_calls.removeLast(); }
    void append(CTelCallInfo info) { m_calls.append(info); }
    void add(const CTelCallInfo &info) { m_calls.append(info); }

    int m_0;
    CTelCallInfoArray m_calls;
};

class CTelCallStates {
public:
    CTelCallStates();
    CTelCallStates(int capacity);
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_08410058");
    void resize(int n, const int &fill) __asm__("FUN_08412320");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CTelMultipartyStates {
public:
    CTelMultipartyStates();
    CTelMultipartyStates(int capacity);
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_0840fd5c");
    void resize(int n, const int &fill) __asm__("FUN_0841244c");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CTelResolveStates {
public:
    CTelResolveStates();
    CTelResolveStates(int capacity);
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_084095a8");
    void append(const int &value) __asm__("FUN_08412ce8");
    void resize(int n, const int &fill) __asm__("FUN_08412fc8");
    void removeLast() __asm__("FUN_0840d510");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

CHBString multipartyCallStateName(int state) __asm__("FUN_08f7dab4");
CHBString telephonyErrorName(int error) __asm__("FUN_08f7dc20");

class CTelByteList {
public:
    CTelByteList();
    CTelByteList(int capacity);
    int count() const { return m_count; }
    unsigned char &operator[](int i) __asm__("FUN_08085ef4");
    const unsigned char &operator[](int i) const __asm__("FUN_08085ec0");
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    void resize(int n, const unsigned char &fill = 0) __asm__("FUN_08066840");
    void removeAt(int i) { remove(i, i); }
    void remove(int from, int to) __asm__("FUN_08412a04");

    int m_count;
    int m_capacity;
    unsigned char *m_data;
    unsigned char m_default;
};

class CTelStringList {
public:
    CTelStringList();
    CTelStringList(int capacity);
    int count() const { return m_count; }
    const CHBString &operator[](int i) const __asm__("FUN_080643b4");
    void append(const CHBString &value) __asm__("FUN_08064d54");
    void removeAll() __asm__("FUN_0806e1c4");

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CTelDurationList {
public:
    CTelDurationList();
    CTelDurationList(int capacity);
    int count() const { return m_count; }
    const unsigned &operator[](int i) const __asm__("FUN_0806baf8");
    void append(const unsigned &value) __asm__("FUN_0806bec8");
    void resize(int n, const unsigned &fill = 0) __asm__("FUN_0814b1e0");

    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CNameResolveRequest {
public:
    CNameResolveRequest();
    ~CNameResolveRequest();

    CTelCallInfoList m_calls;
};

class CGTelCallHandler;

class CNameResolveResult {
public:
    int count() const { return m_calls.m_count; }
    const int &size() const { return m_calls.m_count; }
    const CTelCallInfo &operator[](int i) const __asm__("FUN_084100c4");

    int m_0;
    CTelCallInfoArray m_calls;
};

class CNameResolveProxy {
public:
    int resolve(CGTelCallHandler *receiver, const CNameResolveRequest &request) __asm__("FUN_08472928");

    char m_0[100];
    int m_strategy;
    int m_strategyStatus;
    int m_callsStatus;
    int m_resultStatus;
    int m_result;
    CNameResolveResult m_resolvedCalls;
    const int &callsStatus() const { return m_callsStatus; }
    const int &strategy() const { return m_strategy; }
    const int &result() const { return m_result; }
    const CNameResolveResult &resolvedCalls() const { return m_resolvedCalls; }
};

class CDialNumberMethod {
public:
    int setTelNumber(const CHBString &number) __asm__("FUN_0840d148");
    int canCreateStartResult() __asm__("FUN_084ff678");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CHangUpCallMethod {
public:
    int setCallId(unsigned char callId) __asm__("FUN_0840d1a0");
    int canCreateStartResult() __asm__("FUN_084ff934");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CVoiceMailboxConnectMethod {
public:
    int canCreateStartResult() __asm__("FUN_08502aac");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CMPRejectMethod {
public:
    int canCreateStartResult() __asm__("FUN_08509b80");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

struct CTelArrayInfo {
    int m_0;
    int m_count;
};

class CCallDurationProperty {
public:
    int count() const { return m_array.m_count; }
    int getDuration(const void *field, int index) __asm__("FUN_08c639a0");

    char m_0[424];
    CTelArrayInfo m_array;
    char m_1b0[200];
    int m_durations;
};

class CConferenceProperty {
public:
    int count() const { return m_array.m_count; }
    int isMember(const void *field, int index) __asm__("FUN_08c63a44");

    char m_0[424];
    CTelArrayInfo m_array;
    char m_1b0[168];
    int m_members;
};

class CCallStateProperty {
public:
    unsigned char count() const { return m_count; }
    int getValue(const void *field, int index) __asm__("FUN_08c625b0");
    int state(int index) { return getValue(m_states, index); }
    int multiparty(int index) { return getValue(m_multiparty, index); }

    char m_0[434];
    unsigned char m_count;
    int m_1b4;
    int m_states[4];
    int m_multiparty[4];
};

class CCallNumbersProperty {
public:
    unsigned char count() const { return m_count; }
    const CHBString &getString(const void *field, int index) __asm__("FUN_08c62308");
    const CHBString &number(int index) { return getString(&m_numbers, index); }
    const CHBString &name(int index) { return getString(&m_names, index); }

    char m_0[434];
    unsigned char m_count;
    int m_1b4;
    int m_numbers[4];
    int m_names[4];
};

class CTelEnumField {
public:
    int get() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CTelIntField {
public:
    int get() const __asm__("FUN_0809e6ec");
};

class CTelStringField {
public:
    const CHBString &get() const __asm__("FUN_08c57118");
};

class CTelPropertyAccess {
public:
    int enumAt(int offset) const { return ((const CTelEnumField *)(m_0 + offset))->get(); }
    int intAt(int offset) const { return ((const CTelIntField *)(m_0 + offset))->get(); }
    const CHBString &stringAt(int offset) const { return ((const CTelStringField *)(m_0 + offset))->get(); }

    char m_0[424];
};

class COperatorListProperty {
public:
    unsigned char count() const { return m_count; }
    int getValue(const void *field, int index) __asm__("FUN_08c625b0");
    const CHBString &getString(const void *field, int index) __asm__("FUN_08c62308");
    int state(int index) { return getValue(m_states, index); }
    const CHBString &name(int index) { return getString(m_names, index); }

    char m_0[434];
    unsigned char m_count;
    int m_1b4;
    int m_states[8];
    int m_names[4];
};

class CServiceProperty {
public:
    int count() const { return m_array.m_count; }
    int isActive(const void *field, int index) __asm__("FUN_08c63a44");

    char m_0[424];
    CTelArrayInfo m_array;
    char m_1b0[88];
    int m_services;
};

class CCallWaitingMethod {
public:
    int setAction(int action) __asm__("FUN_08413aa8");
    int setServiceClass(int serviceClass) __asm__("FUN_08413b00");
    int canCreateStartResult() __asm__("FUN_08509458");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CClirMethod {
public:
    int setAction(int action) __asm__("FUN_08413a50");
    int canCreateStartResult() __asm__("FUN_08501208");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CCallForwardMethod {
public:
    int setMode(int mode) __asm__("FUN_08413790");
    int setReason(int reason) __asm__("FUN_08413738");
    int setCallType(int callType) __asm__("FUN_084137e8");
    int setTelNumber(const CHBString &number) __asm__("FUN_08413840");
    int setTime(unsigned char time) __asm__("FUN_08413898");
    int canCreateStartResult() __asm__("FUN_085004c0");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CCallBarringMethod {
public:
    int setType(int type) __asm__("FUN_084138f0");
    int setMode(int mode) __asm__("FUN_08413948");
    int setCallType(int callType) __asm__("FUN_084139a0");
    int setPassword(const CHBString &password) __asm__("FUN_084139f8");
    int canCreateStartResult() __asm__("FUN_08500bb8");
    int sendStartResult() __asm__("FUN_08c6d43a");
};

class CPhoneEnableMethod;
class CChangeLockCodeMethod;

class CTelephoneFblockAccess {
public:
    CPhoneEnableMethod *phoneEnable() __asm__("FUN_08509dcc");
    CChangeLockCodeMethod *changeLockCode() __asm__("FUN_08509de0");
    CCallNumbersProperty *callNumbers() __asm__("FUN_08509e6c");
    CDialNumberMethod *dialNumber() __asm__("FUN_08509e08");
    CHangUpCallMethod *hangUpCall() __asm__("FUN_08509e1c");
    CCallStateProperty *callState() __asm__("FUN_08509e30");
    CCallDurationProperty *callDuration() __asm__("FUN_08509e44");
    CVoiceMailboxConnectMethod *voiceMailboxConnect() __asm__("FUN_08509f70");
    CConferenceProperty *conference() __asm__("FUN_0850a064");
    CMPRejectMethod *mpReject() __asm__("FUN_0850a184");
    CTelPropertyAccess *lockState() __asm__("FUN_08509df4");
    CCallForwardMethod *callForward() __asm__("FUN_08509ea8");
    CCallBarringMethod *callBarring() __asm__("FUN_08509ed0");
    CClirMethod *clir() __asm__("FUN_08509ee4");
    COperatorListProperty *operatorList() __asm__("FUN_08509ef8");
    CTelPropertyAccess *suppService() __asm__("FUN_08509f20");
    CTelPropertyAccess *lineState() __asm__("FUN_08509f34");
    CTelPropertyAccess *registerState() __asm__("FUN_08509f48");
    CServiceProperty *services() __asm__("FUN_08509fac");
    CTelPropertyAccess *callForwardStatus() __asm__("FUN_0850a10c");
    CTelPropertyAccess *callWaitingStatus() __asm__("FUN_0850a124");
    CCallWaitingMethod *callWaiting() __asm__("FUN_0850a13c");
    CTelPropertyAccess *callBarringStatus() __asm__("FUN_0850a154");
    CTelPropertyAccess *clirStatus() __asm__("FUN_0850a16c");
};

class CTelSuppServiceState;
class CTelServiceStates;
class CTelCallWaitingStatus;
class CTelCallForwardStatus;

class CSimCardReaderList {
public:
    int count() const { return m_count; }
    const int &operator[](int i) const __asm__("FUN_0841972c");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CTelephonyStubAccess {
public:
    CTelephonyStubAccess();
    ~CTelephonyStubAccess();

    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void vf10();
    virtual void updateInstanceId(unsigned char id);
    virtual void updateStartupState(const int &state);
    virtual void vf1c();
    virtual void vf20();
    virtual void updateLockState(const int &state);
    virtual void updateRegisterState(const int &state);
    virtual void updateLineState(const int &state);
    virtual void vf30();
    virtual void updateNetworkName(const CHBString &name);
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void updateSuppServiceState(const CTelSuppServiceState &state);
    virtual void updateServiceStates(const CTelServiceStates &states);
    virtual void updateCallWaitingStatus(const CTelCallWaitingStatus &status);
    virtual void updateClirStatus(const int &status);
    virtual void updateClirOutgoingCall(const int &status);
    virtual void vf78();
    virtual void vf7c();
    virtual void updateCallForwardStatus(const CTelCallForwardStatus &status);
    virtual void vf84();
    virtual void vf88();
    virtual void updateSuppServiceRequest(const CHBString &text);
    virtual void updateSuppServiceNotify(const CHBString &text);
    virtual void updateSuppServiceRelease(const CHBString &text);
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfec();
    virtual void vfe8();
    virtual void reset() __asm__("FUN_08413034");
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void responsePhoneEnable(const int &result);
    virtual void vf120();
    virtual void responseDialNumber(const int &result, const unsigned char &callId);
    virtual void vf128();
    virtual void vf12c();
    virtual void responseHangUpCall(const int &result);
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();

    const int &lockState() const { return m_unlocking; }

    const unsigned char &instanceId() const { return m_instanceId; }
    const int &activation() const { return m_activation; }
    const int &phoneStatus() const { return m_phoneStatus; }
    const int &power() const { return m_power; }
    const int &registration() const { return m_registration; }
    const int &line() const { return m_line; }
    const unsigned short &signalQuality() const { return m_signalQuality; }
    const CHBString &networkName() const { return m_networkName; }
    const int &handsFree() const { return m_handsFree; }
    const int &mute() const { return m_mute; }
    const int &multipartyCall() const { return m_multipartyCall; }
    const CHBString &serialNumber() const { return m_serialNumber; }

    void sendError(unsigned id) __asm__("FUN_0846c660");
    void notifyAttribute(unsigned id) __asm__("FUN_0846d8a0");

    int m_4[30];
    unsigned char m_instanceId;
    int m_activation;
    int m_phoneStatus;
    int m_power;
    int m_unlocking;
    int m_registration;
    int m_line;
    unsigned short m_signalQuality;
    CHBString m_networkName;
    int m_handsFree;
    int m_mute;
    int m_multipartyCall;
    CTelCallInfoList m_ringingCalls;
    CTelCallInfoList m_establishingCalls;
    CTelCallInfoList m_dialingCalls;
    CTelCallInfoList m_activeCalls;
    CTelCallInfoList m_onHoldCalls;
    CTelCallInfoList m_disconnectingCalls;
    CTelDurationList m_activeDurations;
    CTelDurationList m_onHoldDurations;
    CHBString m_serialNumber;
    int m_1d8;
    CSimCardReaderList m_simCardReaders;
    int m_1ec[23];
    int m_instanceIdStatus;
    int m_activationStatus;
    int m_phoneStatusStatus;
    int m_powerStatus;
    int m_unlockingStatus;
    int m_registrationStatus;
    int m_lineStatus;
    int m_signalQualityStatus;
    int m_networkNameStatus;
    int m_handsFreeStatus;
    int m_muteStatus;
    int m_callStateStatus;
    int m_ringingCallsStatus;
    int m_establishingCallsStatus;
    int m_dialingCallsStatus;
    int m_activeCallsStatus;
    int m_onHoldCallsStatus;
    int m_disconnectingCallsStatus;
    int m_activeDurationsStatus;
    int m_onHoldDurationsStatus;
    int m_serialNumberStatus;
    int m_simCardReadersStatus;
    int m_2a0[3];
    int m_disconnectReasonStatus;
    int m_2b0[7];
};

class CNameResolveEvent {
public:
    int isAnswer() const { return m_type == 0x200; }

    int m_0[6];
    int m_type;
    unsigned m_id;
};

class CNameResolveReceiver {
public:
    CNameResolveReceiver();
    virtual void vf0();
    virtual void vf4();
    virtual void handleResolveEvent(CNameResolveEvent *event) __asm__("FUN_084100dc");

private:
    int m_4[3];
};

class CGTelCallHandler : public CNameResolveReceiver {
public:
    CGTelCallHandler(CTelephoneFblockAccess *phone, CTelephonyStubAccess *stub);
    virtual void handleResolveEvent(CNameResolveEvent *event) __asm__("FUN_084100dc");
    virtual void vfc();
    virtual void vf10();
    virtual void handleCallState() __asm__("FUN_084124b8");
    virtual void handleConference() __asm__("FUN_084114f4");
    virtual void handleCallNumbers() __asm__("FUN_084132f8");
    virtual void handleCallDuration() __asm__("FUN_08411fbc");
    virtual void dialNumber(const CHBString &number) __asm__("FUN_08410e1c");
    virtual void dialNumberWithName(const CHBString &number, const CHBString &name, const int &typeOfEntry) __asm__("FUN_08410c5c");
    virtual void vf2c();
    virtual void vf30();
    virtual void callMailbox() __asm__("FUN_08410a84");
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void hangUpCall(const int &callToHangUp) __asm__("FUN_084116a0");
    virtual void hangUpNextCall(const int &result) __asm__("FUN_08412a60");
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void reset() __asm__("FUN_08413034");
    virtual int needsResolve(unsigned char callId) __asm__("FUN_0840fc9c");
    virtual int resolveCallInfos() __asm__("FUN_08410fcc");
    virtual void updateCallInfos() __asm__("FUN_0840fd90");
    virtual int updateCallInfoList(CTelCallInfoList &calls, const CTelByteList &callIds) __asm__("FUN_08411968");
    virtual int decodeCallState(int state) __asm__("FUN_0840d52c");
    virtual int decodeCallStates() __asm__("FUN_084112a4");
    virtual int convertMultiparty(int state) __asm__("FUN_0840db2c");
    virtual void updateDurations() __asm__("FUN_08412060");
    virtual void resizeCallInfos() __asm__("FUN_084134d8");
    virtual void handleDialNumberResult(const int &result, unsigned char callId) __asm__("FUN_084106cc");

    int toMultiparty(const int &state) { return convertMultiparty(state); }
    void stripDtmf(CHBString &number) __asm__("FUN_0840e8b4");
    void hangUpCalls(const CTelByteList &callIds) __asm__("FUN_084115f4");

    CTelephonyStubAccess *m_stub;
    CTelephoneFblockAccess *m_phone;
    CNameResolveProxy *m_nameResolver;
    int *m_multipartyCallState;
    CTelCallInfoList *m_dialingResults;
    CTelCallInfoList *m_ringingResults;
    CTelCallInfoList *m_activeResults;
    CTelCallInfoList *m_onHoldResults;
    CTelCallInfoList *m_disconnectingResults;
    CTelCallInfoList *m_establishingCalls;
    CTelCallInfoList *m_dialingCalls;
    CTelCallInfoList *m_ringingCalls;
    CTelCallInfoList *m_activeCalls;
    CTelCallInfoList *m_onHoldCalls;
    CTelCallInfoList *m_disconnectingCalls;
    CTelDurationList *m_activeDurations;
    CTelDurationList *m_onHoldDurations;
    CTelCallStates m_callStates;
    CTelMultipartyStates m_multipartyStates;
    CTelStringList m_names;
    CTelStringList m_numbers;
    CTelDurationList m_durations;
    int m_resolveStrategy;
    CTelResolveStates m_resolveStates;
    CTelCallInfoList m_callInfos;
    int m_resolveRunning;
    int m_resolvePending;
    CTelByteList m_callsToHangUp;
    int m_hangUpPending;
    CTelByteList m_multipartyCallIds;
    CTelByteList m_dialingCallIds;
    CTelByteList m_ringingCallIds;
    CTelByteList m_activeCallIds;
    CTelByteList m_onHoldCallIds;
    CTelByteList m_disconnectingCallIds;
    CTelByteList m_conferenceCallIds;
    CHBString m_separators;
    CHBString m_mailboxNumber;
    int m_dialPending;
    int m_dialAllowed;
    CHBString m_dialedNumber;
    CTelCallInfo m_dialedCall;
    unsigned char m_dialedCallId;
};

#endif
