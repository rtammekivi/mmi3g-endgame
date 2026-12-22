#ifndef CGTELCALLHANDLER_H
#define CGTELCALLHANDLER_H

#pragma interface

#include "CHBString.h"

struct CTelBoolProperty {
    int getValue() const __asm__("FUN_0809e6ec");

    int m_0[6];
};

struct CTelTextProperty {
    const CHBString &getText() const __asm__("FUN_08c57118");

    int m_0[6];
};

struct CTelFunction {
    int send() __asm__("FUN_08c6d43a");

    char m_0[424];
};

struct CTelMutingFunction : public CTelFunction {
    int setMute(int on) __asm__("FUN_0840d108");
    int setSource(int source) __asm__("FUN_0840d0bc");
    int requestSet() __asm__("FUN_084fe1c8");

    CTelBoolProperty m_source;
    CTelBoolProperty m_mute;
};

struct CTelDialNumberFunction : public CTelFunction {
    int requestAbort() __asm__("FUN_084ff660");
    int setNumber(const CHBString &number) __asm__("FUN_0840d148");
    int requestStart() __asm__("FUN_084ff678");
};

struct CTelHangupCallFunction : public CTelFunction {
    int setCallId(int callId) __asm__("FUN_0840d1a0");
    int requestStart() __asm__("FUN_084ff934");
};

struct CTelAcceptCallFunction : public CTelFunction {
    int setCallId(int callId) __asm__("FUN_0840d1f8");
    int requestStart() __asm__("FUN_084ffda0");
};

struct CTelCallHoldFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelResumeCallFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelCallDeflectionFunction : public CTelFunction {
    int setNumber(const CHBString &number) __asm__("FUN_0840d250");
    int requestStart() __asm__("FUN_085007d4");
};

struct CTelVoiceMailboxFunction : public CTelFunction {
    int setNumber(const CHBString &number) __asm__("FUN_0840d2a8");
    int requestSet() __asm__("FUN_08502710");

    CTelTextProperty m_number;
};

struct CTelSendDTMFFunction : public CTelFunction {
    int setTones(const CHBString &tones) __asm__("FUN_0840d300");
    int requestStart() __asm__("FUN_08502d88");
};

struct CTelHandsFreeFunction : public CTelFunction {
    int setOn(int on) __asm__("FUN_0840d358");

    CTelBoolProperty m_on;
};

struct CTelAcceptHeldFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelAcceptWaitingFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelSwapFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelHoldAcceptWaitingFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelReleaseAllAcceptWaitingFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

struct CTelSplitFunction : public CTelFunction {
    int setCallId(int callId) __asm__("FUN_0840d3b0");
    int requestStart() __asm__("FUN_085069e0");
};

struct CTelJoinFunction : public CTelFunction {
    int requestStart() __asm__("FUN_08c66730");
};

class CTelDevice {
public:
    unsigned char instanceId() const { return m_instanceId; }
    CTelMutingFunction *getMuting() __asm__("FUN_08509db8");
    CTelDialNumberFunction *getDialNumber() __asm__("FUN_08509e08");
    CTelHangupCallFunction *getHangupCall() __asm__("FUN_08509e1c");
    CTelAcceptCallFunction *getAcceptCall() __asm__("FUN_08509e58");
    CTelCallHoldFunction *getCallHold() __asm__("FUN_08509e80");
    CTelResumeCallFunction *getResumeCall() __asm__("FUN_08509e94");
    CTelCallDeflectionFunction *getCallDeflection() __asm__("FUN_08509ebc");
    CTelVoiceMailboxFunction *getVoiceMailbox() __asm__("FUN_08509f5c");
    CTelSendDTMFFunction *getSendDTMF() __asm__("FUN_08509f84");
    CTelHandsFreeFunction *getHandsFree() __asm__("FUN_08509f98");
    CTelAcceptHeldFunction *getAcceptHeld() __asm__("FUN_08509fd4");
    CTelAcceptWaitingFunction *getAcceptWaiting() __asm__("FUN_08509fec");
    CTelSwapFunction *getSwap() __asm__("FUN_0850a004");
    CTelHoldAcceptWaitingFunction *getHoldAcceptWaiting() __asm__("FUN_0850a01c");
    CTelReleaseAllAcceptWaitingFunction *getReleaseAllAcceptWaiting() __asm__("FUN_0850a04c");
    CTelSplitFunction *getSplit() __asm__("FUN_0850a07c");
    CTelJoinFunction *getJoin() __asm__("FUN_0850a094");

private:
    char m_0[64];
    unsigned char m_instanceId;
};

struct CTelCallInfo {
    CTelCallInfo();
    ~CTelCallInfo();
    CTelCallInfo &operator=(const CTelCallInfo &other) __asm__("FUN_08f7df60");
    int operator!=(const CTelCallInfo &other) const __asm__("FUN_08f7e020");
    void clear() __asm__("FUN_08f7e088");
    void setCallId(unsigned char callId) { m_callId = callId; }
    void setNumber(const CHBString &number) { m_number = number; }
    void setName(const CHBString &name) { m_name = name; }
    void setMode(int mode) { m_mode = mode; }
    void setResolved(int resolved) { m_resolved = resolved; }
    void setType(int type) { m_type = type; }
    const unsigned char &getCallId() const { return m_callId; }

    int m_0;
    CHBString m_number;
    CHBString m_name;
    int m_mode;
    int m_resolved;
    int m_type;
    unsigned char m_callId;
};

class CTelCallInfoList {
public:
    ~CTelCallInfoList();
    int count() const { return m_count; }
    CTelCallInfo &operator[](int index) __asm__("FUN_08409614");
    int find(const CHBString &number) const __asm__("FUN_08f7e58c");

private:
    int m_0;
    int m_count;
    int m_8[2];
};

