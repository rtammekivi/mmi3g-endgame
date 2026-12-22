/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGTelStartupHandler.h"

extern const CHBTraceInfo traceTelStartupHandler __asm__("d_09cdb4e8");
extern const char msgUnknownLockStateIgnored[] __asm__("s_0950b614");
extern const char msgUnhandledLockState[] __asm__("s_0950b670");
extern const char msgLockStatus[] __asm__("s_0950b690");

CHBString lockStateName(int state) __asm__("FUN_08f7d800");

void CGTelStartupHandler::handleLockState()
{
    CHBTrace trace(&traceTelStartupHandler);
    int oldState = m_lockState;
    switch (m_phone->lockState()->enumAt(424)) {
    case 0:
        m_lockState = 2;
        break;
    case 1:
        m_lockState = 3;
        break;
    case 2:
        m_lockState = 4;
        break;
    case 3:
        m_lockState = 5;
        break;
    case 9:
        m_lockState = 6;
        break;
    case 4:
        m_lockState = 7;
        break;
    case 10:
        m_lockState = 8;
        break;
    case 5:
        m_lockState = 9;
        break;
    case 6:
        m_lockState = 10;
        break;
    case 7:
        m_lockState = 11;
        break;
    case 8:
        m_lockState = 15;
        break;
    case 255:
        if (!(m_stub->m_unlockingStatus == ATTRIBUTE_VALID && m_stub->lockState() == 1))
            m_lockState = 0;
        else
            trace.warning(msgUnknownLockStateIgnored);
        break;
    default:
        m_lockState = 0;
        hbCheckFailed(95, sourceFileTelStartupHandler, msgUnhandledLockState);
        break;
    }
    trace.info(msgLockStatus, lockStateName(oldState).c_str(), lockStateName(m_lockState).c_str());
    m_stub->updateLockState(m_lockState);
}
