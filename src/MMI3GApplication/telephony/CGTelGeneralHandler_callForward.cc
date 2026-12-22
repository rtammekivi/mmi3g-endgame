/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN21CTelCallForwardStatusC1Ev=0x08414b24 */
#include "CGTelGeneralHandler.h"

extern const char msgUnhandledRequestMode[] __asm__("s_0950b108");
extern const char msgUnhandledRequestReason[] __asm__("s_0950b12c");
extern const char msgUnhandledRequestCallType[] __asm__("s_0950b154");
extern const char msgCallForwardNotSent[] __asm__("s_0950b180");
extern const char msgUnhandledStatusMode[] __asm__("s_0950b1a4");
extern const char msgUnhandledStatusReason[] __asm__("s_0950b1c8");
extern const char msgUnhandledStatusCallType[] __asm__("s_0950b1f0");

void CGTelGeneralHandler::setCallForward(const int &mode, const int &reason, const int &callType,
    const CHBString &number, const unsigned char &time)
{
    bool ok = true;
    CHBTrace trace(&traceTelGeneralHandler);
    switch (mode) {
    case 0:
        ok = ok && m_phone->callForward()->setMode(0);
        break;
    case 1:
        ok = ok && m_phone->callForward()->setMode(1);
        break;
    case 2:
        ok = ok && m_phone->callForward()->setMode(2);
        break;
    case 3:
        ok = ok && m_phone->callForward()->setMode(3);
        break;
    case 4:
        ok = ok && m_phone->callForward()->setMode(4);
        break;
    default:
        hbCheckFailed(527, sourceFileTelGeneralHandler, msgUnhandledRequestMode);
        break;
    }
    switch (reason) {
    case 0:
        ok = ok && m_phone->callForward()->setReason(0);
        break;
    case 1:
        ok = ok && m_phone->callForward()->setReason(1);
        break;
    case 2:
        ok = ok && m_phone->callForward()->setReason(2);
        break;
    case 3:
        ok = ok && m_phone->callForward()->setReason(3);
        break;
    case 4:
        ok = ok && m_phone->callForward()->setReason(4);
        break;
    case 5:
        ok = ok && m_phone->callForward()->setReason(5);
        break;
    default:
        hbCheckFailed(551, sourceFileTelGeneralHandler, msgUnhandledRequestReason);
        break;
    }
    switch (callType) {
    case 0:
        ok = ok && m_phone->callForward()->setCallType(0);
        break;
    case 1:
        ok = ok && m_phone->callForward()->setCallType(1);
        break;
    case 2:
        ok = ok && m_phone->callForward()->setCallType(2);
        break;
    case 3:
        ok = ok && m_phone->callForward()->setCallType(3);
        break;
    case 4:
        ok = ok && m_phone->callForward()->setCallType(4);
        break;
    case 5:
        ok = ok && m_phone->callForward()->setCallType(5);
        break;
    case 6:
        ok = ok && m_phone->callForward()->setCallType(6);
        break;
    case 7:
        ok = ok && m_phone->callForward()->setCallType(7);
        break;
    case 8:
        ok = ok && m_phone->callForward()->setCallType(8);
        break;
    default:
        hbCheckFailed(584, sourceFileTelGeneralHandler, msgUnhandledRequestCallType);
        break;
    }
    ok = ok && m_phone->callForward()->setTelNumber(number);
    ok = ok && m_phone->callForward()->setTime(time);
    ok = ok && m_phone->callForward()->canCreateStartResult();
    ok = ok && m_phone->callForward()->sendStartResult();
    if (!ok) {
        trace.error(msgCallForwardNotSent);
        m_stub->sendError(27);
    }
}

void CGTelGeneralHandler::handleCallForwardStatus()
{
    CHBTrace trace(&traceTelGeneralHandler);
    CTelCallForwardStatus status;
    switch (m_phone->callForwardStatus()->enumAt(568)) {
    case 0:
        status.m_mode = 0;
        break;
    case 1:
        status.m_mode = 1;
        break;
    case 2:
        status.m_mode = 2;
        break;
    case 3:
        status.m_mode = 3;
        break;
    case 4:
        status.m_mode = 4;
        break;
    case 255:
        status.m_mode = 5;
        break;
    default:
        hbCheckFailed(637, sourceFileTelGeneralHandler, msgUnhandledStatusMode);
        status.m_mode = 5;
        break;
    }
    switch (m_phone->callForwardStatus()->enumAt(544)) {
    case 0:
        status.m_reason = 0;
        break;
    case 1:
        status.m_reason = 1;
        break;
    case 2:
        status.m_reason = 2;
        break;
    case 3:
        status.m_reason = 3;
        break;
    case 4:
        status.m_reason = 4;
        break;
    case 5:
        status.m_reason = 5;
        break;
    default:
        hbCheckFailed(662, sourceFileTelGeneralHandler, msgUnhandledStatusReason);
        status.m_reason = 0;
        break;
    }
    switch (m_phone->callForwardStatus()->enumAt(428)) {
    case 0:
        status.m_callType = 0;
        break;
    case 1:
        status.m_callType = 1;
        break;
    case 2:
        status.m_callType = 2;
        break;
    case 3:
        status.m_callType = 3;
        break;
    case 4:
        status.m_callType = 4;
        break;
    case 5:
        status.m_callType = 5;
        break;
    case 6:
        status.m_callType = 6;
        break;
    case 7:
        status.m_callType = 7;
        break;
    case 8:
        status.m_callType = 8;
        break;
    default:
        hbCheckFailed(696, sourceFileTelGeneralHandler, msgUnhandledStatusCallType);
        status.m_callType = 8;
        break;
    }
    status.m_number = m_phone->callForwardStatus()->stringAt(452);
    status.m_time = (unsigned char)m_phone->callForwardStatus()->enumAt(500);
    status.m_active = m_phone->callForwardStatus()->intAt(524);
    m_stub->updateCallForwardStatus(status);
}
