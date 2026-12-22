/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CTrackpointGuidanceC1Ev=0x081de51c _ZN13CDistanceToGoC1Ev=0x081de576 _ZN20CLocationDescriptionC1Ev=0x08e3a9fc _ZN12CTimedLengthC1Ev=0x081de5ca _ZN14CRouteCountersC1Ev=0x081de62a _ZN17CWaypointDistanceC1Ev=0x081de68a _ZN18CWaypointDirectionC1Ev=0x081de6ee _ZN13CWaypointInfoC1Ev=0x081de748 _ZN21CWaypointDistanceTimeC1Ev=0x081de820 _ZN9CWaypointC1Ev=0x08e310a8 _ZN13CWaypointListC1Ev=0x08e30234 _ZN17CHBMessageAddressC1Ev=0x08defd08 __movstrSI12_i4=0x0804d180 _ZN18CWPNavigationStateC1ERKS_=0x081e0c10 */
#include "CHBMessageAddress.h"

#pragma interface

class CTrackpointGuidance {
public:
    CTrackpointGuidance();
    CTrackpointGuidance &operator=(const CTrackpointGuidance &other) __asm__("FUN_081de532");

private:
    int m_0[3];
};

class CDistanceToGo {
public:
    CDistanceToGo();
    CDistanceToGo &operator=(const CDistanceToGo &other) __asm__("FUN_081de58a");

private:
    int m_0[2];
};

class CLocationDescription {
public:
    CLocationDescription();
    void operator=(const CLocationDescription &other) __asm__("FUN_08e3abb0");

private:
    int m_0[14];
};

class CTimedLength {
public:
    CTimedLength();
    CTimedLength &operator=(const CTimedLength &other) __asm__("FUN_081de5e4");

private:
    int m_0[4];
};

class CRouteCounters {
public:
    CRouteCounters();
    CRouteCounters &operator=(const CRouteCounters &other) __asm__("FUN_081de642");

private:
    int m_0[4];
};

class CWaypointDistance {
public:
    CWaypointDistance();
    CWaypointDistance &operator=(const CWaypointDistance &other) __asm__("FUN_081de6a2");

private:
    int m_0[3];
};

class CWaypointDirection {
public:
    CWaypointDirection();
    CWaypointDirection &operator=(const CWaypointDirection &other) __asm__("FUN_081de704");

private:
    unsigned char m_0[4];
};

class CWaypointInfo {
public:
    CWaypointInfo();
    CWaypointInfo &operator=(const CWaypointInfo &other) __asm__("FUN_081de790");

private:
    int m_0[9];
};

class CWaypointDistanceTime {
public:
    CWaypointDistanceTime();
    CWaypointDistanceTime &operator=(const CWaypointDistanceTime &other) __asm__("FUN_081de844");

private:
    unsigned short m_0[5];
};

class CWaypoint {
public:
    CWaypoint();
    virtual ~CWaypoint();

private:
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    unsigned short m_24;
    int m_28;
};

class CWaypointList {
public:
    CWaypointList();
    CWaypointList &operator=(const CWaypointList &other) __asm__("FUN_081df8bc");

private:
    int m_0[277];
};

class CWPNavigationState {
public:
    CWPNavigationState(const CWPNavigationState &other);

private:
    CTrackpointGuidance m_trackpoint;
    CDistanceToGo m_distanceToGo;
    CLocationDescription m_location;
    CTimedLength m_length;
    CRouteCounters m_counters;
    CWaypointDistance m_distanceToWaypoint;
    CWaypointDistance m_distanceToBaseline;
    CWaypointDirection m_direction;
    CWaypointInfo m_waypoint;
    CWaypointInfo m_nextWaypoint;
    CWaypointDistanceTime m_timeToWaypoint;
    CWaypointDistanceTime m_timeToDestination;
    CHBMessageAddress m_client;
    unsigned char m_240;
    CWaypointList m_waypoints;
    CLocationDescription m_destination;
    int m_1408;
    int m_1412;
    int m_1416;
    int m_1420;
    unsigned char m_1424;
    unsigned short m_1426;
    unsigned short m_1428;
    unsigned short m_1430;
    int m_1432;
    CWaypointList m_passedWaypoints;
    unsigned short m_2544;
    CWaypoint m_position;
    CWaypointDistanceTime m_timeToPosition;
    unsigned short m_2590;
    unsigned short m_2592;
    unsigned short m_2594;
    unsigned short m_2596;
    unsigned short m_2598;
    int m_2600;
    int m_2604;
    int m_2608;
};

CWPNavigationState::CWPNavigationState(const CWPNavigationState &other)
{
    *this = other;
}
