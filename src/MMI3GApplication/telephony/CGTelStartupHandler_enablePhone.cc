/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CGTelStartupHandler.h"

extern const char msgPinNotRequired[] __asm__("s_0950b6a4");
extern const char msgPin2NotRequired[] __asm__("s_0950b704");
extern const char msgPukNotRequired[] __asm__("s_0950b768");
extern const char msgPuk2NotRequired[] __asm__("s_0950b7a4");
extern const char msgLockCodeNotRequired[] __asm__("s_0950b7e4");
extern const char msgKeypadLockCodeNotRequired[] __asm__("s_0950b82c");
extern const char msgSimAvailable[] __asm__("s_0950b878");
extern const char msgUnknownTypeOfLockCode[] __asm__("s_0950b8bc");

enum { REQUEST_ENABLE_PHONE = 0x80000001 };

void CGTelStartupHandler::handlePhoneDetached()
{
    resetStates();
    if (!(m_stub->m_unlockingStatus == ATTRIBUTE_VALID && m_stub->lockState() == 1)) {
        m_lockState = 0;
        m_stub->updateLockState(m_lockState);
        m_stub->updateStartupState(4);
    }
}

void CGTelStartupHandler::enablePhone(const int &typeOfLockCode, const CHBString &lockCode)
{
    int type = 0;
    switch (typeOfLockCode) {
    case 0:
        type = 0;
        break;
    case 1:
        if (m_stub->lockState() == 3 || m_stub->lockState() == 6) {
            type = 1;
        } else {
            hbCheckFailed(422, sourceFileTelStartupHandler, msgPinNotRequired);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    case 2:
        if (m_stub->lockState() == 4 || m_stub->lockState() == 8) {
            type = 2;
        } else {
            hbCheckFailed(434, sourceFileTelStartupHandler, msgPin2NotRequired);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    case 3:
        if (m_stub->lockState() == 5) {
            type = 3;
        } else {
            hbCheckFailed(445, sourceFileTelStartupHandler, msgPukNotRequired);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    case 4:
        if (m_stub->lockState() == 7) {
            type = 4;
        } else {
            hbCheckFailed(456, sourceFileTelStartupHandler, msgPuk2NotRequired);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    case 5:
        if (m_stub->lockState() == 12) {
            type = 5;
        } else {
            hbCheckFailed(467, sourceFileTelStartupHandler, msgLockCodeNotRequired);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    case 6:
        if (m_stub->lockState() == 11) {
            type = 6;
        } else {
            hbCheckFailed(478, sourceFileTelStartupHandler, msgKeypadLockCodeNotRequired);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    case 7:
        type = 7;
        break;
    case 8:
        if (m_stub->lockState() == 15) {
            type = 0;
        } else {
            hbCheckFailed(492, sourceFileTelStartupHandler, msgSimAvailable);
            m_stub->sendError(REQUEST_ENABLE_PHONE);
        }
        break;
    default:
        hbCheckFailed(497, sourceFileTelStartupHandler, msgUnknownTypeOfLockCode);
        m_stub->sendError(REQUEST_ENABLE_PHONE);
        return;
    }
    m_phone->phoneEnable()->setTypeOfLockCode(type);
    m_phone->phoneEnable()->setLockCode(lockCode);
    m_phone->phoneEnable()->canStartResult();
    m_phone->phoneEnable()->sendStartResult();
    m_stub->updateLockState(1);
}

void CGTelStartupHandler::handlePhoneEnabled(int result)
{
    if (m_stub->lockState() == 1 && result)
        m_stub->updateLockState(m_lockState);
    m_stub->responsePhoneEnable(result);
}
