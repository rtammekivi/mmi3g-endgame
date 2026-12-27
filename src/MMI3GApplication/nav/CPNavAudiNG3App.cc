/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN17CTrafficSubsystemC1EiiPvPFvS0_Ei=0x08da9e08 _ZN20CNavigationSubsystemC1EPviiiiiiiii=0x0814b5f0 _ZN15CRouteSubsystemC1EiiPvPFvS0_E=0x0814d7e4 _ZN14CNavMainDeviceC1EP16CDeviceContaineriiiiii=0x08dab934 _ZN15CNavRouteDeviceC1EP16CDeviceContaineriiiiii=0x08dabbc8 _ZN13CNavMapDeviceC1EP16CDeviceContaineriiiiii=0x08dab62c _ZN18CNavAppPersistenceC1ERK9CHBStringRKi=0x08f76410 _ZN21CNavPersistenceClientC1ERK9CHBStringP18CNavAppPersistencei=0x08334848 */
#include "CPNavAudiNG3App.h"

void trafficCallback(void *context) __asm__("FUN_08daa26c");
void routeCallback(void *context) __asm__("FUN_0814dbe8");
extern const char sCGNavAppPersistence[] __asm__("s_0956391c");
extern const char sNavAppCtrl[] __asm__("s_09563930");
extern const CHBTraceInfo traceAdrsm __asm__("d_09ce08c8");
extern const char s_resultNop[] __asm__("s_095639cc");
extern const char s_resultInvalid[] __asm__("s_09563a08");
extern const char s_resultDataInvalid[] __asm__("s_09563a48");
extern const char s_resultRequestError[] __asm__("s_09563a8c");
extern const char s_resultRequestBusy[] __asm__("s_09563ad4");
extern const char s_couldNotRead[] __asm__("s_09563b18");
extern const char s_receivedSpeaking[] __asm__("s_09563b44");

CSubsystemInterface *CPNavAudiNG3AppConfig::createTrafficSubsystem(void *config)
{
    return new CTrafficSubsystem(0, 20, config, trafficCallback, 0);
}

CSubsystemInterface *CPNavAudiNG3AppConfig::createNavigationSubsystem(void *config)
{
    return new CNavigationSubsystem(config, 0, 1, 0, 1, 1, 0, 0, 0, 0);
}

inline CNavPersistenceClient *createPersistenceClient(const CHBString &name, const CHBString &ctrlName, const int &version)
{
    return new CNavPersistenceClient(name, new CNavAppPersistence(ctrlName, version), 1);
}

CNavPersistenceClient *CPNavAudiNG3AppConfig::createPersistence()
{
    CNavPersistenceClient *client = createPersistenceClient(CHBString(sCGNavAppPersistence), CHBString(sNavAppCtrl), 3);
    client->activate(1);
    return client;
}

CSubsystemInterface *CPNavAudiNG3AppConfig::createRouteSubsystem(void *config)
{
    return new CRouteSubsystem(0, 20, config, routeCallback);
}

void CPNavAudiNG3AppConfig::createDevices(CDeviceContainer *container)
{
    container->add(new CNavMainDevice(container, 0, 0, 0, 0, 0, 0));
    container->add(new CNavRouteDevice(container, 0, 0, 0, 0, 0, 0));
    container->add(new CNavMapDevice(container, 4, 0, 0, 0, 1, 0));
}

void CPNavAudiNG3AppADRSM::processEvent(const CNavAppEvent &event)
{
    CHBTrace trace(&traceAdrsm);
    if (event.m_id == 0xc0000008) {
        switch (event.m_result) {
        case 0:
            trace.warning(s_resultNop);
            break;
        case 513:
            trace.warning(s_resultInvalid);
            break;
        case 515:
            trace.warning(s_resultDataInvalid);
            break;
        case 516:
            trace.warning(s_resultRequestError);
            break;
        case 517:
            trace.warning(s_resultRequestBusy);
            break;
        default:
            break;
        }
        int status;
        int speaking = m_listener->state()->getSpeaking(status);
        if (status != 2)
            trace.warning(s_couldNotRead);
        if (status == 2) {
            if (trace.isEnabled(64))
                trace.debug(s_receivedSpeaking, speaking);
            m_listener->setSpeaking(speaking);
        }
    }
}
