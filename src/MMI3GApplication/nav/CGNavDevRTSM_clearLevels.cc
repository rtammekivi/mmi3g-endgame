/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdC1ERKS_=0x081b034c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGRouteTreeNodeC1ERK14CGRouteSegmenti=0x08d87884 _ZN21CGRouteTrailCollectorC1Ev=0x08d86b6c _ZN21CGRouteTrailCollectorD1Ev=0x08d6946c _ZN27CGRouteDestinationCollectorC1Ev=0x08d86bc8 _ZN27CGRouteDestinationCollectorD1Ev=0x08d6c838 _ZN23CGRouteUnexpandedFinderC1Ei=0x08d86234 _ZN23CGRouteUnexpandedFinderD1Ev=0x08d6b7e4 _ZN17CGRouteNodeFinderC1ERK11CGSegmentId=0x08d86188 _ZN17CGRouteNodeFinderD1Ev=0x08d68b90 _ZN21CGRouteDistanceFinderC1Ei=0x08d863e4 _ZN21CGRouteDistanceFinderD1Ev=0x08d6b804 _ZN30CGRouteActualDestinationFinderC1Ei=0x08d86274 _ZN30CGRouteActualDestinationFinderD1Ev=0x08d6b9d0 _ZN7CHBListIP15CGRouteTreeNodeEixEi=0x0805f3e4 _ZN7CHBListIP15CGRouteTreeNodeE6removeEii=0x080772e0 _ZN7CHBListI11CGSegmentIdEixEi=0x08d36dc0 _ZN7CHBListI11CGSegmentIdE6removeEii=0x08d38cd0 _ZN13CGCoordinatesC1ERKiS1_=0x080c0750 _ZN13CGCoordinatesD1Ev=0x0834043a _ZN17CGRouteLevel3ListC1Ev=0x08d85154 _ZN16CGRouteLevelListC1Ei=0x08d85424 _ZN19CGRouteLevel3FinderC1Ev=0x08d86294 _ZN19CGRouteLevel3FinderD1Ev=0x08d6b6cc _ZN18CGRouteLevelFinderC1Ei=0x08d8632c _ZN18CGRouteLevelFinderD1Ev=0x08d6b6ac _ZN15CGRouteTreeNodeD1Ev=0x08d878cc _ZN23CGRouteSectionCollectorC1Ev=0x08d86aa4 _ZN23CGRouteSectionCollectorD1Ev=0x08d6cc78 _ZN22CGRouteStreetCollectorC1Ei=0x08d86a6c _ZN22CGRouteStreetCollectorD1Ev=0x08d6cca8 _ZN21CGRouteUnloadedFinderC1Ei=0x08d86254 _ZN21CGRouteUnloadedFinderD1Ev=0x08d6b7c4 _ZN17CGRouteTreeDumperC1Ev=0x08d85e2c _ZN17CGRouteTreeDumperD1Ev=0x08d85e84 */
#include "CGNavDevRTSM_lists.h"

enum {
    ATTRIBUTE_STREET = 1,
    ATTRIBUTE_DISTANCE = 2,
    ATTRIBUTE_REMAINING_DISTANCE = 3,
    ATTRIBUTE_TURN_TO_STREET = 4,
    ATTRIBUTE_STATUS = 9,
    ATTRIBUTE_EXPANDABLE = 10,
    ATTRIBUTE_INTERSECTION = 11,
    ATTRIBUTE_ROUTE_TYPE = 13,
    ATTRIBUTE_ETA = 15,
    ATTRIBUTE_MANEUVER = 19,
    ATTRIBUTE_START = 20,
    ATTRIBUTE_END = 21,
    ATTRIBUTE_BOUNDING_BOX = 22,
    ATTRIBUTE_TIME_ZONE = 32,
    ATTRIBUTE_NODE_TYPE = 33,
    ATTRIBUTE_ICON = 35,
    ATTRIBUTE_ROUTE_HANDLE = 128,
    ATTRIBUTE_LANGUAGE = 130,
    ATTRIBUTE_ROAD_CLASS = 131,
    ATTRIBUTE_COUNTRY = 132,
    ATTRIBUTE_STATE = 133,
    ATTRIBUTE_RESTRICTIONS = 140
};

