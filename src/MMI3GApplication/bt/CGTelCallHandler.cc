/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoD1Ev=0x08f7dea8 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const CHBTraceInfo traceCallHandler __asm__("d_09cdb4c4");
extern const char fileNameCallHandler[] __asm__("s_095090ac");
extern const char msgUnregisterResolver[] __asm__("s_095090c4");
extern const char msgRegisterResolver[] __asm__("s_09509100");
extern const char msgDialAbort[] __asm__("s_0950916c");
extern const char msgDialAbortFailed[] __asm__("s_09509190");
extern const char msgSetMailbox[] __asm__("s_095091fc");
extern const char msgCallMailboxFailed[] __asm__("s_09509230");
extern const char msgMailboxUpdated[] __asm__("s_0950924c");
extern const char msgNoIncomingCall[] __asm__("s_09509290");
extern const char msgDeflecting[] __asm__("s_095092b0");
extern const char msgDeflectionFailed[] __asm__("s_095092e4");
extern const char msgCallHold[] __asm__("s_0950930c");
extern const char msgCallHoldFailed[] __asm__("s_09509338");
extern const char msgResumeCall[] __asm__("s_09509358");
extern const char msgResumeCallFailed[] __asm__("s_09509388");
extern const char msgSwap[] __asm__("s_095093ac");
extern const char msgSwapFailed[] __asm__("s_095093d8");
extern const char msgJoin[] __asm__("s_095093f8");
extern const char msgJoinFailed[] __asm__("s_09509424");
extern const char msgSplit[] __asm__("s_09509444");
extern const char msgSplitFailed[] __asm__("s_09509480");
extern const char msgDialEmergency[] __asm__("s_095094a0");
extern const char msgDialNumberFailed[] __asm__("s_095094e4");
extern const char msgAcceptHeldFailed[] __asm__("s_09509508");
extern const char msgHandsFreeOn[] __asm__("s_09509544");
extern const char msgHandsFreeOff[] __asm__("s_09509560");
extern const char msgUnhandledHandsFree[] __asm__("s_09509578");
extern const char msgMuteOn[] __asm__("s_09509594");
extern const char msgMuteOff[] __asm__("s_095095a4");
extern const char msgUnhandledMute[] __asm__("s_095095b4");
extern const char msgMuteFailed[] __asm__("s_095095cc");
extern const char msgHandsFreeMode[] __asm__("s_095095e8");
extern const char msgPrivateMode[] __asm__("s_095095f8");
extern const char msgMuteStatusOn[] __asm__("s_09509608");
extern const char msgMuteStatusOff[] __asm__("s_09509620");
extern const char msgSendDTMFNext[] __asm__("s_095099e0");
extern const char msgSendDTMFFailed[] __asm__("s_09509a30");
extern const char msgSendDTMFDone[] __asm__("s_09509a50");
extern const char msgDTMFCleared[] __asm__("s_09509a98");
extern const char msgDTMFAborted[] __asm__("s_09509af0");
extern const char msgDTMFFailed[] __asm__("s_09509b3c");
extern const char msgDTMFAppend[] __asm__("s_09509b64");
extern const char msgDTMFBuffered[] __asm__("s_09509bac");
extern const char msgDTMFNotPossible[] __asm__("s_09509bf8");
extern const char msgHangupEmergency[] __asm__("s_09509c48");
extern const char msgHangupFailed[] __asm__("s_09509c88");
extern const char msgNoEmergencyCall[] __asm__("s_09509cac");
extern const char msgAcceptCall[] __asm__("s_09509cdc");
extern const char msgAcceptCallStart[] __asm__("s_09509d18");
extern const char msgHangupActiveAccept[] __asm__("s_09509d54");
extern const char msgHangupActiveAcceptStart[] __asm__("s_09509d9c");
extern const char msgHoldActiveAccept[] __asm__("s_09509de4");
extern const char msgHoldActiveAcceptStart[] __asm__("s_09509e30");
extern const char msgHangupAllAccept[] __asm__("s_09509e70");
extern const char msgHangupAllAcceptStart[] __asm__("s_09509eb8");
extern const char msgUnknownAccept[] __asm__("s_09509f00");
extern const char msgInvalidIncomingCount[] __asm__("s_09509f28");
extern const char msgUnhandledCallList[] __asm__("s_09509f64");
extern const char msgMultiPartyState[] __asm__("s_09509f78");
extern const char msgInstanceNotAvailable[] __asm__("s_09509988");
extern const char msgInstance[] __asm__("s_095099a4");
extern const char msgInstanceOutOfRange[] __asm__("s_095099b8");
extern const char textNot[] __asm__("s_095096a8");
extern const char textEmpty[] __asm__("s_095096a4");
extern const char textYes[] __asm__("s_09509894");
extern const char textNo[] __asm__("s_09509898");
extern const char msgDumpInstance[] __asm__("s_09509644");
extern const char msgDumpLine[] __asm__("s_09509674");
extern const char msgDumpResolver[] __asm__("s_095096b0");
extern const char msgDumpMultiParty[] __asm__("s_095096d4");
extern const char msgDumpEstablishing[] __asm__("s_095096f0");
extern const char msgDumpCall[] __asm__("s_09509714");
extern const char msgDumpDialling[] __asm__("s_09509730");
extern const char msgDumpRinging[] __asm__("s_09509754");
extern const char msgDumpActive[] __asm__("s_09509778");
extern const char msgDumpOnHold[] __asm__("s_0950979c");
extern const char msgDumpDisconnecting[] __asm__("s_095097c0");
extern const char msgDumpDuration[] __asm__("s_095097e4");
extern const char msgDumpCallDuration[] __asm__("s_095097ec");
extern const char msgDumpResolved[] __asm__("s_0950980c");
extern const char textNotResolved[] __asm__("s_09509824");
extern const char textResolveInProgress[] __asm__("s_09509834");
extern const char textResolved[] __asm__("s_0950984c");
extern const char textUnknownState[] __asm__("s_09509858");
extern const char msgDumpCallState[] __asm__("s_09509868");
extern const char msgDumpResolveInProgress[] __asm__("s_0950989c");
extern const char msgDumpResolvePending[] __asm__("s_095098b8");
extern const char msgDumpEmergencyNumber[] __asm__("s_095098d4");
extern const char msgDumpMailboxNumber[] __asm__("s_095098f4");
extern const char msgDumpMaxDTMF[] __asm__("s_09509914");
extern const char msgDumpDTMFBlock[] __asm__("s_09509930");
extern const char msgDumpDTMFInProgress[] __asm__("s_0950994c");
extern const char msgDumpDTMFString[] __asm__("s_09509968");
extern const unsigned char unknownCallId __asm__("d_099366fc");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CHBString &eraseText(CHBString &text, CHBStringIterator &from, unsigned count) __asm__("FUN_08078860");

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
};

