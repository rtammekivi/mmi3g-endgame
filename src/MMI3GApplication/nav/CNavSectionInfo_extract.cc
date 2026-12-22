/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CGCoordinatesC1ERKiS1_=0x080c0750 _ZN13CGCoordinatesD1Ev=0x0834043a _ZN13CNavSignpostsC1Ei=0x08e34118 _ZN13CNavSignpostsD1Ev=0x08e34290 _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN14CNavTripStartsC1Ev=0x08e3a194 _ZN14CNavTripStartsD1Ev=0x08e3a204 _ZN20CGManeuverDescriptorC1Ehh=0x0833fb60 _ZN20CGManeuverDescriptorD1Ev=0x0833fb48 _ZN20CNavManeuverElementsC1Ei=0x08e37e58 _ZN20CNavManeuverElementsD1Ev=0x08e381ec _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavSectionInfo.h"

extern const char s_uTILExtractSectionDataInfosize[] __asm__("s_09847998");
extern const char s_uTILCopyEHRIInfoIdNodeType[] __asm__("s_098479c0");
extern const char s_uTILCopyEHRIInfoIdRouteType[] __asm__("s_098479e0");
extern const char s_uTILCopyEHRIInfoIdIdRouteHandle[] __asm__("s_09847a00");
extern const char s_uTILCopyEHRIInfoIdRouteAttributes[] __asm__("s_09847a24");
extern const char s_uTILCopyEHRIInfoIdStartEta[] __asm__("s_09847a4c");
extern const char s_uTILCopyEHRIInfoIdSectionStatus[] __asm__("s_09847a6c");
extern const char s_uTILCopyEHRIInfoIdEndTimeZoneTime[] __asm__("s_09847a94");
extern const char s_uTILCopyEHRIInfoIdMotorwayLength[] __asm__("s_09847abc");
extern const char s_uTILCopyEHRIInfoIdTollLength[] __asm__("s_09847ae4");
extern const char s_uTILCopyEHRIInfoIdTurnToInfo[] __asm__("s_09847b08");
extern const char s_uTILCopyEHRIInfoIdIntersectionInfo[] __asm__("s_09847b2c");
extern const char s_uTILCopyEHRIInfoIdStartVectorIndex[] __asm__("s_09847b54");
extern const char s_uTILCopyEHRIInfoIdEndVectorIndex[] __asm__("s_09847b7c");
extern const char s_uTILCopyEHRIInfoIdStartVectorIdDirection[] __asm__("s_09847ba4");
extern const char s_uTILCopyEHRIInfoIdEndVectorIdDirection[] __asm__("s_09847bd4");
extern const char s_uTILCopyEHRIInfoIdStartWGS84Position[] __asm__("s_09847c00");
extern const char s_uTILCopyEHRIInfoIdEndWGS84Position[] __asm__("s_09847c2c");
extern const char s_uTILCopyEHRIInfoIdBoundingBox[] __asm__("s_09847c54");
extern const char s_uTILCopyEHRIInfoIdWayChangeBoundingBox[] __asm__("s_09847c78");
extern const char s_uTILCopyEHRIInfoIdManeuverDescription[] __asm__("s_09847ca4");
extern const char s_uTILCopyEHRIInfoIdChangeIndicator[] __asm__("s_09847cd0");
extern const char s_uTILCopyEHRIInfoIdSignPostDescription[] __asm__("s_09847cf8");
extern const char s_sP[] __asm__("s_09847d24");
extern const char s_uTILCopyEHRIInfoIdAdditionalAttributes0x[] __asm__("s_09847d30");
extern const char s_uTILCopyEHRIInfoIdRouteDestinationType[] __asm__("s_09847d64");
extern const char s_uTILCopyEHRIInfoIdLocationDescription[] __asm__("s_09847d90");
extern const char s_lD[] __asm__("s_09847dbc");
extern const char s_uTILCopyEHRIInfoIdPoiOnRouteLocations[] __asm__("s_09847dc8");
extern const char s_noPoisInSegment[] __asm__("s_09847df4");
extern const char s_lD2[] __asm__("s_09847e0c");
extern const char s_uTILCopyEHRIInfoIdGTGuidedTourID[] __asm__("s_09847e18");
extern const char s_uTILCopyEHRIInfoIdGTInternalID[] __asm__("s_09847e40");
extern const char s_uTILCopyEHRIInfoIdRouteIsCyclic[] __asm__("s_09847e68");
extern const char s_uTILCopyEHRIInfoIdRouteAccess[] __asm__("s_09847e90");
extern const char s_uTILCopyEHRIInfoIdInformationFilePath[] __asm__("s_09847eb8");
extern const char s_uTILCopyEHRIInfoIdDestImportance[] __asm__("s_09847ee8");
extern const char s_uTILCopyEHRIInfoIdDestProperties[] __asm__("s_09847f10");
extern const char s_uTILCopyEHRIInfoIdDestHeading[] __asm__("s_09847f38");
extern const char s_uTILCopyEHRIInfoIdDestDirection[] __asm__("s_09847f60");
extern const CHBTraceInfo traceBaseCGNavDevUtilExtractSectionInfoData __asm__("d_09d0f758");

