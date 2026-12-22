/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV16CGTelCallHandler=0x09508f88 _ZN16CGTelCallHandlerD1Ev=0x0840ebd4 _ZN16CGTelCallHandlerD0Ev=0x0840ea7c _ZN16CGTelCallHandlerD2Ev=0x0840ed24 _ZN18CTelCallHandlerFsmD2Ev=0x08472f04 _ZdlPv=0x0807e414 _ZN14CTelCallIdListD1Ev=0x0808588c _ZN16CTelCallInfoListD1Ev=0x08f7e2a8 _ZN20CTelResolveStateListD1Ev=0x0840ea54 _ZN15CTelPendingListD1Ev=0x0804d504 _ZN12CTelTextListD1Ev=0x0804d4b0 _ZN12CTelModeListD1Ev=0x0840ea2c _ZN12CTelTimeListD1Ev=0x0840ea04 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoD1Ev=0x08f7dea8 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CGTelCallHandler.h"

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
extern const char textPlus[] __asm__("d_09509638");
extern const char textPause[] __asm__("d_0950963c");
extern const char textWait[] __asm__("d_09509640");

CHBString &eraseText(CHBString &text, CHBStringIterator &from, unsigned count) __asm__("FUN_08078860");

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
        m_resolver = CTelNameResolveClient::find(name.c_str());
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

CGTelCallHandler::~CGTelCallHandler()
{
    int count = 4;
    for (int i = 0; i < count; i++) {
        if (callHandlers[i] == this) {
            callHandlers[i] = 0;
            break;
        }
    }
    if (m_resolver)
        m_resolver->release();
    m_resolver = 0;
}

int CGTelCallHandler::addMultiPartyEvent(int event)
{
    int accepted = 1;
    switch (*m_multiPartyState) {
    case 0:
        switch (event) {
        case 0:
            break;
        case 1:
            *m_multiPartyState = 1;
            break;
        case 2:
            *m_multiPartyState = 2;
            break;
        case 3:
            *m_multiPartyState = 3;
            break;
        case 4:
            *m_multiPartyState = 4;
            break;
        case 5:
            *m_multiPartyState = 5;
            break;
        default:
            accepted = 0;
        }
        break;
    case 1:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 6;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 7;
            break;
        default:
            accepted = 0;
        }
        break;
    case 2:
        switch (event) {
        case 0:
            break;
        case 1:
            *m_multiPartyState = 6;
            break;
        case 2:
            *m_multiPartyState = 14;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            *m_multiPartyState = 13;
            break;
        case 5:
            *m_multiPartyState = 8;
            break;
        default:
            accepted = 0;
        }
        break;
    case 3:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 9;
            break;
        default:
            accepted = 0;
        }
        break;
    case 4:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 13;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 12;
            break;
        default:
            accepted = 0;
        }
        break;
    case 5:
        switch (event) {
        case 0:
            break;
        case 1:
            *m_multiPartyState = 7;
            break;
        case 2:
            *m_multiPartyState = 8;
            break;
        case 3:
            *m_multiPartyState = 9;
            break;
        case 4:
            *m_multiPartyState = 12;
            break;
        case 5:
            *m_multiPartyState = 20;
            break;
        default:
            accepted = 0;
        }
        break;
    case 6:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 15;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 10;
            break;
        default:
            accepted = 0;
        }
        break;
    case 7:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 10;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 21;
            break;
        default:
            accepted = 0;
        }
        break;
    case 8:
        switch (event) {
        case 0:
            break;
        case 1:
            *m_multiPartyState = 10;
            break;
        case 2:
            *m_multiPartyState = 17;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            *m_multiPartyState = 11;
            break;
        case 5:
            *m_multiPartyState = 22;
            break;
        default:
            accepted = 0;
        }
        break;
    case 9:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 23;
            break;
        default:
            accepted = 0;
        }
        break;
    case 10:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 18;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 24;
            break;
        default:
            accepted = 0;
        }
        break;
    case 11:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 19;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 25;
            break;
        default:
            accepted = 0;
        }
        break;
    case 12:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 11;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 26;
            break;
        default:
            accepted = 0;
        }
        break;
    case 13:
        switch (event) {
        case 0:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 16;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 11;
            break;
        default:
            accepted = 0;
        }
        break;
    case 14:
        switch (event) {
        case 0:
        case 2:
            break;
        case 1:
            *m_multiPartyState = 15;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            *m_multiPartyState = 16;
            break;
        case 5:
            *m_multiPartyState = 17;
            break;
        default:
            accepted = 0;
        }
        break;
    case 15:
        switch (event) {
        case 0:
        case 2:
            break;
        case 1:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 18;
            break;
        default:
            accepted = 0;
        }
        break;
    case 16:
        switch (event) {
        case 0:
        case 2:
            break;
        case 1:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            *m_multiPartyState = 19;
            break;
        default:
            accepted = 0;
        }
        break;
    case 17:
        switch (event) {
        case 0:
        case 2:
            break;
        case 1:
            *m_multiPartyState = 18;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            *m_multiPartyState = 19;
            break;
        case 5:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 18:
        switch (event) {
        case 0:
        case 2:
            break;
        case 1:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 19:
        switch (event) {
        case 0:
        case 2:
            break;
        case 1:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        case 5:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 20:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            *m_multiPartyState = 21;
            break;
        case 2:
            *m_multiPartyState = 22;
            break;
        case 3:
            *m_multiPartyState = 23;
            break;
        case 4:
            *m_multiPartyState = 26;
            break;
        default:
            accepted = 0;
        }
        break;
    case 21:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 24;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 22:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            *m_multiPartyState = 24;
            break;
        case 2:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            *m_multiPartyState = 25;
            break;
        default:
            accepted = 0;
        }
        break;
    case 23:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 26:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            *m_multiPartyState = 25;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 24:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    case 25:
        switch (event) {
        case 0:
        case 5:
            break;
        case 1:
            accepted = 0;
            break;
        case 2:
            accepted = 0;
            break;
        case 3:
            accepted = 0;
            break;
        case 4:
            accepted = 0;
            break;
        default:
            accepted = 0;
        }
        break;
    default:
        accepted = 0;
        break;
    }
    return accepted;
}