struct CTelCallInfo {
    CTelCallInfo();
    ~CTelCallInfo();
    CTelCallInfo &operator=(const CTelCallInfo &other) __asm__("FUN_08f7df60");
    int operator!=(const CTelCallInfo &other) const __asm__("FUN_08f7e020");
    void clear() __asm__("FUN_08f7e088");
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
    int count() const { return m_count; }
    unsigned char &operator[](int index) __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_4[3];
};

class CTelTextList {
public:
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
    int &operator[](int index) __asm__("FUN_0840fd5c");

private:
    int m_0[4];
};

class CTelResolveStateList {
public:
    int &operator[](int index) __asm__("FUN_084095a8");

private:
    int m_0[4];
};

CHBString multiPartyStateText(int state) __asm__("FUN_08f7dab4");

class CTelNameResolver {
public:
    static CTelNameResolver *find(const char *name) __asm__("FUN_08472838");
    void registerClient(unsigned id, void *client) __asm__("FUN_084728ac");
    void unregisterClient(void *client) __asm__("FUN_084728c0");
    void release() __asm__("FUN_08472864");
};

class CTelephonyService {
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
};

class CGTelCallHandler {
public:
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
    static int dumpInstance(unsigned instance) __asm__("FUN_0840f388");

private:
    char m_0[16];
    CTelephonyService *m_service;
    CTelDevice *m_device;
    CTelNameResolver *m_resolver;
    int *m_multiPartyState;
    CTelCallInfoList *m_callLists[5];
    CTelCallInfoList *m_establishingCalls;
    int m_38[2];
    CTelCallInfoList *m_activeCalls;
    int m_44[2];
    CTelValueList *m_onHoldDurations;
    CTelValueList *m_activeDurations;
    int m_54[4];
    CTelModeList m_modes;
    CTelTextList m_names;
    CTelTextList m_numbers;
    int m_94[4];
    int m_resolveOnce;
    CTelResolveStateList m_resolveStates;
    CTelCallInfoList m_resolvedCalls;
    int m_c8[7];
    int m_resolveInProgress;
    int m_resolvePending;
    int m_ec[5];
    CTelCallIdList m_emergencyCalls;
    CTelCallIdList m_110;
    CTelCallIdList m_incomingCalls;
    int m_130[16];
    CHBString m_emergencyNumber;
    CHBString m_mailboxNumber;
    unsigned m_maxDTMFLength;
    unsigned m_dtmfBlockSize;
    CHBString m_dtmfString;
    CTelCallInfo m_dtmfCall;
    unsigned char m_muteSource;
};

