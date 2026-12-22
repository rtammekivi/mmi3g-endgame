/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CDisplayManagementDevCtrlD1Ev=0x085e7d74 _ZN25CDisplayManagementDevCtrlD0Ev=0x085e7a34 _ZTV25CDisplayManagementDevCtrl=0x095951f4 _ZdlPv=0x0807e414 _ZN29CDisplayManagementDevCtrlBaseD2Ev=0x080753b4 _ZN29CSPHDisplayManagementCtrlStubD2Ev=0x085f44ec _ZN21CDisplayTimerListenerD2Ev=0x080857fc _ZN21CDisplayTimerConsumerD2Ev=0x0876c2a4 _ZN24CVideoManagementConsumerD2Ev=0x0847e96c _ZN21CIOControllerConsumerD2Ev=0x080b43a4 _ZN17CScreenshotThreadD1Ev=0x085eff30 _ZN12CDisplayableD1Ev=0x085eef68 _ZN8CDisplayD1Ev=0x085ef9c0 _ZN15CDisplayContextD1Ev=0x085edafc _ZN15CDisplayableMapD1Ev=0x085e79a4 _ZN11CDisplayMapD1Ev=0x085e7974 _ZN18CDisplayContextMapD1Ev=0x085e79d4 _ZN14CHBTimerHandleD1Ev=0x08094ab4 _ZN14CContextSwitchD1Ev=0x085e67f0 _ZN8CHBMutexD1Ev=0x08084844 */
#include "CDisplayManagementDevCtrl.h"

void hbAssertFailed(int line, const char *file, const char *message) __asm__("FUN_0807eea8");
int lmgrHMIDisconnect() __asm__("FUN_0851336c");
void releaseOnOffProxy(const char *name) __asm__("FUN_0876b6b0");
void releaseVideoManagementProxy(const char *name) __asm__("FUN_0847dc4c");

extern const CHBTraceInfo traceDestructor __asm__("d_09ce24cc");
extern const char sFile[] __asm__("s_09595a6c");
extern const char sOnOff[] __asm__("s_09595c74");
extern const char sVideoManagement[] __asm__("s_09595cac");
extern const char sInvalidFadeTimer[] __asm__("s_09595c10");
extern const char sInvalidSwitchTimer[] __asm__("s_09595c34");
extern const char sInvalidOnOff[] __asm__("s_09595c58");
extern const char sInvalidVideoManagement[] __asm__("s_09595c84");
extern const char sDisconnectFailed[] __asm__("s_09595cc4");

CDisplayManagementDevCtrl::~CDisplayManagementDevCtrl()
{
    CHBTrace trace(&traceDestructor);
    m_ioController->removeListener(this);
    if (!m_fadeTimer) {
        hbAssertFailed(241, sFile, sInvalidFadeTimer);
    } else {
        stopTimer(m_fadeTimer);
        delete m_fadeTimer;
        m_fadeTimer = 0;
    }
    if (!m_switchTimer) {
        hbAssertFailed(247, sFile, sInvalidSwitchTimer);
    } else {
        stopTimer(m_switchTimer);
        delete m_switchTimer;
        m_switchTimer = 0;
    }
    if (!m_onOff) {
        hbAssertFailed(254, sFile, sInvalidOnOff);
    } else {
        CDisplayManagementDevCtrl *self = this;
        CDisplayTimerConsumer *consumer = self;
        m_onOff->removeNotification(consumer);
        releaseOnOffProxy(sOnOff);
        m_onOff = 0;
    }
    if (!m_videoManagement) {
        hbAssertFailed(262, sFile, sInvalidVideoManagement);
    } else {
        CDisplayManagementDevCtrl *self = this;
        CVideoManagementConsumer *consumer = self;
        m_videoManagement->removeConsumer(consumer);
        releaseVideoManagementProxy(sVideoManagement);
        m_videoManagement = 0;
    }
    int result = lmgrHMIDisconnect();
    if (result) {
        trace.error(sDisconnectFailed, lmgrErrorNames[result]);
        requestsFailed();
    }
}
