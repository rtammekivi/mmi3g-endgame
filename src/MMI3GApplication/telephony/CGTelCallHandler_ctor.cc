/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CGTelCallHandler=0x09508f88 _ZN20CNameResolveReceiverC2Ev=0x08472ee0 _ZN14CTelCallStatesC1Ei=0x0840ee74 _ZN20CTelMultipartyStatesC1Ei=0x0840eea4 _ZN14CTelStringListC1Ei=0x0806c468 _ZN16CTelDurationListC1Ei=0x08069378 _ZN17CTelResolveStatesC1Ei=0x0840eed4 _ZN16CTelCallInfoListC1Ei=0x08f7e2c8 _ZN12CTelByteListC1Ev=0x08085636 _ZN12CTelByteListC1Ei=0x081b5dbc _ZN9CHBStringC1EPKc=0x08078040 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN16CGTelCallHandlerC1EP22CTelephoneFblockAccessP20CTelephonyStubAccess=0x08412d04 */
#include "CGTelCallHandler.h"

enum { CALLS = 8, CALL_HANDLERS = 4 };

extern const char *dialSeparators __asm__("d_09a37778");
extern CGTelCallHandler *callHandlers[CALL_HANDLERS] __asm__("d_09a3777c");

CGTelCallHandler::CGTelCallHandler(CTelephoneFblockAccess *phone, CTelephonyStubAccess *stub)
    : m_stub(stub), m_phone(phone), m_nameResolver(0), m_multipartyCallState(&stub->m_multipartyCall),
      m_establishingCalls(&stub->m_establishingCalls), m_dialingCalls(&stub->m_dialingCalls),
      m_ringingCalls(&stub->m_ringingCalls), m_activeCalls(&stub->m_activeCalls),
      m_onHoldCalls(&stub->m_onHoldCalls), m_disconnectingCalls(&stub->m_disconnectingCalls),
      m_activeDurations(&stub->m_activeDurations), m_onHoldDurations(&stub->m_onHoldDurations), m_callStates(CALLS),
      m_multipartyStates(CALLS), m_names(CALLS), m_numbers(CALLS), m_durations(CALLS), m_resolveStrategy(1),
      m_resolveStates(CALLS), m_callInfos(CALLS), m_resolveRunning(0), m_resolvePending(0), m_hangUpPending(0),
      m_multipartyCallIds(CALLS), m_dialingCallIds(CALLS), m_ringingCallIds(CALLS), m_activeCallIds(CALLS),
      m_onHoldCallIds(CALLS), m_disconnectingCallIds(CALLS), m_conferenceCallIds(CALLS), m_separators(dialSeparators),
      m_dialPending(0), m_dialAllowed(1), m_dialedCallId(0xff)
{
    int i;
    for (i = 0; i < CALL_HANDLERS && callHandlers[i]; i++)
        ;
    if (i < CALL_HANDLERS && !callHandlers[i])
        callHandlers[i] = this;
    for (i = 0; i < CALLS; i++) {
        m_resolveStates.append(0);
        m_callInfos.add(CTelCallInfo());
    }
    m_dialingResults = m_dialingCalls;
    m_ringingResults = m_ringingCalls;
    m_activeResults = m_activeCalls;
    m_onHoldResults = m_onHoldCalls;
    m_disconnectingResults = m_disconnectingCalls;
    *m_multipartyCallState = 0;
}
