/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CPOnOffFSM.h"

extern const char sFile[] __asm__("s_096b0b0c");
extern const char sInvalidTimer[] __asm__("s_096b0cec");
extern const char sInvalidEvent[] __asm__("s_096b0e08");

void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

void CPOnOffFSM::processEvent(const CHBTimerEvent &event)
{
    const CHBTimer *timer = event.timer;
    if (*timer == m_persistenceTimer)
        onTimerPersistenceTimeOut();
    else if (*timer == m_finalShutdownTimer)
        onTimerFinalShutdownTimeOut();
    else
        hbFatalError(4248, sFile, sInvalidTimer);
}

void CPOnOffFSM::processEvent(const CFSMEvent &event)
{
    switch (event.id) {
    case 0:
        onEventShutdown();
        break;
    case 1:
        onEventSpecialMode();
        break;
    case 2:
        onEventInterAction();
        break;
    case 3:
        onEvent3();
        break;
    case 4:
        onEventBEM();
        break;
    case 5:
        onEventTimer();
        break;
    default:
        hbFatalError(4284, sFile, sInvalidEvent);
    }
}
