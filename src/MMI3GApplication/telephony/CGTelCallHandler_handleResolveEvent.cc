/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgResolveSuccessful[] __asm__("s_09509fa0");
extern const char msgResolvedEstablishingCall[] __asm__("s_09509fd8");
extern const char msgNoEstablishingCall[] __asm__("s_0950a024");
extern const char msgResolvedCall[] __asm__("s_0950a064");
extern const char msgResolveFailed[] __asm__("s_0950a0a4");
extern const char msgResolveInvalid[] __asm__("s_0950a0cc");
extern const char msgResolvePending[] __asm__("s_0950a108");
extern const char msgResolveAlways[] __asm__("s_0950a144");
extern const char msgResolveOnce[] __asm__("s_0950a17c");
extern const char msgInvalidResolveStrategy[] __asm__("s_0950a1b4");
extern const char msgResolveStrategyInvalid[] __asm__("s_0950a1cc");
extern const char msgUnhandledResolveResult[] __asm__("s_0950a1fc");
extern const char textResolved[] __asm__("d_095096a4");
extern const char textNotResolved[] __asm__("s_095096a8");

static inline int isValid(int status)
{
    return status == ATTRIBUTE_VALID;
}

void CGTelCallHandler::handleResolveEvent(CNameResolveEvent *event)
{
    CHBTrace trace(&traceTelCallHandler);
    if (!m_nameResolver) {
        hbAssertFailed(377, sourceFileTelCallHandler);
    } else {
        switch (event->m_id) {
        case 0:
        case 0x80000000: {
            int status = m_nameResolver->m_callsStatus;
            int result = m_nameResolver->result();
            if (!m_resolveRunning)
                hbAssertFailed(386, sourceFileTelCallHandler);
            m_resolveRunning = 0;
            if (event->isAnswer() && status == ATTRIBUTE_VALID) {
                const CNameResolveResult &calls = m_nameResolver->resolvedCalls();
                int resultStatus = m_nameResolver->m_resultStatus;
                if (result == 0 && isValid(resultStatus)) {
                    const int &size = calls.size();
                    trace.info(msgResolveSuccessful, size);
                    int count = size;
                    for (int i = 0; i < count; i++) {
                        if (invalidCallId == calls[i].m_callId) {
                            if (m_establishingCalls->count() == 1) {
                                unsigned char callId = (*m_establishingCalls)[0].m_callId;
                                (*m_establishingCalls)[0] = calls[i];
                                (*m_establishingCalls)[0].m_callId = callId;
                                trace.info(msgResolvedEstablishingCall, (*m_establishingCalls)[0].m_callId,
                                    (*m_establishingCalls)[0].m_number.c_str(), (*m_establishingCalls)[0].m_name.c_str(),
                                    (*m_establishingCalls)[0].m_typeOfEntry,
                                    (*m_establishingCalls)[0].m_resolved ? textResolved : textNotResolved);
                            } else {
                                m_resolvePending = 1;
                                trace.info(msgNoEstablishingCall);
                            }
                        } else if (calls[i].m_callId >= m_resolveStates.count()) {
                            hbAssertFailed(427, sourceFileTelCallHandler);
                        } else if (calls[i].m_callId >= m_callInfos.count()) {
                            hbAssertFailed(428, sourceFileTelCallHandler);
                        } else {
                            trace.info(msgResolvedCall, calls[i].m_callId, calls[i].m_number.c_str(), calls[i].m_name.c_str(),
                                calls[i].m_typeOfEntry, calls[i].m_resolved ? textResolved : textNotResolved);
                            if (calls[i].m_resolved)
                                m_resolveStates[calls[i].m_callId] = CALL_RESOLVED;
                            else
                                m_resolveStates[calls[i].m_callId] = CALL_UNRESOLVED;
                            m_callInfos[calls[i].m_callId] = calls[i];
                        }
                    }
                } else {
                    trace.warning(msgResolveFailed);
                }
            } else {
                trace.warning(msgResolveInvalid);
            }
            if (m_resolvePending) {
                trace.info(msgResolvePending);
                resolveCallInfos();
            }
            updateCallInfos();
            break;
        }
        case 0xc0000000: {
            int strategyStatus = m_nameResolver->m_strategyStatus;
            int strategy = m_nameResolver->strategy();
            if (strategyStatus == ATTRIBUTE_VALID) {
                m_resolveStrategy = strategy;
                switch (strategy) {
                case 0:
                    trace.info(msgResolveAlways);
                    break;
                case 1:
                    trace.info(msgResolveOnce);
                    break;
                default:
                    hbCheckFailed(487, sourceFileTelCallHandler, msgInvalidResolveStrategy);
                    break;
                }
            } else {
                trace.warning(msgResolveStrategyInvalid);
            }
            break;
        }
        default:
            hbCheckFailed(499, sourceFileTelCallHandler, msgUnhandledResolveResult);
            break;
        }
    }
}