void CGTelCallHandler::setNameResolver(const CHBString &name)
{
    CHBTrace trace(&traceCallHandler);
    if (m_resolver) {
        trace.info(msgUnregisterResolver);
        m_resolver->unregisterClient(this);
        m_resolver->release();
    }
    if (name.length()) {
        trace.info(msgRegisterResolver, name.c_str());
        m_resolver = CTelNameResolver::find(name.c_str());
        m_resolver->registerClient(0xc0000000, this);
    }
}

void CGTelCallHandler::dialAbort()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgDialAbort);
    int ok = 1;
    ok = ok && m_device->getDialNumber()->requestAbort();
    if (ok)
        ok = m_device->getDialNumber()->send();
    if (!ok) {
        trace.error(msgDialAbortFailed);
        m_service->sendError(31);
    }
}

void CGTelCallHandler::setMailboxNumber(const CHBString &number)
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgSetMailbox, number.c_str());
    m_mailboxNumber = number;
    m_service->onMailboxNumber(m_mailboxNumber);
    int ok = 1;
    ok = ok && m_device->getVoiceMailbox()->setNumber(number);
    ok = ok && m_device->getVoiceMailbox()->requestSet();
    if (ok)
        ok = m_device->getVoiceMailbox()->send();
    if (!ok) {
        trace.error(msgCallMailboxFailed);
    }
}

void CGTelCallHandler::onMailboxNumber()
{
    CHBTrace trace(&traceCallHandler);
    m_mailboxNumber = m_device->getVoiceMailbox()->m_number.getText();
    trace.info(msgMailboxUpdated, m_mailboxNumber.c_str());
    m_service->onMailboxNumber(m_mailboxNumber);
}

void CGTelCallHandler::deflectCall(const CHBString &number)
{
    CHBTrace trace(&traceCallHandler);
    if (m_incomingCalls.count() == 0)
        trace.error(msgNoIncomingCall);
    trace.info(msgDeflecting, number.c_str());
    int ok = 1;
    ok = ok && m_device->getCallDeflection()->setNumber(number);
    ok = ok && m_device->getCallDeflection()->requestStart();
    if (ok)
        ok = m_device->getCallDeflection()->send();
    if (!ok) {
        trace.error(msgDeflectionFailed);
        m_service->sendError(28);
    }
}

void CGTelCallHandler::holdCall()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgCallHold);
    int ok = 1;
    ok = ok && m_device->getCallHold()->requestStart();
    if (ok)
        ok = m_device->getCallHold()->send();
    if (!ok) {
        trace.error(msgCallHoldFailed);
        m_service->sendError(11);
    }
}

