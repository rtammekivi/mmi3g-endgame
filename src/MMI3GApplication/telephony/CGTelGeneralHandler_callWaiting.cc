/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN21CTelCallWaitingStatusC1Ev=0x0846b9c0 _ZN21CTelCallWaitingStatusD1Ev=0x0846b9f6 */
#include "CGTelGeneralHandler.h"

extern const char msgInvalidAction[] __asm__("s_0950b038");
extern const char msgInvalidServiceClass[] __asm__("s_0950b05c");
extern const char msgCallWaitingNotSent[] __asm__("s_0950b088");

void CGTelGeneralHandler::setCallWaiting(const int &action, const int &serviceClass)
{
    CHBTrace trace(&traceTelGeneralHandler);
    bool ok = true;
    switch (action) {
    case 0:
        ok = ok && m_phone->callWaiting()->setAction(1);
        break;
    case 1:
        ok = ok && m_phone->callWaiting()->setAction(0);
        break;
    case 2:
        ok = ok && m_phone->callWaiting()->setAction(2);
        break;
    default:
        hbCheckFailed(260, sourceFileTelGeneralHandler, msgInvalidAction);
        return;
    }
    switch (serviceClass) {
    case 0:
        ok = ok && m_phone->callWaiting()->setServiceClass(0);
        break;
    case 1:
        ok = ok && m_phone->callWaiting()->setServiceClass(1);
        break;
    case 2:
        ok = ok && m_phone->callWaiting()->setServiceClass(2);
        break;
    default:
        hbCheckFailed(277, sourceFileTelGeneralHandler, msgInvalidServiceClass);
        return;
    }
    ok = ok && m_phone->callWaiting()->canCreateStartResult();
    ok = ok && m_phone->callWaiting()->sendStartResult();
    if (!ok) {
        trace.error(msgCallWaitingNotSent);
        m_stub->sendError(23);
    }
}

void CGTelGeneralHandler::handleCallWaitingStatus()
{
    CHBTrace trace(&traceTelGeneralHandler);
    CTelCallWaitingStatus status;
    switch (m_phone->callWaitingStatus()->enumAt(428)) {
    case 0:
        status.m_voice = 0;
        break;
    case 1:
        status.m_voice = 1;
        break;
    case 2:
        status.m_voice = 2;
        break;
    case 3:
        status.m_voice = 3;
        break;
    case 4:
        status.m_voice = 4;
        break;
    case 5:
        status.m_voice = 5;
        break;
    default:
        status.m_voice = 0;
        break;
    }
    switch (m_phone->callWaitingStatus()->enumAt(452)) {
    case 0:
        status.m_data = 0;
        break;
    case 1:
        status.m_data = 1;
        break;
    case 2:
        status.m_data = 2;
        break;
    case 3:
        status.m_data = 3;
        break;
    case 4:
        status.m_data = 4;
        break;
    case 5:
        status.m_data = 5;
        break;
    default:
        status.m_data = 0;
        break;
    }
    switch (m_phone->callWaitingStatus()->enumAt(476)) {
    case 0:
        status.m_fax = 0;
        break;
    case 1:
        status.m_fax = 1;
        break;
    case 2:
        status.m_fax = 2;
        break;
    case 3:
        status.m_fax = 3;
        break;
    case 4:
        status.m_fax = 4;
        break;
    case 5:
        status.m_fax = 5;
        break;
    default:
        status.m_fax = 0;
        break;
    }
    m_stub->updateCallWaitingStatus(status);
}
