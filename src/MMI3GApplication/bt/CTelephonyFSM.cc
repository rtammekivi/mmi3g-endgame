/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN13CTelephonyFSMC1EP20CTelephonyFSMContext=0x092220d8 _ZN15CHBEventHandlerC2Ev=0x0808581c _ZN21CTelephonyFSMTriggersC2Ev=0x092220b4 _ZN8CHBTimerC1EP15CHBEventHandler=0x08094968 _ZN15CPhoneLockStateC1Ev=0x0922912c _ZTV13CTelephonyFSM=0x099e5b60 */
#include "CTelephonyFSM.h"

int hbTimerEquals(int id, const CHBTimer *timer) __asm__("FUN_080949b0");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const char sCTelephonyFSMCpp[] __asm__("s_099e6124");
extern const char sCTelephonyFSMProcessEventConstCHBTimerEventReceivedInvalidTimer[] __asm__("s_099e6ed8");

CTelephonyFSM::CTelephonyFSM(CTelephonyFSMContext *context)
    : m_context(context), m_state(59), m_inAction(0), m_noLockStateTimeout(this),
      m_noLockStateTimeoutMs(120000), m_noDeviceHardwareStatusTimeout(this),
      m_noDeviceHardwareStatusTimeoutMs(60000), m_noPINRetryCounterTimeout(this),
      m_noPINRetryCounterTimeoutMs(120000), m_temperatureOutOfRangeRestart(this),
      m_temperatureOutOfRangeRestartMs(600000), m_notifySIMRemoved(this),
      m_notifySIMRemovedMs(10000), m_noNADRestart(this),
      m_noNADRestartMs(60000), m_forceAttachedNotFunc(this),
      m_forceAttachedNotFuncMs(120000), m_noNADPowerStatusUpdate(this),
      m_noNADPowerStatusUpdateMs(150000), m_networkIdentifierTimeout(this),
      m_networkIdentifierTimeoutMs(30000), m_resetTimeout(this),
      m_resetTimeoutMs(3000), m_persistencyRetryTimer(this),
      m_persistencyRetryTimerMs(30000),
      m_536(0), m_540(0), m_548(0), m_552(0), m_588(0)
{
    m_history[0] = 1;
    m_history[1] = 57;
    m_history[2] = 42;
    m_history[3] = 29;
    m_history[4] = 5;
    m_history[5] = 59;
    m_history[6] = 7;
    m_history[7] = 59;
    m_history[8] = 59;
    m_history[9] = 59;
    m_history[10] = 11;
    m_history[11] = 59;
    m_history[12] = 13;
    m_history[13] = 14;
    m_history[14] = 59;
    m_history[15] = 59;
    m_history[16] = 17;
    m_history[17] = 59;
    m_history[18] = 59;
    m_history[19] = 59;
    m_history[20] = 59;
    m_history[21] = 59;
    m_history[22] = 59;
    m_history[23] = 59;
    m_history[24] = 59;
    m_history[25] = 59;
    m_history[26] = 59;
    m_history[27] = 59;
    m_history[28] = 59;
    m_history[29] = 59;
    m_history[30] = 59;
    m_history[31] = 32;
    m_history[32] = 59;
    m_history[33] = 59;
    m_history[34] = 59;
    m_history[35] = 59;
    m_history[36] = 59;
    m_history[37] = 59;
    m_history[38] = 59;
    m_history[39] = 59;
    m_history[40] = 59;
    m_history[41] = 59;
    m_history[42] = 59;
    m_history[43] = 59;
    m_history[44] = 59;
    m_history[45] = 46;
    m_history[46] = 59;
    m_history[47] = 59;
    m_history[48] = 59;
    m_history[49] = 59;
    m_history[50] = 59;
    m_history[51] = 59;
    m_history[52] = 59;
    m_history[53] = 59;
    m_history[54] = 59;
    m_history[55] = 59;
    m_history[56] = 59;
    m_history[57] = 59;
    m_history[58] = 59;
    m_history[59] = 59;
    initialize();
}

void CTelephonyFSM::processEvent(const CHBTimerEvent &event)
{
    int timer = event.m_timer;
    if (hbTimerEquals(timer, &m_noLockStateTimeout))
        onTimerNoLockStateTimeout();
    else if (hbTimerEquals(timer, &m_noDeviceHardwareStatusTimeout))
        onTimerNoDeviceHardwareStatusTimeout();
    else if (hbTimerEquals(timer, &m_noPINRetryCounterTimeout))
        onTimerNoPINRetryCounterTimeout();
    else if (hbTimerEquals(timer, &m_temperatureOutOfRangeRestart))
        onTimerTemperatureOutOfRangeRestart();
    else if (hbTimerEquals(timer, &m_notifySIMRemoved))
        onTimerNotifySIMRemoved();
    else if (hbTimerEquals(timer, &m_noNADRestart))
        onTimerNoNADRestart();
    else if (hbTimerEquals(timer, &m_forceAttachedNotFunc))
        onTimerForceAttachedNotFunc();
    else if (hbTimerEquals(timer, &m_noNADPowerStatusUpdate))
        onTimerNoNADPowerStatusUpdate();
    else if (hbTimerEquals(timer, &m_networkIdentifierTimeout))
        onTimerNetworkIdentifierTimeout();
    else if (hbTimerEquals(timer, &m_resetTimeout))
        onTimerResetTimeout();
    else if (hbTimerEquals(timer, &m_persistencyRetryTimer))
        onTimerPersistencyRetryTimer();
    else
        hbErrorMsg(5015, sCTelephonyFSMCpp, sCTelephonyFSMProcessEventConstCHBTimerEventReceivedInvalidTimer);
}
