/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavPositionC1Ev=0x08340410 _ZN12CNavPositionD1Ev=0x0834043a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationD1Ev=0x080ff20c _ZN6CRouteC1Ev=0x0833eed4 _ZN6CRouteD1Ev=0x0833edd4 _ZN12CDestinationC1Ev=0x08345418 _ZN12CDestinationD1Ev=0x08112304 _ZN16CRouteCostChangeC1Ev=0x08573ff4 _ZN16CRouteCostChangeD1Ev=0x0857401c */
#include "CSPHNavAudiNG3Impl.h"

class CConsoleArgument;
class CConsoleCommand;

void readArgument(const CConsoleCommand &command, const CConsoleArgument &argument, int *value)
    __asm__("FUN_0807c07c");
int setNotificationType() __asm__("FUN_08576fe8");

extern const CConsoleCommand notificationCommand __asm__("d_09ce08e4");
extern const CConsoleArgument notificationArgument __asm__("d_09ce08d4");
extern CSPHNavAudiNG3Impl *navAudiNG3 __asm__("d_09a37a64");
extern const CHBTraceInfo traceDestinations __asm__("d_09ce0a2c");
extern const CHBTraceInfo traceAcline __asm__("d_09ce0a5c");
extern const CHBTraceInfo traceGuidance __asm__("d_09ce099c");
extern const CHBTraceInfo traceRouteCosts __asm__("d_09ce0924");
extern const CHBTraceInfo traceState __asm__("d_09ce09a8");
extern const char noText[] __asm__("d_09564c30");
extern const char sCSPHNavAudiNG3ImplRequestDmRecentRoutesReplaceRouteIDITitleSRouteInThe[] __asm__("s_095653ac");
extern const char sS[] __asm__("d_09565410");
extern const char sCSPHNavAudiNG3ImplRequestDmRecentRoutesAddTitleSDestinationsInTheNextLine[] __asm__("s_09565414");
extern const char sCSPHNavAudiNG3ImplRequestDmLastDestinationsReplaceDestIDITitleSDestinationInThe[] __asm__("s_09565bb8");
extern const char sCSPHNavAudiNG3ImplRequestDmLastDestinationsAddTitleSDestinationInTheNextLine[] __asm__("s_09565c24");
extern const char sCSPHNavAudiNG3ImplSendAclineFromQueueSentS[] __asm__("s_09565cac");
extern const char sCSPHNavAudiNG3ImplSendAclineFromQueueNothingMoreToSend[] __asm__("s_09565cdc");
extern const char sCSPHNavAudiNG3ImplOnTurnListChange[] __asm__("s_09565d1c");
extern const char sIIS[] __asm__("s_09565d44");
extern const char sCSPHNavAudiNG3ImplSendSetRgCalculatedRoutesDDS[] __asm__("s_09565d50");
extern const char sCSPHNavAudiNG3ImplSendRouteCostChangeInformationS[] __asm__("s_095660d0");
extern const char sCSPHNavAudiNG3ImplCheckRCCIRcciInfoIsEmptyDoNotSend[] __asm__("s_0956610c");
extern const char sCSPHNavAudiNG3ImplSendAclineCommandIsQueuedS[] __asm__("s_09566164");
extern const char sZVPAR8I[] __asm__("s_09566198");
extern const char sZvPar8[] __asm__("s_095661a4");
extern const char sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeCOMPACT[] __asm__("s_095661ac");
extern const char sZvPar61[] __asm__("s_095661ec");
extern const char sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeCOMPLETE[] __asm__("s_095661f8");
extern const char sZvPar60[] __asm__("s_09566238");
extern const char sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeOFF[] __asm__("s_09566244");
extern const char sZvPar62[] __asm__("s_09566280");
extern const char sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeUnknownSettingCOMPACT[] __asm__("s_0956628c");
extern const char sCSPHNavAudiNG3ImplRequestLiGetCurrentState[] __asm__("s_0956650c");