class CTelCallIdList {
public:
    ~CTelCallIdList();
    int count() const { return m_count; }
    unsigned char &operator[](int index) __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_4[3];
};

class CTelTextList {
public:
    ~CTelTextList();
    const CHBString &operator[](int index) const __asm__("FUN_080643b4");

private:
    int m_0[4];
};

class CTelValueList {
public:
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_0806baf8");

private:
    int m_count;
    int m_4[3];
};

class CTelModeList {
public:
    ~CTelModeList();
    int &operator[](int index) __asm__("FUN_0840fd5c");

private:
    int m_0[4];
};

class CTelResolveStateList {
public:
    ~CTelResolveStateList();
    int &operator[](int index) __asm__("FUN_084095a8");

private:
    int m_0[4];
};

class CTelTimeList {
public:
    ~CTelTimeList();

private:
    int m_0[4];
};

class CTelPendingList {
public:
    ~CTelPendingList();

private:
    int m_0[4];
};

extern const int unknownCallMode __asm__("d_099366f8");

CHBString multiPartyStateText(int state) __asm__("FUN_08f7dab4");

class CTelNameResolveClient {
public:
    static CTelNameResolveClient *find(const char *name) __asm__("FUN_08472838");
    void registerClient(unsigned id, void *client) __asm__("FUN_084728ac");
    void unregisterClient(void *client) __asm__("FUN_084728c0");
    void release() __asm__("FUN_08472864");
};

class CTelCallService {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void onHandsFreeMode(const int &mode);
    virtual void onMuteStatus(const int &status);
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void onDTMFActive(int active);
    virtual void onMailboxNumber(const CHBString &number);
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void onAcceptCallFailed(const int &reason);
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void onDTMFResult(const int &result);
    void notifyAttribute(unsigned id) __asm__("FUN_0846d8a0");
    void sendError(unsigned id) __asm__("FUN_0846c660");
    int isSendDTMFInProgress() const { return m_dtmfState == 2 && m_dtmfActive; }

private:
    char m_4[512];
    int m_dtmfActive;
    char m_208[164];
    int m_dtmfState;
};

class CTelCallHandlerFsm {
public:
    virtual ~CTelCallHandlerFsm();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual int callType(int mode);

private:
    char m_4[12];
};

class CGTelCallHandler : public CTelCallHandlerFsm {
public:
    virtual ~CGTelCallHandler();

    void setNameResolver(const CHBString &name) __asm__("FUN_0840d408");
    void dialAbort() __asm__("FUN_0840db50");
    void setMailboxNumber(const CHBString &number) __asm__("FUN_0840dc74");
    void onMailboxNumber() __asm__("FUN_0840dd94");
    void deflectCall(const CHBString &number) __asm__("FUN_0840de34");
    void holdCall() __asm__("FUN_0840df40");
    void resumeCall() __asm__("FUN_0840dff8");
    void swapCalls() __asm__("FUN_0840e0b0");
    void joinCalls() __asm__("FUN_0840e168");
    void splitCall(int callId) __asm__("FUN_0840e220");
    void dialEmergencyNumber() __asm__("FUN_0840e318");
    void acceptHeldCall() __asm__("FUN_0840e4c8");
    void switchHandsFree(const int &mode) __asm__("FUN_0840e588");
    void switchMute(const int &mode) __asm__("FUN_0840e64c");
    void onHandsFreeMode() __asm__("FUN_0840e780");
    void onMuteStatus() __asm__("FUN_0840e810");

    void onSendDTMFResult(const int &result) __asm__("FUN_0840f438");
    void sendDTMF(const CHBString &tones) __asm__("FUN_0840f694");
    void hangupEmergencyCall() __asm__("FUN_0840f898");
    void acceptCall(const unsigned &mode) __asm__("FUN_0840f98c");
    int isResolveNeeded(unsigned callId) __asm__("FUN_0840fc9c");
    void updateCallLists() __asm__("FUN_0840fd90");
    void dump() __asm__("FUN_0840ef04");
    int addMultiPartyEvent(int event) __asm__("FUN_0840d52c");
    void normaliseNumber(CHBString &number) __asm__("FUN_0840e8b4");
    static int dumpInstance(unsigned instance) __asm__("FUN_0840f388");

private:
    CTelCallService *m_service;
    CTelDevice *m_device;
    CTelNameResolveClient *m_resolver;
    int *m_multiPartyState;
    CTelCallInfoList *m_callLists[5];
    CTelCallInfoList *m_establishingCalls;
    int m_38[2];
    CTelCallInfoList *m_activeCalls;
    int m_44[2];
    CTelValueList *m_onHoldDurations;
    CTelValueList *m_activeDurations;
    CTelTimeList m_54;
    CTelModeList m_modes;
    CTelTextList m_names;
    CTelTextList m_numbers;
    CTelPendingList m_94;
    int m_resolveOnce;
    CTelResolveStateList m_resolveStates;
    CTelCallInfoList m_resolvedCalls;
    int m_c8[7];
    int m_resolveInProgress;
    int m_resolvePending;
    CTelCallIdList m_ec;
    int m_fc;
    CTelCallIdList m_emergencyCalls;
    CTelCallIdList m_110;
    CTelCallIdList m_incomingCalls;
    CTelCallIdList m_130;
    CTelCallIdList m_140;
    CTelCallIdList m_150;
    CTelCallIdList m_160;
    CHBString m_emergencyNumber;
    CHBString m_mailboxNumber;
    unsigned m_maxDTMFLength;
    unsigned m_dtmfBlockSize;
    CHBString m_dtmfString;
    CTelCallInfo m_dtmfCall;
    unsigned char m_muteSource;
};

#endif
