/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN17CTrafficSubsystemC1EiiPvPFvS0_Ei=0x08da9e08 _ZN20CNavigationSubsystemC1EPviiiiiiiii=0x0814b5f0 _ZN15CRouteSubsystemC1EiiPvPFvS0_E=0x0814d7e4 _ZN14CNavMainDeviceC1EP16CDeviceContaineriiiiii=0x08dab934 _ZN15CNavRouteDeviceC1EP16CDeviceContaineriiiiii=0x08dabbc8 _ZN13CNavMapDeviceC1EP16CDeviceContaineriiiiii=0x08dab62c _ZN18CNavAppPersistenceC1ERK9CHBStringRKi=0x08f76410 _ZN21CNavPersistenceClientC1ERK9CHBStringP18CNavAppPersistencei=0x08334848 */
#include "CPNavAudiNG3App.h"

void routeCallback(void *context) __asm__("FUN_0814dbe8");

CSubsystemInterface *CNavigationAppConfig::createNavigationSubsystem(void *config)
{
    return new CNavigationSubsystem(config, 0, 1, 1, 1, 1, 0, 0, 0, 0);
}

CSubsystemInterface *CNavigationAppConfig::createRouteSubsystem(void *config)
{
    return new CRouteSubsystem(0, 50, config, routeCallback);
}
