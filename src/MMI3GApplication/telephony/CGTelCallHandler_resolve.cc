/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgResolveInProgress[] __asm__("s_0950a550");
extern const char msgResolveEstablishingCall[] __asm__("s_0950a59c");
extern const char msgResolveCall[] __asm__("s_0950a5e8");
extern const char msgStartResolve[] __asm__("s_0950a61c");
extern const char msgNothingToResolve[] __asm__("s_0950a650");

int CGTelCallHandler::resolveCallInfos()
{
    CHBTrace trace(&traceTelCallHandler);
    if (m_nameResolver) {
        if (m_resolveRunning) {
            trace.info(msgResolveInProgress);
            m_resolvePending = 1;
        } else {
            m_resolvePending = 0;
            CNameResolveRequest request;
            if (m_establishingCalls->count() == 1 && !(*m_establishingCalls)[0].m_resolved
                && !(*m_establishingCalls)[0].m_number.isEmpty()) {
                trace.info(msgResolveEstablishingCall, (*m_establishingCalls)[0].m_callId,
                    (*m_establishingCalls)[0].m_number.c_str(), (*m_establishingCalls)[0].m_name.c_str(),
                    (*m_establishingCalls)[0].m_typeOfEntry);
                request.m_calls.append((*m_establishingCalls)[0]);
            }
            int count = m_numbers.count();
            int i = 0;
            if (m_names.count() != count)
                hbAssertFailed(316, sourceFileTelCallHandler);
            if (m_resolveStates.count() < m_numbers.count())
                hbAssertFailed(317, sourceFileTelCallHandler);
            for (; i < count; i++) {
                if (needsResolve(i)) {
                    CTelCallInfo info;
                    info.m_callId = i;
                    info.m_number = m_numbers[i];
                    info.m_name = m_names[i];
                    info.m_typeOfEntry = invalidTypeOfEntry;
                    info.m_resolved = 0;
                    const int &multiparty = m_multipartyStates[i];
                    info.m_multiparty = convertMultiparty(multiparty);
                    trace.info(msgResolveCall, info.m_callId, info.m_number.c_str(), info.m_name.c_str());
                    if (m_resolveStates[i] == CALL_UNRESOLVED)
                        m_callInfos[info.m_callId] = info;
                    m_resolveStates[info.m_callId] = CALL_RESOLVING;
                    request.m_calls.append(info);
                }
            }
            if (request.m_calls.count() > 0) {
                trace.info(msgStartResolve, request.m_calls.count());
                m_resolveRunning = 1;
                m_nameResolver->resolve(this, request);
            } else {
                trace.info(msgNothingToResolve);
            }
        }
    } else {
        m_resolvePending = 0;
    }
    return m_resolveRunning;
}