extern const char s_unsupportedInfoId[] __asm__("s_09847f88");

void extractSectionInfo(const CNavSectionInfo &info, const CGNavDevByteList &infoIds, CGRouteSegment &segment)
{
    CHBTrace trace(&traceBaseCGNavDevUtilExtractSectionInfoData);
    if (trace.isEnabled(64))
        trace.debug(s_uTILExtractSectionDataInfosize, infoIds.count());
    int routeType;
    int time = 0;
    int isStatusCopied = 0;
    int longitude = 0;
    int latitude = 0;
    int east = 0;
    int north = 0;
    unsigned char direction = 0;
    unsigned char angle = 0;
    CNavManeuverElements elements(16);
    int guidedTourId;
    int internalId;
    int isCyclic;
    int access;
    int importance;
    int properties;
    int heading;
    int destinationDirection;
    segment = CGRouteSegment();
    segment.m_id = info.segmentId();
    for (int i = 0; i < infoIds.count(); i++) {
        const int infoId = infoIds.at(i);
        switch (infoId) {
        case 33:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdNodeType);
            info.data().getStatus(infoId, segment.m_nodeType);
            break;
        case 13:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdRouteType);
            info.data().getRouteType(routeType);
            segment.m_routeType = routeType;
            break;
        case 128:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdIdRouteHandle);
            info.data().getStatus(infoId, segment.m_routeHandle);
            break;
        case 140:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdRouteAttributes);
            info.data().getStatus(infoId, segment.m_restrictions);
            break;
        case 15:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdStartEta);
            info.getEta(segment.m_eta, time);
            break;
        case 1:
        case 2:
        case 3:
        case 9:
        case 10:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdSectionStatus);
            if (!isStatusCopied) {
                info.getStatus(segment.m_street, segment.m_distance, segment.m_remainingDistance, segment.m_status, segment.m_isExpandable);
                isStatusCopied = 1;
            }
            break;
        case 32:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdEndTimeZoneTime);
            info.data().getStatus(infoId, segment.m_timeZone);
            break;
        case 37:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdMotorwayLength);
            info.data().getNumber(infoId, segment.m_motorwayMeters);
            break;
        case 38:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdTollLength);
            info.data().getNumber(infoId, segment.m_tollMeters);
            break;
        case 4:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdTurnToInfo);
            info.data().getTurnToStreet(segment.m_turnToStreet);
            break;
        case 11:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdIntersectionInfo);
            info.data().getIntersection(segment.m_intersection, 0);
            break;
        case 132:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdStartVectorIndex);
            info.data().getStatus(infoId, segment.m_country);
            break;
        case 133:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdEndVectorIndex);
            info.data().getStatus(infoId, segment.m_state);
            break;
        case 130:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdStartVectorIdDirection);
            info.data().getStatus(infoId, segment.m_language);
            break;
        case 131:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdEndVectorIdDirection);
            info.data().getStatus(infoId, segment.m_roadClass);
            break;
        case 20:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdStartWGS84Position);
            info.getPosition(infoId, longitude, latitude);
            segment.m_start = CGCoordinates(longitude, latitude);
            break;
        case 21:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdEndWGS84Position);
            info.getPosition(infoId, longitude, latitude);
            segment.m_end = CGCoordinates(longitude, latitude);
            break;
        case 22:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdBoundingBox);
            info.getBoundingBox(longitude, latitude, east, north);
            segment.m_southWest = CGCoordinates(longitude, latitude);
            segment.m_northEast = CGCoordinates(east, north);
            break;
        case 42:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdWayChangeBoundingBox);
            info.getWayChangeBoundingBox(longitude, latitude, east, north);
            segment.m_changeSouthWest = CGCoordinates(longitude, latitude);
            segment.m_changeNorthEast = CGCoordinates(east, north);
            break;
        case 19: {
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdManeuverDescription);
            info.getManeuver(direction, angle, elements);
            CGManeuverDescriptor maneuver(direction, angle);
            navManeuver(elements, maneuver);
            segment.m_maneuver = maneuver;
            break;
        }
        case 25:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdChangeIndicator);
            info.data().getNumber(infoId, segment.m_childCount);
            break;
        case 36: {
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdSignPostDescription);
            CNavSignposts signposts(16);
            info.data().getSignposts(signposts);
            segment.m_signPost = navSignpost(segment.m_signPost, signposts);
            if (trace.isEnabled(64))
                trace.debug(s_sP, segment.m_signPost.toString().c_str());
            break;
        }
        case 14:
            info.data().getAlternatives(segment.m_alternatives);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdAdditionalAttributes0x, segment.m_alternatives);
            break;
        case 45:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdRouteDestinationType);
            info.data().getStatus(infoId, segment.m_destinationType);
            break;
        case 6: {
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdLocationDescription);
            CNavTripStart start;
            CNavLocation location;
            info.data().getLocation(start);
            location = navLocation(location, start);
            if (trace.isEnabled(64))
                trace.debug(s_lD, location.toString().c_str());
            segment.m_location = location;
            break;
        }
        case 43:
        case 44: {
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdPoiOnRouteLocations);
            CNavTripStarts starts;
            if (infoIds.at(i) == 44)
                info.data().getPoisOnRoute(starts);
            else
                info.data().getPois(starts);
            CNavTripStart start;
            CNavLocation location;
            if (starts.count() == 0) {
                if (trace.isEnabled(64))
                    trace.debug(s_noPoisInSegment);
            }
            for (int j = 0; j < starts.count(); j++) {
                if (j == 0)
                    start = starts.first();
                else
                    start = starts.next();
                location = navLocation(location, start);
                if (trace.isEnabled(64))
                    trace.debug(s_lD2, j, location.toString().c_str());
                segment.m_pois.append(location);
            }
            break;
        }
        case 145:
            info.getNumber(infoId, guidedTourId);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdGTGuidedTourID, guidedTourId);
            segment.m_gdtId = guidedTourId;
            break;
        case 146:
            info.getNumber(infoId, internalId);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdGTInternalID, internalId);
            segment.m_gdtSubId = internalId;
            break;
        case 147:
            info.getNumber(infoId, isCyclic);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdRouteIsCyclic, isCyclic);
            segment.m_isCyclic = isCyclic;
            break;
        case 148:
            info.getNumber(infoId, access);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdRouteAccess, access);
            segment.m_access = access;
            break;
        case 149: {
            CHBString path;
            info.data().getText(infoId, path);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdInformationFilePath, path.c_str());
            segment.m_gdtPath = path;
            break;
        }
        case 150:
            info.getNumber(infoId, importance);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdDestImportance, importance);
            segment.m_importance = importance;
            break;
        case 151:
            info.getNumber(infoId, properties);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdDestProperties, properties);
            segment.m_properties = properties;
            break;
        case 152:
            info.getNumber(infoId, heading);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdDestHeading, heading);
            segment.m_heading = heading;
            break;
        case 153:
            info.getNumber(infoId, destinationDirection);
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdDestDirection, destinationDirection);
            segment.m_direction = destinationDirection;
            break;
        case 142:
            if (trace.isEnabled(64))
                trace.debug(s_uTILCopyEHRIInfoIdStartWGS84Position);
            info.getPosition(infoId, longitude, latitude);
            segment.m_destination = CGCoordinates(longitude, latitude);
            break;
        default:
            trace.warning(s_unsupportedInfoId, infoIds.at(i));
            break;
        }
    }
}