void CGTelCallHandler::resumeCall()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgResumeCall);
    int ok = 1;
    ok = ok && m_device->getResumeCall()->requestStart();
    if (ok)
        ok = m_device->getResumeCall()->send();
    if (!ok) {
        trace.error(msgResumeCallFailed);
        m_service->sendError(12);
    }
}

void CGTelCallHandler::swapCalls()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgSwap);
    int ok = 1;
    ok = ok && m_device->getSwap()->requestStart();
    if (ok)
        ok = m_device->getSwap()->send();
    if (!ok) {
        trace.error(msgSwapFailed);
        m_service->sendError(13);
    }
}

void CGTelCallHandler::joinCalls()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgJoin);
    int ok = 1;
    ok = ok && m_device->getJoin()->requestStart();
    if (ok)
        ok = m_device->getJoin()->send();
    if (!ok) {
        trace.error(msgJoinFailed);
        m_service->sendError(14);
    }
}

void CGTelCallHandler::splitCall(int callId)
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgSplit, callId);
    int ok = 1;
    ok = ok && m_device->getSplit()->setCallId(callId);
    ok = ok && m_device->getSplit()->requestStart();
    if (ok)
        ok = m_device->getSplit()->send();
    if (!ok) {
        trace.error(msgSplitFailed);
        m_service->sendError(15);
    }
}

void CGTelCallHandler::dialEmergencyNumber()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgDialEmergency, m_emergencyNumber.c_str());
    int ok = 1;
    ok = ok && m_device->getDialNumber()->setNumber(m_emergencyNumber);
    ok = ok && m_device->getDialNumber()->requestStart();
    if (ok)
        ok = m_device->getDialNumber()->send();
    if (!ok) {
        trace.error(msgDialNumberFailed);
        m_service->sendError(2);
    }
}

void CGTelCallHandler::acceptHeldCall()
{
    CHBTrace trace(&traceCallHandler);
    int ok = 1;
    ok = ok && m_device->getAcceptHeld()->requestStart();
    if (ok)
        ok = m_device->getAcceptHeld()->send();
    if (!ok) {
        trace.error(msgAcceptHeldFailed);
        m_service->sendError(30);
    }
}

void CGTelCallHandler::switchHandsFree(const int &mode)
{
    CHBTrace trace(&traceCallHandler);
    switch (mode) {
    case 0:
        trace.info(msgHandsFreeOn);
        m_device->getHandsFree()->setOn(1);
        m_device->getHandsFree()->send();
        break;
    case 1:
        trace.info(msgHandsFreeOff);
        m_device->getHandsFree()->setOn(0);
        m_device->getHandsFree()->send();
        break;
    default:
        hbErrorMsg(2983, fileNameCallHandler, msgUnhandledHandsFree);
        break;
    }
}

void CGTelCallHandler::switchMute(const int &mode)
{
    CHBTrace trace(&traceCallHandler);
    int ok = 1;
    switch (mode) {
    case 1:
        trace.info(msgMuteOn);
        ok = ok && m_device->getMuting()->setMute(1);
        break;
    case 0:
        trace.info(msgMuteOff);
        ok = ok && m_device->getMuting()->setMute(0);
        break;
    default:
        hbErrorMsg(3004, fileNameCallHandler, msgUnhandledMute);
        break;
    }
    ok = ok && m_device->getMuting()->setSource(m_muteSource);
    ok = ok && m_device->getMuting()->requestSet();
    ok = ok && m_device->getMuting()->send();
    if (!ok)
        trace.error(msgMuteFailed);
}

void CGTelCallHandler::onHandsFreeMode()
{
    CHBTrace trace(&traceCallHandler);
    if (m_device->getHandsFree()->m_on.getValue()) {
        trace.info(msgHandsFreeMode);
        m_service->onHandsFreeMode(0);
    } else {
        trace.info(msgPrivateMode);
        m_service->onHandsFreeMode(1);
    }
}

