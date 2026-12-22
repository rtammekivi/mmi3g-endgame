/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTelGeneralHandler.h"

extern const char msgClirNotSent[] __asm__("s_0950b0b4");
extern const char msgUnhandledClirStatus[] __asm__("s_0950b0d0");
extern const char msgUnhandledClirOutgoingCall[] __asm__("s_0950b0e8");

struct CTelClirState {
    int m_outgoingCall;
    int m_status;
};

void CGTelGeneralHandler::setClir(const int &action)
{
    CHBTrace trace(&traceTelGeneralHandler);
    bool ok = true;
    switch (action) {
    case 0:
        ok = ok && m_phone->clir()->setAction(0);
        ok = ok && m_phone->clir()->canCreateStartResult();
        ok = ok && m_phone->clir()->sendStartResult();
        break;
    case 1:
        ok = ok && m_phone->clir()->setAction(1);
        ok = ok && m_phone->clir()->canCreateStartResult();
        ok = ok && m_phone->clir()->sendStartResult();
        break;
    case 2:
        ok = ok && m_phone->clir()->setAction(2);
        ok = ok && m_phone->clir()->canCreateStartResult();
        ok = ok && m_phone->clir()->sendStartResult();
        break;
    case 3:
        ok = ok && m_phone->clir()->setAction(3);
        ok = ok && m_phone->clir()->canCreateStartResult();
        ok = ok && m_phone->clir()->sendStartResult();
        break;
    }
    if (!ok) {
        trace.error(msgClirNotSent);
        m_stub->sendError(24);
    }
}

void CGTelGeneralHandler::handleClirStatus()
{
    CHBTrace trace(&traceTelGeneralHandler);
    CTelClirState clir;
    switch (m_phone->clirStatus()->enumAt(428)) {
    case 0:
        clir.m_status = 1;
        break;
    case 1:
        clir.m_status = 2;
        break;
    case 2:
        clir.m_status = 0;
        break;
    case 3:
        clir.m_status = 3;
        break;
    case 4:
        clir.m_status = 4;
        break;
    default:
        hbCheckFailed(462, sourceFileTelGeneralHandler, msgUnhandledClirStatus);
        clir.m_status = 0;
        break;
    }
    switch (m_phone->clirStatus()->enumAt(452)) {
    case 0:
        clir.m_outgoingCall = 0;
        break;
    case 1:
        clir.m_outgoingCall = 1;
        break;
    case 2:
        clir.m_outgoingCall = 2;
        break;
    case 3:
        clir.m_outgoingCall = 3;
        break;
    default:
        hbCheckFailed(481, sourceFileTelGeneralHandler, msgUnhandledClirOutgoingCall);
        clir.m_outgoingCall = 3;
        break;
    }
    m_stub->updateClirStatus(clir.m_status);
    m_stub->updateClirOutgoingCall(clir.m_outgoingCall);
}
