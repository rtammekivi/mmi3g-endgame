/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CGSNavDescriptionC1ERK12CNavLocation=0x08343194 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN12CNavLocationD2Ev=0x080ff20c _ZN15CGSNavCurrentLDC1EP18CGSNavCommandOwner=0x08dc8550 _ZN18CGSNavCommandGroupC1Ev=0x08dc6e6c _ZN19CGSNavCurrentLDDataC2Ev=0x08dc5e4c _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN20CGSNavCommandTriggerC1Ev=0x08db7068 _ZN20CGSNavRegionLocationC1ERK12CNavLocation=0x08dc6a70 _ZN21CGSNavCurrentLDEventsC1EP15CGSNavCurrentLD=0x08dc7004 _ZN22CGSNavCurrentLDCommandC1EP18CGSNavCommandOwner=0x08dc69f0 _ZN22CGSNavFilteredLocationC1Ev=0x08dc6a58 _ZN24CGSNavCurrentLDAppEventsC1EP15CGSNavCurrentLD=0x08dc7268 _ZN24CGSNavTownDetailLocationC1ERK12CNavLocation=0x08dc6aac _ZN26CGSNavCurrentLDStepCommandC1EP18CGSNavCommandOwner=0x08dafeac _ZN28CGSNavCurrentLDFinishCommandC1EP18CGSNavCommandOwner=0x08dc6988 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavCurrentLD.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0fa6c");
extern const char emptyText[] __asm__("s_098514cc");
extern const char clearText[] __asm__("s_098515e0");
extern const char updateText[] __asm__("s_098515fc");
extern const char carPositionText[] __asm__("s_09851630");
extern const char routeFormat[] __asm__("s_09851658");
extern const char useCurrentText[] __asm__("s_09851684");
extern const GSNavCurrentLDCallback detailsCallback __asm__("d_09851570");
extern const GSNavCurrentLDCallback phonemeCallback __asm__("d_09851578");
extern const GSNavCurrentLDCallback countryCallback __asm__("d_09851580");
extern const GSNavCurrentLDCallback navigableCallback __asm__("d_09851588");
extern const GSNavCurrentLDCallback distributeCallback __asm__("d_09851590");
extern const GSNavCurrentLDCallback attachCallback __asm__("d_09851598");
extern const GSNavCurrentLDCallback poiCallback __asm__("d_098515a0");
extern const GSNavCurrentLDCallback liCallback __asm__("d_098515a8");
extern const GSNavCurrentLDCallback riCallback __asm__("d_098515b0");
extern const GSNavCurrentLDCallback positionCallback __asm__("d_098515b8");
extern const GSNavCurrentLDCallback routeCallback __asm__("d_098515c0");
extern const GSNavCurrentLDCallback setLocationCallback __asm__("d_098515c8");
extern const GSNavCurrentLDCallback currentCallback __asm__("d_098515d0");
extern const GSNavCurrentLDCallback transformationCallback __asm__("d_098515d8");
extern const GSNavCurrentLDCallback clearedCallback __asm__("d_098515f4");
extern const GSNavCurrentLDCallback updatedCallback __asm__("d_09851628");
extern const GSNavCurrentLDCallback carPositionCallback __asm__("d_09851648");
extern const GSNavCurrentLDCallback denotifyPositionCallback __asm__("d_09851650");
extern const GSNavCurrentLDCallback routeUpdatedCallback __asm__("d_09851674");
extern const GSNavCurrentLDCallback denotifyRouteCallback __asm__("d_0985167c");