void CGTelCallHandler::onMuteStatus()
{
    CHBTrace trace(&traceCallHandler);
    if (m_device->getMuting()->m_mute.getValue()) {
        trace.info(msgMuteStatusOn);
        m_service->onMuteStatus(1);
    } else {
        trace.info(msgMuteStatusOff);
        m_service->onMuteStatus(0);
    }
}

void CGTelCallHandler::onSendDTMFResult(const int &result)
{
    CHBTrace trace(&traceCallHandler);
    int index = m_activeCalls->find(m_dtmfCall.m_number);
    if (index != -1) {
        if (m_dtmfCall.getCallId() != (*m_activeCalls)[index].getCallId())
            index = -1;
    }
    if (result == 0 && m_dtmfString.length() != 0 && index != -1) {
        unsigned size = m_dtmfBlockSize;
        if ((unsigned)m_dtmfString.length() < size)
            size = m_dtmfString.length();
        trace.info(msgSendDTMFNext, size, m_dtmfString.left(size).c_str());
        int ok = 1;
        ok = ok && m_device->getSendDTMF()->setTones(m_dtmfString.left(size));
        ok = ok && m_device->getSendDTMF()->requestStart();
        if (ok)
            ok = m_device->getSendDTMF()->send();
        if (ok) {
            CHBStringIterator from = m_dtmfString.begin();
            eraseText(m_dtmfString, from, size);
        } else {
            trace.error(msgSendDTMFFailed);
            m_dtmfString.truncate(0);
            m_dtmfCall.clear();
            m_service->onDTMFActive(0);
            m_service->sendError(0x80000003);
        }
    } else {
        if (result == 0) {
            trace.info(msgSendDTMFDone);
        } else if (m_dtmfString.length() != 0) {
            trace.warning(msgDTMFCleared, m_dtmfString.length());
        } else if (index == -1) {
            trace.warning(msgDTMFAborted, m_dtmfCall.m_number.c_str());
        } else {
            trace.warning(msgDTMFFailed);
        }
        m_dtmfString.truncate(0);
        m_dtmfCall.clear();
        m_service->onDTMFActive(0);
        m_service->onDTMFResult(result);
    }
}

void CGTelCallHandler::sendDTMF(const CHBString &tones)
{
    CHBTrace trace(&traceCallHandler);
    if (m_dtmfString.length() != 0) {
        trace.info(msgDTMFAppend, m_dtmfString.length(), tones.c_str());
        m_dtmfString += tones;
    } else if (tones.length() != 0 && (m_maxDTMFLength == 0 || m_maxDTMFLength > (unsigned)tones.length()) && m_activeCalls->count() > 0) {
        m_dtmfString = tones;
        unsigned size = m_dtmfBlockSize;
        if ((unsigned)m_dtmfString.length() < size)
            size = m_dtmfString.length();
        trace.info(msgDTMFBuffered, m_dtmfString.c_str(), size, m_dtmfString.left(size).c_str());
        int ok = 1;
        ok = ok && m_device->getSendDTMF()->setTones(m_dtmfString.left(size));
        ok = ok && m_device->getSendDTMF()->requestStart();
        if (ok)
            ok = m_device->getSendDTMF()->send();
        if (ok) {
            m_service->onDTMFActive(1);
            m_dtmfCall = (*m_activeCalls)[0];
            CHBStringIterator from = m_dtmfString.begin();
            eraseText(m_dtmfString, from, size);
        } else {
            trace.error(msgSendDTMFFailed);
            m_service->sendError(0x80000003);
            m_dtmfString.truncate(0);
        }
    } else {
        trace.error(msgDTMFNotPossible, tones.c_str(), m_maxDTMFLength);
        m_service->sendError(0x80000003);
    }
}

void CGTelCallHandler::hangupEmergencyCall()
{
    CHBTrace trace(&traceCallHandler);
    if (m_emergencyCalls.count() > 0) {
        trace.info(msgHangupEmergency, m_emergencyCalls[0]);
        unsigned char callId = m_emergencyCalls[0];
        int ok = 1;
        ok = ok && m_device->getHangupCall()->setCallId(callId);
        ok = ok && m_device->getHangupCall()->requestStart();
        if (ok)
            ok = m_device->getHangupCall()->send();
        if (!ok) {
            trace.error(msgHangupFailed);
            m_service->sendError(10);
        }
    } else {
        trace.error(msgNoEmergencyCall);
    }
}