void CSPHNavAudiNG3Impl::requestDmRecentRoutesReplace(const int &routeId,
                                                      const CRouteDescription &description,
                                                      const CHBString &title)
{
    CSPHNavAudiNG3Impl *self = this;
    int id = routeId;
    CRoute route;
    description.read(route);
    CHBTrace trace(&traceDestinations);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestDmRecentRoutesReplaceRouteIDITitleSRouteInThe,
                        routeId, title.c_str());
        for (unsigned char i = 0; i < route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sS, route.at(i).toString().c_str());
        }
    }
    CNavDevListener *listener = self;
    m_device->replaceRecentRoute(listener, id, route, title);
}

void CSPHNavAudiNG3Impl::requestDmRecentRoutesAdd(const CRouteDescription &description,
                                                  const CHBString &title)
{
    CSPHNavAudiNG3Impl *self = this;
    CRoute route;
    description.read(route);
    CHBTrace trace(&traceDestinations);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestDmRecentRoutesAddTitleSDestinationsInTheNextLine,
                        title.c_str());
        for (unsigned char i = 0; i < route.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sS, route.at(i).toString().c_str());
        }
    }
    CNavDevListener *listener = self;
    m_device->addRecentRoute(listener, route, title);
}

void CSPHNavAudiNG3Impl::requestDmLastDestinationsReplace(const int &destinationId,
                                                          const CDestinationDescription &description,
                                                          const CHBString &title)
{
    CSPHNavAudiNG3Impl *self = this;
    int id = destinationId;
    CDestination destination;
    description.read(destination);
    CHBTrace trace(&traceDestinations);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestDmLastDestinationsReplaceDestIDITitleSDestinationInThe,
                    destinationId, title.c_str());
    if (trace.isEnabled(64))
        trace.debug(sS, destination.toString().c_str());
    CNavDevListener *listener = self;
    m_device->replaceLastDestination(listener, id, destination, title);
}

void CSPHNavAudiNG3Impl::requestDmLastDestinationsAdd(const CDestinationDescription &description,
                                                      const CHBString &title)
{
    CSPHNavAudiNG3Impl *self = this;
    CDestination destination;
    description.read(destination);
    CHBTrace trace(&traceDestinations);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestDmLastDestinationsAddTitleSDestinationInTheNextLine,
                    title.c_str());
    if (trace.isEnabled(64))
        trace.debug(sS, destination.toString().c_str());
    CNavDevListener *listener = self;
    m_device->addLastDestination(listener, destination, title);
}

void CSPHNavAudiNG3Impl::sendAclineFromQueue()
{
    CHBTrace trace(&traceAcline);
    m_isAclineBusy = 0;
    if (m_aclineQueue.count()) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSendAclineFromQueueSentS, m_aclineQueue.at(0).c_str());
        CSPHNavAudiNG3Impl *self = this;
        CNavVoiceListener *listener = self;
        const CHBString &command = m_aclineQueue.at(0);
        m_voice->send(listener, command);
        m_aclineTimer.start(5000, 1);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplSendAclineFromQueueNothingMoreToSend);
        if (m_aclineTimer.isRunning())
            m_aclineTimer.stop();
    }
}

void CSPHNavAudiNG3Impl::onTurnListChange(const CTurnList &turns)
{
    CHBTrace trace(&traceGuidance);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplOnTurnListChange);
        for (unsigned short i = 0; i < turns.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sIIS, i + 1, turns.count(), turns.at(i).toString().c_str());
        }
    }
    updateTurnList(turns);
}

void CSPHNavAudiNG3Impl::sendSetRgCalculatedRoutes(const CCalculatedRouteList &routes)
{
    CHBTrace trace(&traceGuidance);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < routes.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplSendSetRgCalculatedRoutesDDS, i, routes.count(),
                            routes.at(i).toString().c_str());
        }
    }
    updateCalculatedRoutes(routes);
}

