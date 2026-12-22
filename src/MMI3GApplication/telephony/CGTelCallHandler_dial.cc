/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgStrippedOfDtmf[] __asm__("s_0950a474");
extern const char msgDialNumberWithName[] __asm__("s_0950a4ac");
extern const char msgDialNumber[] __asm__("s_0950a51c");
extern const char msgDialNumberNotSent[] __asm__("s_0950a500");
extern const char msgMailboxUsingMethod[] __asm__("s_0950a3d8");
extern const char msgMailboxUsingNumber[] __asm__("s_0950a424");
extern const char msgCallMailboxNotSent[] __asm__("s_09509230");

void CGTelCallHandler::callMailbox()
{
    CHBTrace trace(&traceTelCallHandler);
    if (m_establishingCalls->count() != 0)
        hbAssertFailed(2313, sourceFileTelCallHandler);
    m_establishingCalls->removeAll();
    CTelCallInfo info;
    info.m_callId = invalidCallId;
    info.m_typeOfEntry = invalidTypeOfEntry;
    info.m_resolved = 0;
    bool sent;
    if (m_mailboxNumber.isEmpty()) {
        trace.info(msgMailboxUsingMethod);
        bool startable = m_phone->voiceMailboxConnect()->canCreateStartResult() && true;
        bool started = startable && m_phone->voiceMailboxConnect()->sendStartResult();
        sent = started;
    } else {
        trace.info(msgMailboxUsingNumber, m_mailboxNumber.c_str());
        info.m_number = m_mailboxNumber;
        bool prepared = m_phone->dialNumber()->setTelNumber(m_mailboxNumber) && true;
        bool startable = prepared && m_phone->dialNumber()->canCreateStartResult();
        bool started = startable && m_phone->dialNumber()->sendStartResult();
        sent = started;
    }
    if (sent) {
        m_establishingCalls->append(info);
        m_stub->notifyAttribute(ATTRIBUTE_ESTABLISHING_CALLS);
        resolveCallInfos();
    } else {
        trace.error(msgCallMailboxNotSent);
        m_stub->sendError(5);
    }
}

void CGTelCallHandler::dialNumberWithName(const CHBString &number, const CHBString &name, const int &typeOfEntry)
{
    CHBTrace trace(&traceTelCallHandler);
    if (m_establishingCalls->count() != 0)
        hbAssertFailed(2228, sourceFileTelCallHandler);
    CHBString stripped(number);
    stripDtmf(stripped);
    trace.info(msgStrippedOfDtmf, stripped.c_str());
    m_establishingCalls->removeAll();
    CTelCallInfo info;
    info.m_callId = invalidCallId;
    info.m_number = stripped;
    info.m_name = name;
    info.m_typeOfEntry = typeOfEntry;
    info.m_resolved = 1;
    trace.info(msgDialNumberWithName, number.c_str(), name.c_str(), typeOfEntry);
    bool prepared = m_phone->dialNumber()->setTelNumber(number) && true;
    bool startable = prepared && m_phone->dialNumber()->canCreateStartResult();
    bool sent = startable && m_phone->dialNumber()->sendStartResult();
    if (sent) {
        m_establishingCalls->append(info);
        m_stub->notifyAttribute(ATTRIBUTE_ESTABLISHING_CALLS);
    } else {
        trace.error(msgDialNumberNotSent);
        m_stub->sendError(20);
    }
}

void CGTelCallHandler::dialNumber(const CHBString &number)
{
    CHBTrace trace(&traceTelCallHandler);
    if (m_establishingCalls->count() != 0)
        hbAssertFailed(2185, sourceFileTelCallHandler);
    CHBString stripped(number);
    stripDtmf(stripped);
    trace.info(msgStrippedOfDtmf, stripped.c_str());
    m_establishingCalls->removeAll();
    CTelCallInfo info;
    info.m_callId = invalidCallId;
    info.m_number = stripped;
    info.m_typeOfEntry = invalidTypeOfEntry;
    info.m_resolved = 0;
    resolveCallInfos();
    trace.info(msgDialNumber, number.c_str());
    bool prepared = m_phone->dialNumber()->setTelNumber(number) && true;
    bool startable = prepared && m_phone->dialNumber()->canCreateStartResult();
    bool sent = startable && m_phone->dialNumber()->sendStartResult();
    if (sent) {
        m_establishingCalls->append(info);
        m_stub->notifyAttribute(ATTRIBUTE_ESTABLISHING_CALLS);
    } else {
        trace.error(msgDialNumberNotSent);
        m_stub->sendError(3);
    }
}