void CGTelCallHandler::acceptCall(const unsigned &mode)
{
    CHBTrace trace(&traceCallHandler);
    if (m_incomingCalls.count() == 1) {
        switch (mode) {
        case 0: {
            unsigned char callId = m_incomingCalls[0];
            const char *name = m_names[m_incomingCalls[0]].c_str();
            const char *number = m_numbers[m_incomingCalls[0]].c_str();
            trace.info(msgAcceptCall, callId, name, number);
            trace.info(msgAcceptCallStart, m_incomingCalls[0]);
            unsigned char acceptId = m_incomingCalls[0];
            m_device->getAcceptCall()->setCallId(acceptId);
            m_device->getAcceptCall()->requestStart();
            m_device->getAcceptCall()->send();
            break;
        }
        case 1: {
            unsigned char callId = m_incomingCalls[0];
            const char *name = m_names[m_incomingCalls[0]].c_str();
            const char *number = m_numbers[m_incomingCalls[0]].c_str();
            trace.info(msgHangupActiveAccept, callId, name, number);
            trace.info(msgHangupActiveAcceptStart);
            m_device->getAcceptWaiting()->requestStart();
            m_device->getAcceptWaiting()->send();
            break;
        }
        case 2: {
            unsigned char callId = m_incomingCalls[0];
            const char *name = m_names[m_incomingCalls[0]].c_str();
            const char *number = m_numbers[m_incomingCalls[0]].c_str();
            trace.info(msgHoldActiveAccept, callId, name, number);
            trace.info(msgHoldActiveAcceptStart);
            m_device->getHoldAcceptWaiting()->requestStart();
            m_device->getHoldAcceptWaiting()->send();
            break;
        }
        case 3: {
            unsigned char callId = m_incomingCalls[0];
            const char *name = m_names[m_incomingCalls[0]].c_str();
            const char *number = m_numbers[m_incomingCalls[0]].c_str();
            trace.info(msgHangupAllAccept, callId, name, number);
            trace.info(msgHangupAllAcceptStart);
            m_device->getReleaseAllAcceptWaiting()->requestStart();
            m_device->getReleaseAllAcceptWaiting()->send();
            break;
        }
        default:
            hbErrorMsg(2437, fileNameCallHandler, msgUnknownAccept);
            m_service->onAcceptCallFailed(6);
            break;
        }
    } else {
        trace.error(msgInvalidIncomingCount, m_incomingCalls.count());
        m_service->onAcceptCallFailed(6);
    }
}

int CGTelCallHandler::isResolveNeeded(unsigned callId)
{
    int unresolved = 0;
    if (m_numbers[callId].length() != 0 && (m_resolveStates[callId] == 0 || m_resolveOnce == 0))
        unresolved = 1;
    int needed = unresolved;
    if (unresolved) {
        int count = m_establishingCalls->count();
        if (count > 0) {
            int i = 0;
            do {
                if (unknownCallId == (*m_establishingCalls)[i].m_callId || (*m_establishingCalls)[i].m_callId == callId) {
                    needed = 0;
                    break;
                }
                i++;
            } while (i < count);
        }
    }
    return needed;
}

extern CGTelCallHandler *callHandlers[4] __asm__("d_09a3777c");

int CGTelCallHandler::dumpInstance(unsigned instance)
{
    CHBTrace trace(&traceCallHandler);
    if (instance < 4) {
        if (callHandlers[instance]) {
            callHandlers[instance]->dump();
        } else {
            trace.warning(msgInstanceNotAvailable, instance);
            for (int i = 0; i < 4; i++)
                trace.info(msgInstance, i, !callHandlers[i] ? textNot : textEmpty);
        }
    } else {
        trace.warning(msgInstanceOutOfRange, 4);
    }
    return 0;
}
