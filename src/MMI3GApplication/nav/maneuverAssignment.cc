/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
struct SManeuverPlace {
    int m_0[5];
};

struct SManeuverTimes {
    int m_0[6];
};

struct SManeuverTwid {
    int m_id;
    int m_direction;
};

struct SManeuverLane {
    short m_0;
    char m_2;
    char m_direction;
};

struct SManeuverLanes {
    int m_0[209];
};

struct SManeuverTurn {
    int m_0[7];
};

struct SManeuverSymbols {
    int m_0[290];
};

struct SManeuverDistance {
    int m_value;
};

struct SManeuverPart {
    int m_0[14];
};

class CManeuverRoute {
public:
    CManeuverRoute &operator=(const CManeuverRoute &other) __asm__("FUN_0829dac0");

    int m_0[60];
};

class CManeuverStreets {
public:
    CManeuverStreets &operator=(const CManeuverStreets &other) __asm__("FUN_0821eb28");

    int m_0[86];
};

class CNextStreet {
public:
    CNextStreet &operator=(const CNextStreet &other) __asm__("FUN_0829db28");

    int m_0[69];
};

class CPreviousStreet {
public:
    CPreviousStreet &operator=(const CPreviousStreet &other) __asm__("FUN_0829db78");

    int m_0[66];
};

struct SManeuver {
    SManeuver &operator=(const SManeuver &other) __asm__("FUN_0829dbb0");

    SManeuverPlace m_place;
    char m_20;
    char m_21;
    SManeuverTimes m_times;
    CManeuverRoute m_route;
    CManeuverStreets m_streets;
    char m_isReal;
    int m_attributes;
    int m_640;
    int m_644;
    int m_phase;
    int m_652;
    short m_laneCount;
    char m_658;
    short m_id;
    SManeuverLane m_lane;
    SManeuverLanes m_lanes;
    SManeuverTurn m_turn;
    CNextStreet m_next;
    SManeuverTwid m_way;
    CPreviousStreet m_previous;
    SManeuverSymbols m_symbols;
    SManeuverDistance m_announced;
    char m_3244;
    int m_first;
    int m_3252;
    int m_3256;
    int m_3260;
    SManeuverPart m_from;
    int m_3320;
    int m_start;
    int m_last;
    SManeuverPart m_to;
    SManeuverTwid m_exit;
    int m_exitDistance;
};

SManeuver &SManeuver::operator=(const SManeuver &other)
{
    m_place = other.m_place;
    m_20 = other.m_20;
    m_21 = other.m_21;
    m_times = other.m_times;
    m_route = other.m_route;
    m_streets = other.m_streets;
    m_isReal = other.m_isReal;
    m_attributes = other.m_attributes;
    m_640 = other.m_640;
    m_644 = other.m_644;
    m_phase = other.m_phase;
    m_652 = other.m_652;
    m_laneCount = other.m_laneCount;
    m_658 = other.m_658;
    m_id = other.m_id;
    m_lane = other.m_lane;
    m_lanes = other.m_lanes;
    m_turn = other.m_turn;
    m_next = other.m_next;
    m_way = other.m_way;
    m_previous = other.m_previous;
    m_symbols = other.m_symbols;
    m_announced = other.m_announced;
    m_3244 = other.m_3244;
    m_first = other.m_first;
    m_3252 = other.m_3252;
    m_3256 = other.m_3256;
    m_3260 = other.m_3260;
    m_from = other.m_from;
    m_3320 = other.m_3320;
    m_start = other.m_start;
    m_last = other.m_last;
    m_to = other.m_to;
    m_exit = other.m_exit;
    m_exitDistance = other.m_exitDistance;
    return *this;
}