void CGNavDevRTSM::clearLevels(int level)
{
    m_attributes.clear();
    switch (level) {
    case -1:
        m_attributes.append(ATTRIBUTE_EXPANDABLE);
        break;
    case 0:
        m_attributes.append(ATTRIBUTE_NODE_TYPE);
        m_attributes.append(ATTRIBUTE_EXPANDABLE);
        m_attributes.append(ATTRIBUTE_ROUTE_TYPE);
        m_attributes.append(ATTRIBUTE_ROUTE_HANDLE);
        break;
    case 1:
        m_attributes.append(ATTRIBUTE_NODE_TYPE);
        m_attributes.append(ATTRIBUTE_EXPANDABLE);
        m_attributes.append(ATTRIBUTE_ROUTE_TYPE);
        m_attributes.append(ATTRIBUTE_ROUTE_HANDLE);
        m_attributes.append(ATTRIBUTE_RESTRICTIONS);
        m_attributes.append(ATTRIBUTE_ICON);
        m_attributes.append(ATTRIBUTE_ETA);
        m_attributes.append(ATTRIBUTE_STREET);
        m_attributes.append(ATTRIBUTE_DISTANCE);
        m_attributes.append(ATTRIBUTE_STATUS);
        m_attributes.append(ATTRIBUTE_TIME_ZONE);
        m_attributes.append(ATTRIBUTE_START);
        m_attributes.append(ATTRIBUTE_END);
        break;
    case 3:
        m_attributes.append(ATTRIBUTE_NODE_TYPE);
        m_attributes.append(ATTRIBUTE_EXPANDABLE);
        m_attributes.append(ATTRIBUTE_ROUTE_TYPE);
        m_attributes.append(ATTRIBUTE_ROUTE_HANDLE);
        m_attributes.append(ATTRIBUTE_RESTRICTIONS);
        m_attributes.append(ATTRIBUTE_ETA);
        m_attributes.append(ATTRIBUTE_STREET);
        m_attributes.append(ATTRIBUTE_DISTANCE);
        m_attributes.append(ATTRIBUTE_TIME_ZONE);
        m_attributes.append(ATTRIBUTE_REMAINING_DISTANCE);
        m_attributes.append(ATTRIBUTE_COUNTRY);
        m_attributes.append(ATTRIBUTE_STATE);
        m_attributes.append(ATTRIBUTE_LANGUAGE);
        m_attributes.append(ATTRIBUTE_ROAD_CLASS);
        m_attributes.append(ATTRIBUTE_STATUS);
        m_attributes.append(ATTRIBUTE_START);
        m_attributes.append(ATTRIBUTE_END);
        break;
    case 4:
        m_attributes.append(ATTRIBUTE_NODE_TYPE);
        m_attributes.append(ATTRIBUTE_EXPANDABLE);
        m_attributes.append(ATTRIBUTE_ROUTE_TYPE);
        m_attributes.append(ATTRIBUTE_ROUTE_HANDLE);
        m_attributes.append(ATTRIBUTE_RESTRICTIONS);
        m_attributes.append(ATTRIBUTE_ETA);
        m_attributes.append(ATTRIBUTE_STREET);
        m_attributes.append(ATTRIBUTE_DISTANCE);
        m_attributes.append(ATTRIBUTE_TIME_ZONE);
        m_attributes.append(ATTRIBUTE_REMAINING_DISTANCE);
        m_attributes.append(ATTRIBUTE_INTERSECTION);
        m_attributes.append(ATTRIBUTE_COUNTRY);
        m_attributes.append(ATTRIBUTE_STATE);
        m_attributes.append(ATTRIBUTE_LANGUAGE);
        m_attributes.append(ATTRIBUTE_ROAD_CLASS);
        m_attributes.append(ATTRIBUTE_STATUS);
        m_attributes.append(ATTRIBUTE_START);
        m_attributes.append(ATTRIBUTE_END);
        break;
    default:
        m_attributes.append(ATTRIBUTE_NODE_TYPE);
        m_attributes.append(ATTRIBUTE_EXPANDABLE);
        m_attributes.append(ATTRIBUTE_ROUTE_TYPE);
        m_attributes.append(ATTRIBUTE_ROUTE_HANDLE);
        m_attributes.append(ATTRIBUTE_RESTRICTIONS);
        m_attributes.append(ATTRIBUTE_ETA);
        m_attributes.append(ATTRIBUTE_STREET);
        m_attributes.append(ATTRIBUTE_DISTANCE);
        m_attributes.append(ATTRIBUTE_TIME_ZONE);
        m_attributes.append(ATTRIBUTE_REMAINING_DISTANCE);
        m_attributes.append(ATTRIBUTE_TURN_TO_STREET);
        m_attributes.append(ATTRIBUTE_INTERSECTION);
        m_attributes.append(ATTRIBUTE_COUNTRY);
        m_attributes.append(ATTRIBUTE_STATE);
        m_attributes.append(ATTRIBUTE_LANGUAGE);
        m_attributes.append(ATTRIBUTE_ROAD_CLASS);
        m_attributes.append(ATTRIBUTE_STATUS);
        m_attributes.append(ATTRIBUTE_START);
        m_attributes.append(ATTRIBUTE_END);
        m_attributes.append(ATTRIBUTE_BOUNDING_BOX);
        m_attributes.append(ATTRIBUTE_MANEUVER);
        break;
    }
}
