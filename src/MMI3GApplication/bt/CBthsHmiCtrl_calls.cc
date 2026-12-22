/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SCallListC1ERKS_=0x08732e9c _ZN9SCallListD1Ev=0x08732260 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN15SEntryIndexListC1ERKS_=0x0806c508 _ZN15SEntryIndexListD1Ev=0x0804d4b0 _ZN15SPhoneBookEntryC1ERKS_=0x0882e050 _ZN15SPhoneBookEntryD1Ev=0x0882c538 */
#include "CBthsHmiCtrlClass.h"

extern const char msgIntermediate[] __asm__("s_0965be8c");
extern const char msgUnexpectedResponse[] __asm__("s_0965bf60");
extern const char msgUnexpectedCode[] __asm__("s_0965c228");
extern const char msgUnexpectedEvent[] __asm__("s_0965c25c");
extern const char emptyText[] __asm__("d_09659cb8");

int CBthsHmiCtrl::onPbkRemoveEntries(SEntryIndexList &indices, int userData)
{
    if (m_request.m_userData)
        return 0;
    m_request.m_userData = userData;
    return m_phoneBook.removeEntries(indices);
}

int CBthsHmiCtrl::onPbkWriteEntry(const SPhoneBookEntry &entry, int userData)
{
    if (m_request.m_userData)
        return 0;
    m_request.m_userData = userData;
    return m_phoneBook.writeEntry(entry);
}

int CBthsHmiCtrl::onPbkInsertEntry(const SPhoneBookEntry &entry, int userData)
{
    if (m_request.m_userData)
        return 0;
    m_request.m_userData = userData;
    return m_phoneBook.insertEntry(entry);
}

extern const CHBTraceInfo traceOnGetCallList __asm__("d_09cfce0c");
extern const char msgOnGetCallList[] __asm__("s_0965ce28");
extern const char msgGetCallListResponded[] __asm__("s_0965ce4c");

int CBthsHmiCtrl::onGetCallList(int userData)
{
    CHBTrace trace(&traceOnGetCallList);
    trace.info(msgOnGetCallList, m_access.bthsId());
    SApiCall *calls;
    unsigned count = 0;
    calls = 0;
    int result;
    if (m_stub.data().callListState() != 2)
        result = 5;
    else if (convertCalls(m_stub.data().calls(), calls, count))
        result = 1;
    else
        result = 5;
    if (m_access.api())
        m_access.api()->respGetCallList(calls, count, result, userData);
    delete[] calls;
    trace.info(msgGetCallListResponded);
    return 1;
}

extern const CHBTraceInfo traceOnCallListUpdate __asm__("d_09cfcd4c");
extern const char msgOnCallListUpdate[] __asm__("s_0965cd64");
extern const char msgCallListUpdated[] __asm__("s_0965cd8c");
extern const char msgActiveCall[] __asm__("s_0965cdc0");
extern const char msgActiveCallEnded[] __asm__("s_0965cdf4");

void CBthsHmiCtrl::onCallListUpdate(const SCallList &calls, const int &state)
{
    CHBTrace trace(&traceOnCallListUpdate);
    trace.info(msgOnCallListUpdate, m_access.bthsId());
    if (state == 2) {
        SApiCall *apiCalls = 0;
        unsigned count = 0;
        if (convertCalls(calls, apiCalls, count)) {
            if (m_access.api())
                m_access.api()->eventCallList(apiCalls, count);
            trace.info(msgCallListUpdated, m_access.bthsId());
        }
        m_request.m_durationUpdates = 0;
        CBthsPhoneState &phoneState = m_phoneState;
        int active = calls.count() > 0;
        if (phoneState.m_callActive != active) {
            phoneState.m_callActive = active;
            if (active) {
                trace.warning(msgActiveCall);
            } else {
                trace.warning(msgActiveCallEnded);
                releaseCalls(phoneState.m_callActive ^ 1);
            }
        }
    }
}

extern const CHBTraceInfo traceOnCallDurationListUpdate __asm__("d_09cfcd1c");
extern const char msgOnCallDurationListUpdate[] __asm__("s_0965cce8");
extern const char msgUpdateCallList[] __asm__("s_0965cd24");

void CBthsHmiCtrl::onCallDurationListUpdate(const SDurationList &durations, const int &state)
{
    CHBTrace trace(&traceOnCallDurationListUpdate);
    trace.info(msgOnCallDurationListUpdate, m_access.bthsId(), m_request.m_durationUpdates);
    if (state == 2 && durations.count() > 0) {
        unsigned char rest = m_request.m_durationUpdates % 60;
        if (rest == 0) {
            trace.info(msgUpdateCallList, m_access.bthsId());
            SApiCall *apiCalls = 0;
            unsigned count = 0;
            int callState = m_stub.data().callListState();
            SCallList calls(m_stub.data().calls());
            if (callState == 2 && convertCalls(calls, apiCalls, count) && addDurations(durations, apiCalls, count)) {
                if (m_access.api())
                    m_access.api()->eventCallList(apiCalls, count);
            }
        }
    }
    if (durations.count() == 0)
        m_request.m_durationUpdates = 0;
    else
        m_request.m_durationUpdates++;
}