void CGTelCallHandler::normaliseNumber(CHBString &number)
{
    CHBStringIterator found;
    number = number.trim();
    CHBStringIterator begin = number.begin();
    CHBStringIterator end = number.end();
    CHBStringIterator second = begin + 1;
    if ((unsigned)number.length() <= 1)
        return;
    found = number.find(textPlus, second);
    if (found == end) {
        found = number.find(textPause, second);
        if (found == end)
            found = number.find(textWait, second);
    }
    if (found != end)
        number = number.left(found);
}

void CGTelCallHandler::updateCallLists()
{
    CHBTrace trace(&traceCallHandler);
    int changed = 0;
    int listChanged;
    for (int list = 0; list < 5; list++) {
        CTelCallInfoList *calls = m_callLists[list];
        if (calls == 0) {
            hbAssertFailed(522, fileNameCallHandler);
        } else {
            listChanged = 0;
            int count = calls->count();
            for (int i = 0; i < count; i++) {
                int state = m_resolveStates[(*calls)[i].m_callId];
                if (state == 0) {
                    CTelCallInfo info;
                    info.setCallId((*calls)[i].m_callId);
                    info.setNumber(m_numbers[(*calls)[i].m_callId]);
                    info.setName(m_names[(*calls)[i].m_callId]);
                    info.setMode(unknownCallMode);
                    info.setResolved(state);
                    const int &mode = m_modes[(*calls)[i].m_callId];
                    info.setType(callType(mode));
                    if (info != (*calls)[i]) {
                        listChanged = 1;
                        (*calls)[i] = info;
                    }
                } else if (m_resolvedCalls[(*calls)[i].m_callId] != (*calls)[i]) {
                    listChanged = 1;
                    (*calls)[i] = m_resolvedCalls[(*calls)[i].m_callId];
                }
            }
            if (listChanged) {
                changed = 1;
                switch (list) {
                case 0:
                    m_service->notifyAttribute(0xc000000b);
                    break;
                case 1:
                    m_service->notifyAttribute(0xc000000a);
                    break;
                case 2:
                    m_service->notifyAttribute(0xc000000c);
                    break;
                case 3:
                    m_service->notifyAttribute(0xc000000d);
                    break;
                case 4:
                    m_service->notifyAttribute(0xc000000e);
                    break;
                default:
                    hbErrorMsg(589, fileNameCallHandler, msgUnhandledCallList);
                    break;
                }
            }
        }
    }
    if (changed) {
        trace.info(msgMultiPartyState, multiPartyStateText(*m_multiPartyState).c_str());
        m_service->notifyAttribute(0xc0000004);
    }
}

