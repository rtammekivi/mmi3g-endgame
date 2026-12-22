/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN12CCallListFSMC1EP19CCallListFSMContext=0x0921aeb8 _ZN15CHBEventHandlerC2Ev=0x0808581c _ZN20CCallListFSMTriggersC2Ev=0x0921ad08 _ZN8CHBTimerC1EP15CHBEventHandler=0x08094968 _ZN13CReleaseCauseC1Ev=0x0921a7dc _ZTV12CCallListFSM=0x099e44a4 */
#include "CCallListFSM.h"

int hbTimerEquals(int id, const CHBTimer *timer) __asm__("FUN_080949b0");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
extern const char sCCallListFSMCpp[] __asm__("s_099e46b0");
extern const char sCCallListFSMProcessEventConstCHBTimerEventReceivedInvalidTimer[] __asm__("s_099e4a44");

CCallListFSM::CCallListFSM(CCallListFSMContext *context)
    : m_context(context), m_state(17), m_inAction(0), m_disconnectTimer(this), m_disconnectTimeout(4000),
      m_releaseCauseTimer(this), m_releaseCauseTimeout(500), m_nameResolutionTimer(this),
      m_nameResolutionTimeout(3000), m_176(0), m_208(0)
{
    m_history[0] = 1;
    m_history[1] = 2;
    m_history[2] = 17;
    m_history[3] = 4;
    m_history[4] = 17;
    m_history[5] = 6;
    m_history[6] = 17;
    m_history[7] = 17;
    m_history[8] = 17;
    m_history[9] = 17;
    m_history[10] = 17;
    m_history[11] = 17;
    m_history[12] = 17;
    m_history[13] = 17;
    m_history[14] = 17;
    m_history[15] = 17;
    m_history[16] = 17;
    m_history[17] = 17;
    initialize();
}

void CCallListFSM::processEvent(const CHBTimerEvent &event)
{
    int timer = event.m_timer;
    if (hbTimerEquals(timer, &m_disconnectTimer))
        onTimerDisconnectTimeout();
    else if (hbTimerEquals(timer, &m_releaseCauseTimer))
        onTimerNoExtendedReleaseCauseUpdate();
    else if (hbTimerEquals(timer, &m_nameResolutionTimer))
        onTimerNameResolutionTimeout();
    else
        hbErrorMsg(1629, sCCallListFSMCpp, sCCallListFSMProcessEventConstCHBTimerEventReceivedInvalidTimer);
}
