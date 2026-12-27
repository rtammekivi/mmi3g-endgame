/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN18CHBMOSTDiagnosticsC1Ev=0x08dd7688 _ZN24CHBUnacknowledgedMessageC1Ev=0x08deb600 _ZN20CHBUnansweredMessageC1Ev=0x08deb6d6 _ZN22CHBMOSTDiagnosticsStubC2Ev=0x08deba48 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN17CHBMostClientListC1Ev=0x0806244c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZTV18CHBMOSTDiagnostics=0x09852fbc */
#include "CHBMOSTDiagnostics.h"

CHBMOSTDiagnostics::CHBMOSTDiagnostics()
    : m_shortUnlocks(0), m_criticalUnlocks(0), m_lightNotOff(0), m_configStatusTimeouts(0), m_suddenLightOffs(0),
      m_unlockState(UNLOCK_IDLE), m_netOnTimer(instance()), m_shortUnlockTimer(instance()), m_lightOffTimer(instance()),
      m_isShutdown(0), m_hasCriticalUnlock(0), m_configStatusTimer(instance()), m_netService(0), m_exclusiveMode(1),
      m_configStatus(0)
{
}
