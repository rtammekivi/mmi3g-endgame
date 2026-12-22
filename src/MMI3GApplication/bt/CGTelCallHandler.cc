/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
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
    virtual void vf30();
    virtual void onMailboxNumber(const CHBString &number);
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

private:
    char m_0[16];
    CTelephonyService *m_service;
    CTelDevice *m_device;
    CTelNameResolver *m_resolver;
    char m_1c[288 - 28];
    int m_incomingCalls;
    char m_124[368 - 292];
    CHBString m_emergencyNumber;
    CHBString m_mailboxNumber;
    char m_178[416 - 376];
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
    if (m_incomingCalls == 0)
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
