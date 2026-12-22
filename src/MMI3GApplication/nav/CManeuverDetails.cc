/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverTimeC1Ev=0x08213d3c _ZN14CManeuverFlagsC1Ev=0x082022bc _ZN14CManeuverPointC1Ev=0x0820827c _ZN14CManeuverRoadsC1Ev=0x08209a08 _ZN14CManeuverSignsC1Ev=0x08229710 _ZN15CManeuverSpeechC1Ev=0x0821ed7c _ZN16CManeuverDetailsC1ERK13CManeuverTurn=0x0822246c memcpy=0x08049910 memset=0x0804b7cc */
#include "CManeuver.h"

class CManeuverSpeech {
public:
    CManeuverSpeech();
    ~CManeuverSpeech();
    void clear() __asm__("FUN_0821ea40");

private:
    int m_values[353];
};

class CManeuverFlags {
public:
    CManeuverFlags();
    void clear() __asm__("FUN_08202264");

private:
    int m_values[13];
};

class CManeuverTime {
public:
    CManeuverTime() __asm__("FUN_08213d3c");
    void clear() __asm__("FUN_08213cfc");

private:
    int m_values[7];
};

struct CManeuverLabel {
    char m_text[224];
};

struct CManeuverLane {
    char m_text[128];
    int m_kind;
    int m_value;
};

struct CManeuverLanes {
    CManeuverLane m_lanes[8];
    int m_count;
    int m_index;
};

class CManeuverDetails {
public:
    CManeuverDetails(const CManeuverTurn &turn);
    void clear() __asm__("FUN_08222268");

private:
    CManeuverTurn m_turn;
    int m_way;
    int m_nextWay;
    int m_labelCount;
    int m_exit;
    CManeuverLabel m_labels[8];
    CManeuverLabel m_name;
    CManeuverLabel m_nextName;
    char m_number[20];
    CManeuverLabel m_direction;
    CManeuverLabel m_nextDirection;
    CManeuverLanes m_lanes;
    int m_laneValue;
    short m_laneType;
    char m_hasLanes;
    int m_distance;
    int m_length;
    int m_angle;
    short m_type;
    int m_side;
    int m_roundabout;
    char m_isLast;
    int m_time;
    CManeuverRoads m_roads;
    int m_wayCount;
    int m_roadCount;
    int m_turnCount;
    int m_signCount;
    int m_laneCount;
    int m_exitCount;
    int m_tollCount;
    int m_ferryCount;
    CManeuverTime m_arrival;
    CManeuverTime m_departure;
    int m_country;
    CManeuverRoads m_nextRoads;
    int m_isMotorway;
    int m_isNextMotorway;
    CManeuverPoint m_position;
    CManeuverPoint m_startPoint;
    CManeuverPoint m_endPoint;
    CManeuverPoint m_entryPoint;
    CManeuverPoint m_exitPoint;
    CManeuverPoint m_turnPoint;
    CManeuverPoint m_signPoint;
    short m_pointType;
    int m_pointCount;
    int m_firstPoint;
    int m_lastPoint;
    char m_isValid;
    CManeuverSigns m_signs;
    int m_signType;
    CManeuverSpeech m_speech;
    int m_speechCount;
    int m_speechType;
    int m_speechDistance;
    int m_speechTime;
    CManeuverLabel m_speechText;
    int m_ways;
    int m_nextWays;
    int m_first;
    int m_last;
    int m_state;
    CManeuverFlags m_flags;
    int m_previous;
    int m_next;
};

void CManeuverDetails::clear()
{
    m_labelCount = 0;
    m_exit = -1;
    m_way = -1;
    m_nextWay = -1;
    m_name.m_text[0] = 0;
    m_nextName.m_text[0] = 0;
    m_number[0] = 0;
    m_direction.m_text[0] = 0;
    m_side = -1;
    m_roundabout = -1;
    m_nextDirection.m_text[0] = 0;
    for (unsigned int i = 0; i < 8; i++)
        m_labels[i].m_text[0] = 0;
    for (unsigned int i = 0; i < 8; i++)
        m_lanes.m_lanes[i].m_kind = 0;
    m_lanes.m_count = 0;
    m_lanes.m_index = 0;
    m_position.clear();
    m_startPoint.clear();
    m_endPoint.clear();
    m_entryPoint.clear();
    m_exitPoint.clear();
    m_turnPoint.clear();
    m_signPoint.clear();
    m_laneValue = 0;
    m_laneType = 0;
    m_hasLanes = 0;
    m_distance = 0;
    m_length = 0;
    m_angle = 0;
    m_type = 0;
    m_isLast = 0;
    m_time = 0;
    m_roads.clear();
    m_wayCount = 0;
    m_roadCount = 0;
    m_turnCount = 0;
    m_signCount = 0;
    m_laneCount = 0;
    m_exitCount = 0;
    m_tollCount = 0;
    m_ferryCount = 0;
    m_arrival.clear();
    m_departure.clear();
    m_country = 0;
    m_nextRoads.clear();
    m_isMotorway = 0;
    m_isNextMotorway = 0;
    m_pointType = 0;
    m_pointCount = 0;
    m_firstPoint = -1;
    m_lastPoint = -1;
    m_isValid = 0;
    m_signs.clear();
    m_speech.clear();
    m_speechCount = 0;
    m_speechType = 0;
    m_speechDistance = 0;
    m_speechTime = 0;
    m_speechText.m_text[0] = 0;
    m_ways = 0;
    m_nextWays = 0;
    m_last = 0;
    m_first = 0;
    m_flags.clear();
    m_previous = 0;
    m_next = 0;
}

CManeuverDetails::CManeuverDetails(const CManeuverTurn &turn)
    : m_turn(turn), m_way(0), m_nextWay(0), m_labelCount(0), m_exit(0), m_lanes(), m_laneValue(0), m_laneType(0),
      m_hasLanes(0), m_distance(0), m_length(0), m_angle(0), m_type(0), m_side(0), m_roundabout(0), m_isLast(0),
      m_time(0), m_wayCount(0), m_roadCount(0), m_turnCount(0), m_signCount(0), m_laneCount(0), m_exitCount(0),
      m_tollCount(0), m_ferryCount(0), m_country(0), m_isMotorway(0), m_isNextMotorway(0), m_pointType(0),
      m_pointCount(0), m_firstPoint(0), m_lastPoint(0), m_isValid(0), m_speechCount(0), m_speechType(0),
      m_speechDistance(0), m_speechTime(0), m_ways(0), m_nextWays(0), m_first(0), m_last(0), m_state(0),
      m_previous(0), m_next(0)
{
    clear();
}

