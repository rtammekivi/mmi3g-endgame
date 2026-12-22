/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTelGeneralHandler.h"

extern const char msgUnhandledRequestType[] __asm__("s_0950b218");
extern const char msgUnhandledRequestMode[] __asm__("s_0950b23c");
extern const char msgUnhandledRequestCallType[] __asm__("s_0950b260");
extern const char msgCallBarringNotSent[] __asm__("s_0950b28c");
extern const char msgUnhandledStatusType[] __asm__("s_0950b2b0");
extern const char msgUnhandledStatusMode[] __asm__("s_0950b2d4");
extern const char msgUnhandledStatusCallType[] __asm__("s_0950b2f8");

struct CTelCallBarringStatus {
    int m_mode;
    int m_callType;
    int m_type;
    int m_active;
};

void CGTelGeneralHandler::setCallBarring(const int &type, const int &mode, const int &callType,
    const CHBString &password)
{
    bool ok = true;
    CHBTrace trace(&traceTelGeneralHandler);
    switch (type) {
    case 0:
        ok = ok && m_phone->callBarring()->setType(0);
        break;
    case 1:
        ok = ok && m_phone->callBarring()->setType(1);
        break;
    case 2:
        ok = ok && m_phone->callBarring()->setType(2);
        break;
    case 3:
        ok = ok && m_phone->callBarring()->setType(3);
        break;
    case 4:
        ok = ok && m_phone->callBarring()->setType(4);
        break;
    case 5:
        ok = ok && m_phone->callBarring()->setType(5);
        break;
    case 6:
        ok = ok && m_phone->callBarring()->setType(6);
        break;
    case 7:
        ok = ok && m_phone->callBarring()->setType(7);
        break;
    default:
        hbCheckFailed(753, sourceFileTelGeneralHandler, msgUnhandledRequestType);
        break;
    }
    switch (mode) {
    case 0:
        ok = ok && m_phone->callBarring()->setMode(0);
        break;
    case 1:
        ok = ok && m_phone->callBarring()->setMode(1);
        break;
    case 2:
        ok = ok && m_phone->callBarring()->setMode(2);
        break;
    default:
        hbCheckFailed(768, sourceFileTelGeneralHandler, msgUnhandledRequestMode);
        break;
    }
    switch (callType) {
    case 0:
        ok = ok && m_phone->callBarring()->setCallType(0);
        break;
    case 2:
        ok = ok && m_phone->callBarring()->setCallType(1);
        break;
    case 1:
        ok = ok && m_phone->callBarring()->setCallType(2);
        break;
    case 3:
        ok = ok && m_phone->callBarring()->setCallType(3);
        break;
    case 4:
        ok = ok && m_phone->callBarring()->setCallType(4);
        break;
    case 5:
        ok = ok && m_phone->callBarring()->setCallType(5);
        break;
    default:
        hbCheckFailed(792, sourceFileTelGeneralHandler, msgUnhandledRequestCallType);
        break;
    }
    ok = ok && m_phone->callBarring()->setPassword(password);
    ok = ok && m_phone->callBarring()->canCreateStartResult();
    ok = ok && m_phone->callBarring()->sendStartResult();
    if (!ok) {
        trace.error(msgCallBarringNotSent);
        m_stub->sendError(29);
    }
}

void CGTelGeneralHandler::handleCallBarringStatus()
{
    CHBTrace trace(&traceTelGeneralHandler);
    CTelCallBarringStatus status;
    switch (m_phone->callBarringStatus()->enumAt(428)) {
    case 0:
        status.m_type = 0;
        break;
    case 1:
        status.m_type = 1;
        break;
    case 2:
        status.m_type = 2;
        break;
    case 3:
        status.m_type = 3;
        break;
    case 4:
        status.m_type = 4;
        break;
    case 5:
        status.m_type = 5;
        break;
    case 6:
        status.m_type = 6;
        break;
    case 7:
        status.m_type = 7;
        break;
    case 255:
        status.m_type = 8;
        break;
    default:
        hbCheckFailed(853, sourceFileTelGeneralHandler, msgUnhandledStatusType);
        status.m_type = 8;
        break;
    }
    switch (m_phone->callBarringStatus()->enumAt(496)) {
    case 0:
        status.m_mode = 1;
        break;
    case 1:
        status.m_mode = 2;
        break;
    case 2:
        status.m_mode = 3;
        break;
    case 255:
        status.m_mode = 0;
        break;
    default:
        hbCheckFailed(872, sourceFileTelGeneralHandler, msgUnhandledStatusMode);
        status.m_mode = 0;
        break;
    }
    switch (m_phone->callBarringStatus()->enumAt(452)) {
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
    case 255:
        status.m_callType = 4;
        break;
    default:
        hbCheckFailed(894, sourceFileTelGeneralHandler, msgUnhandledStatusCallType);
        status.m_callType = 4;
        break;
    }
    status.m_active = m_phone->callBarringStatus()->intAt(476);
}