extern const CHBTraceInfo traceAddDurations __asm__("d_09cfcbc0");
extern const unsigned char multiPartyId __asm__("d_096f886c");

int CBthsHmiCtrl::addDurations(const SDurationList &durations, SApiCall *&calls, unsigned &count)
{
    CHBTrace trace(&traceAddDurations);
    int conferenceDuration = 0;
    int active = 0;
    int held = 0;
    for (unsigned i = 0; i < count; i++) {
        if (calls[i].m_state == 0)
            active++;
        else if (calls[i].m_state == 1)
            held++;
    }
    int i;
    int conference = active > 1 || held > 1;
    if (conference) {
        for (i = 0; i < durations.count(); i++) {
            if (durations[i].m_id == multiPartyId)
                conferenceDuration = durations[i].m_seconds;
        }
    }
    for (i = 0; i < durations.count(); i++) {
        for (unsigned j = 0; j < count; j++) {
            if ((active > 1 && calls[j].m_state == 0) || (held > 1 && calls[j].m_state == 1))
                calls[j].m_duration = conferenceDuration;
            else if (calls[j].m_id == durations[i].m_id)
                calls[j].m_duration = durations[i].m_seconds;
        }
    }
    return 1;
}

extern const CHBTraceInfo traceResponseNetworkSearch __asm__("d_09cfcd04");
extern const char msgResponseNetworkSearch[] __asm__("s_0965c644");

void CBthsHmiCtrl::responseNetworkSearch(const SOperatorList &operators, const int &res)
{
    CHBTrace trace(&traceResponseNetworkSearch);
    int i = 0;
    trace.info(msgResponseNetworkSearch, m_access.bthsId());
    CHBString shortName(emptyText);
    SApiOperator *list = 0;
    int result = convertResult(res);
    if (result == 17) {
        trace.info(msgIntermediate);
        return;
    }
    if (m_request.m_state == 13) {
        m_request.m_timer->stop();
        int count = operators.count();
        if (count > m_request.m_maxOperators)
            count = m_request.m_maxOperators;
        if (count > 0) {
            list = new SApiOperator[count];
            for (; i < count; i++) {
                list[i].m_longName = operators[i].m_longName.c_str();
                list[i].m_shortName = shortName.c_str();
                list[i].m_numeric = operators[i].m_shortName.c_str();
                list[i].m_mode = operators[i].m_mode;
            }
        }
        if (m_access.api())
            m_access.api()->respReadOperatorList(list, count, result, m_request.m_userData);
        m_request.m_state = -1;
        m_request.m_userData = 0;
        delete[] list;
    } else {
        trace.info(msgUnexpectedResponse);
    }
}

extern const CHBTraceInfo traceResponseCallWaiting __asm__("d_09cfcb30");
extern const char msgResponseCallWaiting[] __asm__("s_0965c798");
extern const char msgSentEventCallWaiting[] __asm__("s_0965c73c");

void CBthsHmiCtrl::responseCallWaiting(const SServiceStateList &states, const int &res)
{
    CHBTrace trace(&traceResponseCallWaiting);
    trace.info(msgResponseCallWaiting, m_access.bthsId());
    SApiServiceState *list = 0;
    unsigned count = states.count();
    if (count) {
        list = new SApiServiceState[count];
        for (unsigned i = 0; i < count; i++) {
            if (states[i].m_active == 0)
                list[i].m_active = 0;
            else
                list[i].m_active = 1;
            list[i].m_service = states[i].m_service;
        }
    }
    setServiceRequest(0);
    if (m_request.m_state == 18) {
        int result = convertResult(res);
        if (result == 17) {
            if (m_access.api())
                m_access.api()->respCallWaiting(17, m_request.m_userData);
            trace.info(msgUnexpectedCode);
        } else {
            m_request.m_timer->stop();
            if (m_access.api())
                m_access.api()->respCallWaitingState(list, count, result, m_request.m_userData);
            m_request.m_userData = 0;
            m_request.m_state = -1;
        }
    } else if (m_request.m_state == 17) {
        if (m_access.api())
            m_access.api()->eventCallWaiting(list, count);
        trace.info(msgSentEventCallWaiting);
    } else {
        trace.info(msgUnexpectedEvent);
    }
    delete[] list;
}
