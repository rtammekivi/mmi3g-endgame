/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSNCNavRouteGuidanceImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76868");
extern const CHBTraceInfo traceCheckRingSpeicher __asm__("d_09a76874");
extern const char textGuidanceActive[] __asm__("s_09414498");
extern const char textGuidanceMode[] __asm__("s_094144c0");
extern const char textGuidedRoute[] __asm__("s_094144e4");
extern const char textGuidanceStatus[] __asm__("s_09414508");
extern const char textDistanceToNextManeuver[] __asm__("s_09414530");
extern const char textNextManeuverDescriptor[] __asm__("s_0941455c");
extern const char textNextManeuverDescriptorAudiD3[] __asm__("s_09414588");
extern const char textNextManeuverTrigger[] __asm__("s_094145bc");
extern const char textRouteSummary[] __asm__("s_094145e4");
extern const char textEstimatedTravelTime[] __asm__("s_09414608");
extern const char textUnknown[] __asm__("s_09414644");
extern const char textPeekError[] __asm__("s_09414698");
extern const char textFound[] __asm__("s_094146d4");
extern const char textNothingToDo[] __asm__("s_0941472c");
extern const char textErrNr[] __asm__("s_09414768");

enum {
    ACR_RG_GUIDANCEACTIVERESULT = 213,
    ACR_RG_GUIDANCEMODERESULT = 214,
    ACR_RG_GUIDEDROUTERESULT = 215,
    ACR_RG_GUIDANCESTATUSRESULT = 216,
    ACR_RG_DISTANCETONEXTMANEUVERRESULT = 217,
    ACR_RG_NEXTMANEUVERDESCRIPTORRESULT = 230,
    ACR_RG_NEXTMANEUVERTRIGGERRESULT = 231,
    ACR_RG_NEXTMANEUVERDESCRIPTOR_AUDID3RESULT = 232,
    ACR_ROUTE_ROUTESUMMARYRESULT = 233,
    ACR_RG_ESTIMATEDTRAVELTIMERESULT = 234
};

enum { MAX_MESSAGES = 8 };

void CSNCNavRouteGuidanceImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = guidanceRingSpeicher.peekData(&size, 0);
    if (guidanceRingSpeicher.isReadOk() && message) {
        switch (message->m_auftragstyp) {
        case ACR_RG_GUIDANCEACTIVERESULT:
            trace.info(textGuidanceActive, ((const SGuidanceResult *)message)->m_value);
            readRG_GuidanceActive(message);
            break;
        case ACR_RG_GUIDANCEMODERESULT:
            trace.info(textGuidanceMode, ((const SGuidanceResult *)message)->m_value);
            readRG_GuidanceMode(message);
            break;
        case ACR_RG_GUIDEDROUTERESULT:
            trace.info(textGuidedRoute, ((const SGuidanceResult *)message)->m_value);
            readRG_GuidedRoute(message);
            break;
        case ACR_RG_GUIDANCESTATUSRESULT:
            trace.info(textGuidanceStatus, ((const SGuidanceResult *)message)->m_value);
            readRG_GuidanceStatus(message);
            break;
        case ACR_RG_DISTANCETONEXTMANEUVERRESULT:
            trace.info(textDistanceToNextManeuver);
            readRG_DistanceToNextManeuver(message);
            break;
        case ACR_RG_NEXTMANEUVERDESCRIPTORRESULT:
            trace.info(textNextManeuverDescriptor);
            readRG_NextManeuverDescriptor(message);
            break;
        case ACR_RG_NEXTMANEUVERDESCRIPTOR_AUDID3RESULT:
            trace.info(textNextManeuverDescriptorAudiD3);
            readRG_NextManeuverDescriptorAudiD3(message);
            break;
        case ACR_RG_NEXTMANEUVERTRIGGERRESULT:
            trace.info(textNextManeuverTrigger);
            readRG_NextManeuverTrigger(message);
            break;
        case ACR_ROUTE_ROUTESUMMARYRESULT:
            trace.info(textRouteSummary);
            readRoute_RouteSummary(message);
            break;
        case ACR_RG_ESTIMATEDTRAVELTIMERESULT:
            trace.info(textEstimatedTravelTime);
            readRG_EstimatedTravelTime(message);
            break;
        default:
            trace.info(textUnknown, message->m_auftragstyp, message->m_auftragsnummer);
            break;
        }
        guidanceRingSpeicher.readDone();
    }
}

void CSNCNavRouteGuidanceImpl::checkMessages()
{
    bool isOk = true;
    int count = 0;
    CHBTrace trace(&traceCheckRingSpeicher);
    while (guidanceRingSpeicher.isReadOk() && isOk && count < MAX_MESSAGES) {
        SGuidanceHeader buffer;
        SGuidanceHeader &message = buffer;
        int length = 0;
        if (guidanceRingSpeicher.peek(&message, sizeof(message), &length)) {
            trace.info(textPeekError);
            isOk = false;
        } else {
            int auftragstyp = message.m_auftragstyp;
            int error = message.m_error;
            trace.info(textFound, auftragstyp, message.m_auftragsnummer);
            if (!error) {
                switch (auftragstyp) {
                case ACR_RG_GUIDANCEACTIVERESULT:
                case ACR_RG_GUIDANCEMODERESULT:
                case ACR_RG_GUIDEDROUTERESULT:
                case ACR_RG_GUIDANCESTATUSRESULT:
                case ACR_RG_DISTANCETONEXTMANEUVERRESULT:
                case ACR_RG_NEXTMANEUVERDESCRIPTORRESULT:
                case ACR_RG_NEXTMANEUVERTRIGGERRESULT:
                case ACR_RG_NEXTMANEUVERDESCRIPTOR_AUDID3RESULT:
                case ACR_ROUTE_ROUTESUMMARYRESULT:
                case ACR_RG_ESTIMATEDTRAVELTIMERESULT:
                    readRing();
                    break;
                default:
                    trace.info(textNothingToDo);
                    guidanceRingSpeicher.readDone();
                    isOk = false;
                    break;
                }
            } else {
                trace.info(textErrNr, error);
            }
        }
        ++count;
    }
}
