/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_isGuidanceActive[] __asm__("s_093f3d4c");
extern const char s_reachedDestinations[] __asm__("s_093f3d60");
extern const char s_currentRoute[] __asm__("s_093f3d74");
extern const char s_routeHandle[] __asm__("s_093f3d84");
extern const char s_cGNavAppRGSMCreated[] __asm__("s_093f3d90");
extern const char s_cGNavAppRGSMDestroyed[] __asm__("s_093f3d34");
extern const CHBTraceInfo traceStatemachineRG __asm__("d_09a6daec");

CGNavAppRGSM::CGNavAppRGSM(CGNavAppImpl *ctrl)
    : CGNavAppStateMachine(ctrl),
      m_isBootstrapped(0),
      m_isGuidanceActive(0, s_isGuidanceActive, m_ctrl->getPersistence(), 1),
      m_reachedDestinations(0, s_reachedDestinations, m_ctrl->getPersistence(), 1),
      m_currentRoute(CNavRoute(), s_currentRoute, m_ctrl->getPersistence(), 1),
      m_routeHandle(0, s_routeHandle, m_ctrl->getPersistence(), 1),
      m_signPostState(0),
      m_prepareState(0),
      m_preparedRouteHandle(0),
      m_ignoreRouteUpdate(1)
{
    CHBTrace trace(&traceStatemachineRG);
    m_ctrl->getNav()->requestNotification(0xc0000020, this);
    m_ctrl->getNav()->requestNotification(0xc0000001, this);
    m_ctrl->getNav()->requestNotification(0xc000000d, this);
    m_ctrl->getNav()->requestNotification(0xc0000005, this);
    m_ctrl->getNav()->requestNotification(0xc0000003, this);
    m_ctrl->getNav()->requestNotification(0xc0000014, this);
    m_ctrl->getNav()->requestNotification(0xc0000004, this);
    m_ctrl->getNav()->requestNotification(0xc0000039, this);
    m_ctrl->getNav()->requestNotification(0xc0000000, this);
    m_ctrl->getNav()->requestNotification(0xc0000026, this);
    m_ctrl->getNav()->requestNotification(0xc0000002, this);
    m_ctrl->getNav()->requestNotification(0xc0000010, this);
    m_ctrl->getNav()->requestNotification(0xc000000c, this);
    m_ctrl->getNav()->requestNotification(0xc0000043, this);
    m_ctrl->getNav()->requestNotification(0xc000003f, this);
    m_ctrl->getNav()->requestNotification(0xc000000b, this);
    m_ctrl->getNav()->requestNotification(0xc0000032, this);
    m_ctrl->getNav()->requestNotification(0xc0000033, this);
    m_ctrl->getNav()->requestNotification(0xc0000034, this);
    m_ctrl->getPersistence()->addClient(this);
    if (trace.isEnabled(64))
        trace.debug(s_cGNavAppRGSMCreated);
}

CGNavAppRGSM::~CGNavAppRGSM()
{
    CHBTrace trace(&traceStatemachineRG);
    m_ctrl->getNav()->cancelNotification(0xc0000020, this);
    m_ctrl->getNav()->cancelNotification(0xc0000001, this);
    m_ctrl->getNav()->cancelNotification(0xc000000d, this);
    m_ctrl->getNav()->cancelNotification(0xc0000005, this);
    m_ctrl->getNav()->cancelNotification(0xc0000003, this);
    m_ctrl->getNav()->cancelNotification(0xc0000014, this);
    m_ctrl->getNav()->cancelNotification(0xc0000004, this);
    m_ctrl->getNav()->cancelNotification(0xc0000039, this);
    m_ctrl->getNav()->cancelNotification(0xc0000000, this);
    m_ctrl->getNav()->cancelNotification(0xc0000026, this);
    m_ctrl->getNav()->cancelNotification(0xc0000002, this);
    m_ctrl->getNav()->cancelNotification(0xc0000010, this);
    m_ctrl->getNav()->cancelNotification(0xc000000c, this);
    m_ctrl->getNav()->cancelNotification(0xc0000043, this);
    m_ctrl->getNav()->cancelNotification(0xc000003f, this);
    if (m_ctrl->isRouteCalculationAvailable()) {
        m_ctrl->getNav()->cancelNotification(0xc0000034, this);
        m_ctrl->getNav()->cancelNotification(0xc0000035, this);
    } else {
        m_ctrl->getNav()->cancelNotification(0xc0000021, this);
    }
    m_ctrl->getNav()->cancelNotification(0xc000000b, this);
    m_ctrl->getNav()->cancelNotification(0xc0000032, this);
    m_ctrl->getNav()->cancelNotification(0xc0000033, this);
    if (trace.isEnabled(64))
        trace.debug(s_cGNavAppRGSMDestroyed);
}