CGSNavCurrentLD::CGSNavCurrentLD(CGSNavCommandOwner *owner)
    : m_finishCommand(&m_group), m_attachCommand(owner), m_notifyCommand(owner), m_countryCommand(&m_group), m_navigableCommand(&m_group),
      m_distributeCommand(&m_group), m_command(&m_group), m_proxy(0), m_appProxy(0), m_isComplete(0), m_index(-1), m_appEvents(this), m_events(this)
{
    m_countryCommand.connect(this, countryCallback, &m_finishCommand, 0);
    m_navigableCommand.connect(this, navigableCallback, &m_finishCommand, 0);
    m_distributeCommand.connect(this, distributeCallback, &m_finishCommand, 0);
    m_attachCommand.connect(this, attachCallback, 0, 0);
    m_locationChanged.setCommand(&m_distributeCommand);
    m_countryCommand.setRequest(0);
    m_navigableCommand.setRequest(1);
    m_distributeCommand.setRequest(2);
    m_command.setRequest(3);
    m_events.connect(0xc000003e, poiCallback);
    m_events.connect(0xc0000010, liCallback);
    m_events.connect(0xc0000033, riCallback);
    m_events.connect(0xc000001c, positionCallback);
    m_events.connect(0xc0000009, routeCallback);
    m_events.connect(0x80000009, setLocationCallback);
    m_events.connect(0x80000001, currentCallback);
    m_appEvents.connect(0x80000003, detailsCallback);
    m_appEvents.connect(0x8000000a, transformationCallback);
}

void CGSNavCurrentLD::getPhoneme(int criterion)
{
    CHBTrace trace(&traceInfo);
    CGSNavTownDetailLocation location(m_location);
    for (int i = location.size() - 1; i >= 0; i--) {
        if (location.entry(i).getCriterion() == criterion)
            i = -1;
        else
            location.removeAt(i);
    }
    if (location.size() > 0 && m_appProxy) {
        CHBString empty(emptyText);
        location.set(280, empty);
        m_appEvents.disconnect(0x80000003);
        m_appEvents.connect(0x80000003, phonemeCallback);
        m_appProxy->requestLI_GetDetails(m_appEvents.listener(0x80000003), location);
    } else {
        m_phoneme.set(CHBString(emptyText));
    }
}

void CGSNavCurrentLD::clearLocation()
{
    CHBTrace trace(&traceInfo);
    trace.info(clearText);
    m_group.clear();
    CGSNavRegionLocation region(m_detailLocation);
    m_isComplete = 1;
    m_command.connect(this, clearedCallback, &m_finishCommand, 0);
    CNavLocationDetails details(region, CHBString(emptyText));
    m_detailLocation = CGSNavDescription(region);
    m_location = m_detailLocation;
    m_locationChanged.notify();
    m_command.start();
}

void CGSNavCurrentLD::updateLocation(const CNavLocation *location)
{
    CHBTrace trace(&traceInfo);
    trace.info(updateText);
    m_group.clear();
    if (location) {
        m_command.connect(this, updatedCallback, &m_finishCommand, 0);
        m_location = *location;
        m_detailLocation = *location;
        m_countryCommand.start();
        m_navigableCommand.start();
        m_locationChanged.notify();
        m_command.start();
    } else {
        m_location.clear();
        m_isComplete = 0;
        m_isAppLDUpdated.set(0);
    }
}

void CGSNavCurrentLD::getCurrentCarPosLD()
{
    CHBTrace trace(&traceInfo);
    if (!m_proxy) {
        onCurrentCarPosGet();
        return;
    }
    trace.info(carPositionText);
    m_group.clear();
    m_command.connect(this, carPositionCallback, &m_finishCommand, 0);
    m_notifyCommand.connect(this, denotifyPositionCallback, 0, 0);
    m_notifyCommand.start();
    m_proxy->requestNotification(0xc000001c, m_events.listener(0xc000001c));
}

void CGSNavCurrentLD::getCurrentRouteLD(int mode, int index)
{
    CHBTrace trace(&traceInfo);
    trace.info(routeFormat, mode, index);
    m_index = index;
    m_group.clear();
    m_command.connect(this, routeUpdatedCallback, &m_finishCommand, 0);
    switch (mode) {
    case 2:
        responseLI_CurrentLD();
        onCurrentAppLDGet();
        break;
    case 3:
        responseRI_LocationDetails();
        onCurrentAppLDGet();
        break;
    case 4:
        if (!m_proxy) {
            onCurrentAppLDGet();
            return;
        }
        m_notifyCommand.connect(this, denotifyRouteCallback, 0, 0);
        m_notifyCommand.start();
        m_proxy->requestNotification(0xc0000009, m_events.listener(0xc0000009));
        break;
    default:
        trace.info(useCurrentText);
        if (m_detailLocation.isEmpty()) {
            onCurrentAppLDGet();
        } else {
            m_countryCommand.start();
            m_navigableCommand.start();
            m_command.start();
        }
        break;
    }
}
