/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN18CTelCallChangeListC1Ei=0x0815b684 _ZN18CTelCallChangeListD1Ev=0x08111b6c _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgFromEstablishingCall[] __asm__("s_0950a94c");
extern const char msgCallUpdated[] __asm__("s_0950a9a0");
extern const char msgCallResolved[] __asm__("s_0950a9d0");
extern const char textNew[] __asm__("s_0950a994");
extern const char textUpdated[] __asm__("s_0950a998");

class CTelCallChangeList {
public:
    CTelCallChangeList(int capacity);
    ~CTelCallChangeList();
    int &operator[](int i) __asm__("FUN_08113974");
    void append(const int &value) __asm__("FUN_08116270");

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

static inline void traceUpdate(CHBTrace &trace, const CTelCallInfo &info, const char *number, const char *name,
    const char *text)
{
    trace.info(msgCallUpdated, info.m_callId, number, name, info.m_typeOfEntry, text);
}

static inline int isSameCall(unsigned char a, unsigned char b)
{
    return a == b;
}

int CGTelCallHandler::updateCallInfoList(CTelCallInfoList &calls, const CTelByteList &callIds)
{
    CHBTrace trace(&traceTelCallHandler);
    int changed = 0;
    int count = callIds.count();
    int i;
    int k;
    CTelCallChangeList isNew(count);
    for (k = 0; k < count; k++)
        isNew.append(1);
    for (i = calls.count() - 1; i >= 0; i--) {
        int found = 0;
        for (k = 0; k < count; k++) {
            if (calls[i].m_callId == callIds[k]) {
                isNew[k] = 0;
                found = 1;
                break;
            }
        }
        if (!found) {
            changed = 1;
            calls.removeAt(i);
        }
    }
    bool added = false;
    CTelCallInfo info;
    for (k = 0; k < count; k++) {
        if (isNew[k]) {
            changed = 1;
            info.m_callId = callIds[k];
            added = true;
            calls.append(info);
        }
    }
    if (calls.count() != callIds.count())
        hbAssertFailed(677, sourceFileTelCallHandler);
    if (added) {
        for (i = 0; i < calls.count(); i++) {
            if (m_establishingCalls->count() == 1 && isNew[i]
                && (invalidCallId == (*m_establishingCalls)[0].m_callId
                    || callIds[i] == (*m_establishingCalls)[0].m_callId)) {
                if ((*m_establishingCalls)[0].m_resolved)
                    m_resolveStates[callIds[i]] = CALL_RESOLVED;
                (*m_establishingCalls)[0].m_callId = callIds[i];
                (*m_establishingCalls)[0].m_multiparty = toMultiparty(m_multipartyStates[callIds[i]]);
                unsigned char id = callIds[i];
                m_callInfos[id] = (*m_establishingCalls)[0];
                changed = 1;
                const CTelCallInfo &resolved = m_callInfos[callIds[i]];
                calls[i] = resolved;
                trace.info(msgFromEstablishingCall, calls[i].m_callId, calls[i].m_number.c_str(),
                    calls[i].m_name.c_str(), calls[i].m_typeOfEntry);
            } else if (m_resolveStates[calls[i].m_callId] == CALL_UNRESOLVED) {
                CTelCallInfo update;
                update.m_callId = calls[i].m_callId;
                update.m_number = m_numbers[calls[i].m_callId];
                update.m_name = m_names[calls[i].m_callId];
                update.m_typeOfEntry = invalidTypeOfEntry;
                update.m_resolved = 0;
                update.m_multiparty = toMultiparty(m_multipartyStates[calls[i].m_callId]);
                if (update != calls[i]) {
                    const char *number = update.m_number.c_str();
                    const char *name = update.m_name.c_str();
                    const char *text = isNew[i] ? textNew : textUpdated;
                    traceUpdate(trace, update, number, name, text);
                    changed = 1;
                    calls[i] = update;
                }
            } else if (calls[i] != m_callInfos[calls[i].m_callId]) {
                changed = 1;
                calls[i] = m_callInfos[calls[i].m_callId];
                trace.info(msgCallResolved, calls[i].m_callId, m_callInfos[calls[i].m_callId].m_number.c_str(),
                    m_callInfos[calls[i].m_callId].m_name.c_str(), m_callInfos[calls[i].m_callId].m_typeOfEntry);
            }
        }
    }
    int member = 0;
    for (i = 0; i < calls.count(); i++) {
        int found = 0;
        for (member = 0; member < m_multipartyCallIds.count(); member++) {
            if (isSameCall(calls[i].m_callId, m_multipartyCallIds[member])) {
                if (calls[i].m_multiparty != 2) {
                    changed = 1;
                    calls[i].m_multiparty = 2;
                }
                found = 1;
                break;
            }
        }
        if (!found && calls[i].m_multiparty != 1) {
            changed = 1;
            calls[i].m_multiparty = 1;
        }
    }
    if (calls.count() != callIds.count())
        hbAssertFailed(796, sourceFileTelCallHandler);
    return changed;
}
