/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGTelStartupHandler.h"

void CGTelStartupHandler::changeLockCode(const int &typeOfLockCode, const CHBString &oldCode, const CHBString &newCode)
{
    bool known = true;
    int type = 0;
    switch (typeOfLockCode) {
    case 0:
        type = 0;
        break;
    case 1:
        type = 1;
        break;
    case 2:
        type = 2;
        break;
    case 5:
        type = 3;
        break;
    case 6:
        type = 4;
        break;
    case 7:
        type = 5;
        break;
    default:
        m_stub->sendError(25);
        known = false;
        break;
    }
    if (known) {
        m_phone->changeLockCode()->setTypeOfLockCode(type);
        m_phone->changeLockCode()->setOldLockCode(oldCode);
        m_phone->changeLockCode()->setNewLockCode(newCode);
        m_phone->changeLockCode()->canStartResult();
        m_phone->changeLockCode()->sendStartResult();
    }
}