void CGTelCallHandler::dump()
{
    CHBTrace trace(&traceCallHandler);
    trace.info(msgDumpInstance, m_device->instanceId());
    trace.info(msgDumpLine);
    trace.info(msgDumpResolver, m_resolver ? textEmpty : textNot);
    trace.info(msgDumpMultiParty, multiPartyStateText(*m_multiPartyState).c_str());
    trace.info(msgDumpEstablishing, m_establishingCalls->count());
    int count = m_establishingCalls->count();
    for (int i = 0; i < count; i++)
        trace.info(msgDumpCall, (*m_establishingCalls)[i].m_callId, (*m_establishingCalls)[i].m_number.c_str(), (*m_establishingCalls)[i].m_name.c_str(), (*m_establishingCalls)[i].m_mode);
    int listCount = 5;
    for (int list = 0; list < listCount; list++) {
        CTelCallInfoList *calls = m_callLists[list];
        if (calls) {
            switch (list) {
            case 0:
                trace.info(msgDumpDialling, calls->count());
                break;
            case 1:
                trace.info(msgDumpRinging, calls->count());
                break;
            case 2:
                trace.info(msgDumpActive, calls->count());
                break;
            case 3:
                trace.info(msgDumpOnHold, calls->count());
                break;
            case 4:
                trace.info(msgDumpDisconnecting, calls->count());
                break;
            }
            int count = calls->count();
            CHBString duration;
            for (int i = 0; i < count; i++) {
                duration.truncate(0);
                switch (list) {
                case 2:
                    if (m_activeDurations->count() > (*calls)[i].m_callId)
                        duration.format(msgDumpDuration, (*m_activeDurations)[(*calls)[i].m_callId]);
                    break;
                case 3:
                    if (m_onHoldDurations->count() > (*calls)[i].m_callId)
                        duration.format(msgDumpDuration, (*m_onHoldDurations)[(*calls)[i].m_callId]);
                    break;
                }
                trace.info(msgDumpCallDuration, (*calls)[i].m_callId, (*calls)[i].m_number.c_str(), (*calls)[i].m_name.c_str(), (*calls)[i].m_mode, duration.c_str());
            }
        }
    }
    trace.info(msgDumpResolved);
    int resolvedCount = m_resolvedCalls.count();
    for (int i = 0; i < resolvedCount; i++) {
        CHBString state;
        switch (m_resolveStates[i]) {
        case 0:
            state = textNotResolved;
            break;
        case 1:
            state = textResolveInProgress;
            break;
        case 2:
            state = textResolved;
            break;
        default:
            state = textUnknownState;
            break;
        }
        trace.info(msgDumpCallState, m_resolvedCalls[i].m_callId, m_resolvedCalls[i].m_number.c_str(), m_resolvedCalls[i].m_name.c_str(), m_resolvedCalls[i].m_mode, state.c_str());
    }
    trace.info(msgDumpResolveInProgress, m_resolveInProgress ? textYes : textNo);
    trace.info(msgDumpResolvePending, m_resolvePending ? textYes : textNo);
    trace.info(msgDumpEmergencyNumber, m_emergencyNumber.c_str());
    trace.info(msgDumpMailboxNumber, m_mailboxNumber.c_str());
    trace.info(msgDumpMaxDTMF, m_maxDTMFLength);
    trace.info(msgDumpDTMFBlock, m_dtmfBlockSize);
    trace.info(msgDumpDTMFInProgress, m_service->isSendDTMFInProgress() ? textYes : textNo);
    trace.info(msgDumpDTMFString, m_dtmfString.c_str());
}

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
