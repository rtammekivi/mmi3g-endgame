/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavSubSysImpl.h"

extern const char daemonLoaded[] __asm__("s_09486300");
extern const char deviceLoaded[] __asm__("s_09486328");
extern const char notAvailable[] __asm__("s_0948634c");
extern const char startNavDeviceText[] __asm__("s_09486450");
extern const char statusControl[] __asm__("s_09486464");
extern const char positioning[] __asm__("s_0948647c");
extern const char locationInput[] __asm__("s_09486494");
extern const char speechOutput[] __asm__("s_094864ac");
extern const char sourceSink[] __asm__("s_094864c4");
extern const char routeGuidance[] __asm__("s_094864d8");
extern const char route[] __asm__("s_094864f0");
extern const char mapRouteDisplay[] __asm__("s_09486500");
extern const char intersectionZoom[] __asm__("s_0948651c");
extern const char navTrailMgt[] __asm__("s_09486538");
extern const char wpNavigation[] __asm__("s_09486550");
extern const char attentionPoints[] __asm__("s_09486568");
extern const char navigationSdtp[] __asm__("s_09486584");
extern const char navigationXmTmc[] __asm__("s_09486594");
extern const char navigationDabTmc[] __asm__("s_094865a4");
extern const char startNavigation[] __asm__("s_094865d8");
extern const char startedAfter[] __asm__("s_094865f0");
extern const char startedOnce[] __asm__("s_09486624");
extern const char operableAfterProcess[] __asm__("s_094861d8");
extern const char operableAfterNavigation[] __asm__("s_09486208");
extern const char stateChanged[] __asm__("s_094861bc");

extern const CHBTraceInfo traceInfo __asm__("d_09cd8b14");

void CNavSubSysImpl::updateStateOfOperation()
{
    int state = m_statusControl->m_selfTestResult;
    if (state != m_stateOfOperation) {
        m_logger.info(2, stateChanged, m_stateOfOperation, state);
        if (!m_wasOperable) {
            if (state == 2) {
                m_wasOperable = 1;
                int sinceProcess = navigationMilliseconds();
                int sinceNavigation = startupMilliseconds();
                m_logger.info(2, operableAfterProcess, sinceProcess);
                m_logger.info(2, operableAfterNavigation, sinceNavigation);
            }
        }
        m_stateOfOperation = state;
    }
}

void CNavSubSysImpl::onUpdate(const SNCUpdateEvent &event)
{
    switch (event.m_update.m_id) {
    case 0xc0000000:
        updateStateOfOperation();
        break;
    case 0xc0000007:
        updateDiskStatus();
        break;
    case 0xc0000008:
        updateDiskInsertStatus();
        break;
    }
}

void CNavSubSysImpl::loadComponent(int kind, const char *name, int isRequired)
{
    if (!name)
        return;
    int isLoaded = 0;
    switch (kind) {
    case DAEMON_INTERFACE:
        isLoaded = hbLoadDaemonInterface(name);
        m_logger.info(2, daemonLoaded, name);
        break;
    case MOST_DEVICE:
        isLoaded = hbNotifyService(name);
        m_logger.info(2, deviceLoaded, name);
        break;
    }
    if (!isLoaded) {
        if (isRequired)
            m_logger.fatal(2, notAvailable, name);
        else
            m_logger.info(2, notAvailable, name);
    }
}

void CNavSubSysImpl::startNavDevice()
{
    traceText(2, startNavDeviceText);
    loadComponent(MOST_DEVICE, statusControl, 1);
    loadComponent(MOST_DEVICE, positioning, 1);
    loadComponent(MOST_DEVICE, locationInput, 1);
    loadComponent(MOST_DEVICE, speechOutput, 1);
    loadComponent(MOST_DEVICE, sourceSink, 1);
    loadComponent(MOST_DEVICE, routeGuidance, 1);
    loadComponent(MOST_DEVICE, route, 1);
    loadComponent(MOST_DEVICE, mapRouteDisplay, 0);
    loadComponent(MOST_DEVICE, intersectionZoom, 0);
    loadComponent(MOST_DEVICE, navTrailMgt, 0);
    loadComponent(MOST_DEVICE, wpNavigation, 0);
    loadComponent(MOST_DEVICE, attentionPoints, 0);
    loadComponent(DAEMON_INTERFACE, navigationSdtp, 0);
    loadComponent(DAEMON_INTERFACE, navigationXmTmc, 0);
    loadComponent(DAEMON_INTERFACE, navigationDabTmc, 0);
    CNavSubSysImpl *client = this;
    registerPowerOnOff(0xc0000000, client);
    registerPowerOnOff(0xc0000001, client);
    registerStatusControl(0xc0000000, client);
    registerStatusControl(0xc0000007, client);
    registerStatusControl(0xc0000008, client);
}

void CNavSubSysImpl::requestStartNavigation()
{
    CHBTrace trace(&traceInfo);
    if (!m_isStarted) {
        traceText(2, startNavigation);
        traceText(2, getNavSubSystemConfiguration()->applicationName().c_str());
        setNavigationStartTime(0);
        int sinceProcess = navigationMilliseconds();
        int sinceNavigation = startupMilliseconds();
        if (m_isEnabled)
            startNavCore();
        int duration = sinceProcess - sinceNavigation;
        m_logger.info(2, startedAfter, duration);
        trace.info(startedAfter, duration);
        if (m_isEnabled) {
            startNavDevice();
            vf14();
            vf15();
            vf16();
        }
        vf17();
        vf18();
        setShutdownStatus(NAV_SHUTDOWN_NOT_OK);
        traceShutdownStatus();
        m_powerOnOff->requestPowerOn();
        m_isStarted = 1;
    } else {
        traceText(2, startedOnce);
    }
}
