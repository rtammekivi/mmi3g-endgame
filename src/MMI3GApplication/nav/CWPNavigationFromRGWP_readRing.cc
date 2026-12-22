/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSNCWPNavigationImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76cb0");
extern const CHBTraceInfo traceCheckRingSpeicher __asm__("d_09a76cbc");
extern const char textDistanceToNextWaypointResult[] __asm__("s_09418060");
extern const char textDistanceToBaselineResult[] __asm__("s_09418090");
extern const char textDirectionToWaypointResult[] __asm__("s_094180bc");
extern const char textWaypointInfoResult[] __asm__("s_094180e8");
extern const char textNextWaypointInfoResult[] __asm__("s_0941810c");
extern const char textDistanceTimeToNextWaypointResult[] __asm__("s_09418134");
extern const char textDistanceTimeToFinalWaypointResult[] __asm__("s_09418168");
extern const char textDistanceTimeToWaypointResult[] __asm__("s_0941819c");
extern const char textTrackpointGuidanceInfoResult[] __asm__("s_094181cc");
extern const char textUnknown[] __asm__("s_094181fc");
extern const char textPeekError[] __asm__("s_0941824c");
extern const char textFound[] __asm__("s_09418284");
extern const char textNothingToDo[] __asm__("s_094182dc");

enum {
    ACR_WP_DISTANCETONEXTWAYPOINT_RESULT = 4013,
    ACR_WP_DISTANCETOBASELINE_RESULT = 4015,
    ACR_WP_DIRECTIONTOWAYPOINT_RESULT = 4017,
    ACR_WP_NEXTWAYPOINTINFO_RESULT = 4019,
    ACR_WP_DISTANCETIMETONEXTWAYPOINT_RESULT = 4021,
    ACR_WP_DISTANCETIMETOFINALWAYPOINT_RESULT = 4023,
    ACR_WP_DISTANCETIMETOWAYPOINT_RESULT = 4025,
    ACR_WP_WAYPOINTINFO_RESULT = 4027,
    ACR_WP_TRACKPOINTGUIDANCEINFO_RESULT = 4040
};

enum { MAX_MESSAGES = 8 };

void CWPNavigationFromRGWP::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = ringSpeicherRGWP.peekData(&size, 0);
    if (ringSpeicherRGWP.isReadOk() && message) {
        switch (message->m_auftragstyp) {
        case ACR_WP_DISTANCETONEXTWAYPOINT_RESULT:
            trace.info(textDistanceToNextWaypointResult);
            readDistanceToNextWaypoint(message);
            break;
        case ACR_WP_DISTANCETOBASELINE_RESULT:
            trace.info(textDistanceToBaselineResult);
            readDistanceToBaseline(message);
            break;
        case ACR_WP_DIRECTIONTOWAYPOINT_RESULT:
            trace.info(textDirectionToWaypointResult);
            readDirectionToWaypoint(message);
            break;
        case ACR_WP_WAYPOINTINFO_RESULT:
            trace.info(textWaypointInfoResult);
            readWaypointInfo(message);
            break;
        case ACR_WP_NEXTWAYPOINTINFO_RESULT:
            trace.info(textNextWaypointInfoResult);
            readNextWaypointInfo(message);
            break;
        case ACR_WP_DISTANCETIMETONEXTWAYPOINT_RESULT:
            trace.info(textDistanceTimeToNextWaypointResult);
            readDistanceTimeToNextWaypoint(message);
            break;
        case ACR_WP_DISTANCETIMETOFINALWAYPOINT_RESULT:
            trace.info(textDistanceTimeToFinalWaypointResult);
            readDistanceTimeToFinalWaypoint(message);
            break;
        case ACR_WP_DISTANCETIMETOWAYPOINT_RESULT:
            trace.info(textDistanceTimeToWaypointResult);
            break;
        case ACR_WP_TRACKPOINTGUIDANCEINFO_RESULT:
            trace.info(textTrackpointGuidanceInfoResult);
            readTrackpointGuidanceInfo(message);
            break;
        default:
            trace.info(textUnknown, message->m_auftragstyp, message->m_auftragsnummer);
            break;
        }
        ringSpeicherRGWP.readDone();
    }
}

void CWPNavigationFromRGWP::checkMessages()
{
    bool isOk = true;
    int count = 0;
    CHBTrace trace(&traceCheckRingSpeicher);
    while (ringSpeicherRGWP.isReadOk() && isOk && count < MAX_MESSAGES) {
        SNavCoreMessage message;
        int length = 0;
        if (ringSpeicherRGWP.peek(&message, sizeof(message), &length)) {
            trace.info(textPeekError);
            isOk = false;
        } else {
            int auftragstyp = message.m_auftragstyp;
            trace.info(textFound, auftragstyp, message.m_auftragsnummer);
            switch (auftragstyp) {
            case ACR_WP_DISTANCETONEXTWAYPOINT_RESULT:
            case ACR_WP_DISTANCETOBASELINE_RESULT:
            case ACR_WP_DIRECTIONTOWAYPOINT_RESULT:
            case ACR_WP_WAYPOINTINFO_RESULT:
            case ACR_WP_NEXTWAYPOINTINFO_RESULT:
            case ACR_WP_DISTANCETIMETONEXTWAYPOINT_RESULT:
            case ACR_WP_DISTANCETIMETOFINALWAYPOINT_RESULT:
            case ACR_WP_DISTANCETIMETOWAYPOINT_RESULT:
            case ACR_WP_TRACKPOINTGUIDANCEINFO_RESULT:
                readRing();
                break;
            default:
                trace.info(textNothingToDo);
                isOk = false;
                ringSpeicherRGWP.readDone();
                break;
            }
        }
        ++count;
    }
}