void CSPHNavAudiNG3Impl::updateDestination(const CRouteDescription &route)
{
    m_latitude = 0;
    m_longitude = 0;
    m_routeOptions = noText;
    if (route.m_count > route.m_current) {
        if (route.at(route.m_current).m_location.isValid()) {
            CNavPosition position;
            CLocation location;
            route.at(route.m_current).m_location.read(location);
            if (location.position(124, position)) {
                m_latitude = position.latitude();
                m_longitude = position.longitude();
            }
        }
        CHBString options = route.at(route.m_current).m_options.toString();
        m_routeOptions = options;
    }
}

void CSPHNavAudiNG3Impl::sendRouteCostChangeInformation()
{
    CHBTrace trace(&traceRouteCosts);
    if (!m_changedCosts.count())
        return;
    CRouteCostChange change;
    readRouteCosts(m_originalCosts, change.m_original);
    readRouteCosts(m_changedCosts, change.m_changed);
    change.m_distance = m_costDistance.value();
    change.m_startLongitude = m_changedCosts.at(0).m_start.longitude();
    change.m_endLongitude = m_changedCosts.at(0).m_end.longitude();
    change.m_startLatitude = m_changedCosts.at(0).m_start.latitude();
    change.m_endLatitude = m_changedCosts.at(0).m_end.latitude();
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendRouteCostChangeInformationS, change.toString().c_str());
    updateRouteCostChange(change);
    m_isCostListChanged = 0;
    m_isCostDistanceChanged = 0;
}

void CSPHNavAudiNG3Impl::checkRCCI()
{
    CHBTrace trace(&traceRouteCosts);
    if (!m_isCostListChanged || !m_isCostPositionChanged || !m_isCostDistanceChanged)
        return;
    if (!m_changedCosts.count()) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplCheckRCCIRcciInfoIsEmptyDoNotSend);
        return;
    }
    sendRouteCostChangeInformation();
}

void CSPHNavAudiNG3Impl::sendAclineCommand(const CHBString &command)
{
    int count = m_aclineQueue.count();
    m_aclineQueue.append(command);
    if (!count) {
        sendAclineFromQueue();
        return;
    }
    CHBTrace trace(&traceAcline);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplSendAclineCommandIsQueuedS, m_aclineQueue.at(0).c_str());
}

int setNotificationType()
{
    CHBString command;
    int type = 0;
    readArgument(notificationCommand, notificationArgument, &type);
    if (navAudiNG3) {
        if (type)
            command.format(sZVPAR8I, type);
        else
            command.format(sZvPar8);
        navAudiNG3->sendAclineCommand(command);
    }
    return 1;
}

void CSPHNavAudiNG3Impl::requestRgSetRouteGuidanceMode(const int &mode)
{
    CHBTrace trace(&traceState);
    CHBString command;
    if (mode == 0) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeCOMPACT);
        command = sZvPar61;
    } else if (mode == 1) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeCOMPLETE);
        command = sZvPar60;
    } else if (mode == 2) {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeOFF);
        command = sZvPar62;
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestRgSetRouteGuidanceModeUnknownSettingCOMPACT);
        command = sZvPar61;
    }
    m_guidanceMode = mode;
    sendAclineCommand(command);
    updateRouteGuidanceMode();
}

void CSPHNavAudiNG3Impl::requestLiGetCurrentState()
{
    CHBTrace trace(&traceState);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLiGetCurrentState);
    CLocation location;
    CLocation country;
    CLocation city;
    sendLiState(0, 0, noText, 0, location, country, city);
}

void CSPHNavAudiNG3Impl::sendSpellerUpdates(int speller, int isStateChanged, int isLocationChanged,
                                            int isListChanged, int isChanged)
{
    if (isStateChanged)
        sendLispState(speller);
    if (isLocationChanged) {
        CLocation location;
        CLocation country;
        CLocation city;
        sendLiState(speller, isChanged, noText, 0, location, country, city);
    }
    if (isListChanged)
        sendLispValueList(speller);
}
