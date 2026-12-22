/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CDisplayManagementDevCtrlC1Ev=0x085ec0fc _ZTV25CDisplayManagementDevCtrl=0x095951f4 _ZdlPv=0x0807e414 _ZN29CDisplayManagementDevCtrlBaseC2Ev=0x08075388 _ZN29CDisplayManagementDevCtrlBaseD2Ev=0x080753b4 _ZN29CSPHDisplayManagementCtrlStubC2Ev=0x085f44c0 _ZN29CSPHDisplayManagementCtrlStubD2Ev=0x085f44ec _ZN21CDisplayTimerListenerC2Ev=0x0808581c _ZN21CDisplayTimerListenerD2Ev=0x080857fc _ZN21CDisplayTimerConsumerC2Ev=0x0876c280 _ZN21CDisplayTimerConsumerD2Ev=0x0876c2a4 _ZN24CVideoManagementConsumerC2Ev=0x0847e948 _ZN24CVideoManagementConsumerD2Ev=0x0847e96c _ZN21CIOControllerConsumerC2Ev=0x080b44a4 _ZN21CIOControllerConsumerD2Ev=0x080b43a4 _ZN17CScreenshotThreadC1Ev=0x085efed8 _ZN17CScreenshotThreadD1Ev=0x085eff30 _ZN12CDisplayableC1E13DisplayableID=0x085ef3e8 _ZN12CDisplayableD1Ev=0x085eef68 _ZN8CDisplayC1ERKi=0x085ef8f0 _ZN8CDisplayD1Ev=0x085ef9c0 _ZN15CDisplayContextC1ERKi=0x085edb3c _ZN15CDisplayContextD1Ev=0x085edafc _ZN15CDisplayableMapC1Ev=0x085e80a8 _ZN15CDisplayableMapD1Ev=0x085e79a4 _ZN11CDisplayMapC1Ev=0x085e8148 _ZN11CDisplayMapD1Ev=0x085e7974 _ZN18CDisplayContextMapC1Ev=0x085e81cc _ZN18CDisplayContextMapD1Ev=0x085e79d4 _ZN14CHBTimerHandleC1EP21CDisplayTimerListener=0x08094968 _ZN14CHBTimerHandleD1Ev=0x08094ab4 _ZN14CContextSwitchC1Ev=0x085e6ba4 _ZN14CContextSwitchD1Ev=0x085e67f0 _ZN12CDisplayFadeC1Ehciii13DisplayableIDj=0x085e67a0 _ZN8CHBMutexD1Ev=0x08084844 _ZN14CHBTimerHandlenwEj=0x0807e738 */
#include "CDisplayManagementDevCtrl.h"

enum { SPLASH_CONTEXT = 99 };
enum { ALL_NOTIFICATIONS = 0xffffffff, VIDEO_NOTIFICATIONS = 0xc0000000 };

void hbAssertFailed(int line, const char *file, const char *message) __asm__("FUN_0807eea8");
int lmgrHMIConnect() __asm__("FUN_08513358");
CIOControllerLogDev *createIOController(int instance, CIOControllerConsumer *consumer, int options) __asm__("FUN_084dff14");
COnOffDevCtrlProxy *createOnOffProxy(const char *name) __asm__("FUN_0876b654");
CVideoManagementDevCtrlProxy *createVideoManagementProxy(const char *name) __asm__("FUN_0847dc20");

extern const CHBTraceInfo traceConstructor __asm__("d_09ce24d8");
extern const int splashContext __asm__("d_09598810");
extern const char sFile[] __asm__("s_09595a6c");
extern const char sOnOff[] __asm__("s_09595c74");
extern const char sVideoManagement[] __asm__("s_09595cac");
extern const char sNoOnOff[] __asm__("s_09597048");
extern const char sNoVideoManagement[] __asm__("s_0959706c");
extern const char sConnectFailed[] __asm__("s_0959709c");
extern const char sAddContextFailed[] __asm__("s_095970e0");
extern const char sContextDeclared[] __asm__("s_09596f48");

static inline CHBTimerHandle *createTimer(CDisplayTimerListener *listener)
{
    return new CHBTimerHandle(listener);
}

CDisplayManagementDevCtrl::CDisplayManagementDevCtrl()
    : m_ioController(createIOController(1, this, 0)), m_onOff(createOnOffProxy(sOnOff)),
      m_videoManagement(createVideoManagementProxy(sVideoManagement)), m_videoManagementAvailable(0),
      m_ioControllerConnected(0), m_invalidDisplayable(DISPLAYABLE_INVALID), m_invalidDisplay(-1), m_invalidContext(-1),
      m_fadeTimer(createTimer(this)), m_fade(0, 0, 0, 0, 0, DISPLAYABLE_INVALID, -1),
      m_switchTimer(createTimer(this)), m_pendingSink(0), m_pendingSource(0), m_switchStep(0)
{
    CHBTrace trace(&traceConstructor);
    if (!m_onOff)
        hbAssertFailed(181, sFile, sNoOnOff);
    m_onOff->requestNotification(ALL_NOTIFICATIONS, this);
    if (!m_videoManagement)
        hbAssertFailed(185, sFile, sNoVideoManagement);
    m_videoManagement->subscribe(VIDEO_NOTIFICATIONS, this);
    int result = lmgrHMIConnect();
    if (result) {
        trace.error(sConnectFailed, lmgrErrorNames[result]);
        requestsFailed();
    }
    for (DisplayID id = DISPLAY_MAIN; id <= DISPLAY_MAIN; id = DisplayID(id + 1)) {
        CDisplay display(id);
        display.setContext(-1);
        m_displays.insert(id, display);
    }
    for (DisplayableID id = DISPLAYABLE_HMI; id <= DISPLAYABLE_SIDE_VIEW_CAMERA; id = DisplayableID(id + 1)) {
        CDisplayable displayable(id);
        m_displayables.insert(id, displayable);
    }
    CDisplayable splashScreen(DISPLAYABLE_SPLASHSCREEN);
    m_displayables.insert(DISPLAYABLE_SPLASHSCREEN, splashScreen);
    CDisplayContext context(splashContext);
    context.add(getDisplayable(DISPLAYABLE_SPLASHSCREEN));
    context.add(getDisplayable(DISPLAYABLE_REAR_VIEW_CAMERA));
    if (!m_contexts.insert(splashContext, context))
        trace.error(sAddContextFailed, SPLASH_CONTEXT);
    else if (trace.isEnabled(64))
        trace.debug(sContextDeclared, SPLASH_CONTEXT, &getDisplayContext(splashContext));
}
