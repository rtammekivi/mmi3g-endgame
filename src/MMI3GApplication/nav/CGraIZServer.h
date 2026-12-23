#ifndef CGRAIZSERVER_H
#define CGRAIZSERVER_H

#include "CGraIZExpander.h"
#include "navPoint.h"

struct SGraIZManeuverPoint {
    SNavPoint m_point;
    int m_kind;
};

struct SGraIZGeoPoint {
    int m_longitude;
    int m_latitude;
};

struct SGraGeoPoint {
    int m_latitude;
    int m_longitude;
};

struct SGraIZSlot {
    int m_from;
    int m_to;
    int m_kind;
    unsigned short m_id;
    unsigned short m_index;
    SGraIZGeoPoint m_fromEnd;
    SGraIZGeoPoint m_toStart;
    SGraIZGeoPoint m_maneuver;
    SGraIZGeoPoint m_fromStart;
    SNavPoint m_point;
    SNavPoint m_center;
    unsigned short m_radius;
    unsigned int m_flags;
    unsigned char m_description[256];
    unsigned short m_descriptionSize;
};

struct SGraIZWay {
    int m_from;
    int m_to;
    SNavPoint m_point;
    int m_kind;
    int m_state;
    unsigned short m_flags;
    unsigned short m_id;
    int m_length;
    int m_distance;
    unsigned char m_description[255];
    unsigned char m_descriptionSize;
};

struct SGraIZWayList {
    unsigned short m_count;
    short m_state;
    SGraIZWay m_ways[8];
};

struct SGraManeuverEntry {
    int m_id;
    SGraGeoPoint m_maneuver;
    SGraGeoPoint m_from;
    SGraGeoPoint m_to;
    int m_distance;
    int m_nextDistance;
    unsigned int m_flags;
    int m_40;
};

struct SGraManeuver {
    int m_count;
    SGraManeuverEntry m_entries[8];
};

struct SGraManeuverArmsEntry {
    int m_id;
    SGraGeoPoint m_maneuver;
    SGraGeoPoint m_start;
    SGraGeoPoint m_from;
    SGraGeoPoint m_to;
    SGraGeoPoint m_center;
    int m_radius;
    int m_distance;
    int m_nextDistance;
    unsigned int m_flags;
};

struct SGraManeuverArms {
    int m_count;
    SGraManeuverArmsEntry m_entries[8];
};

struct SGraState {
    int m_id;
    int m_distance;
    int m_8;
    int m_way;
    int m_position;
    int m_direction;
};

class CGraIZServer {
public:
    enum { SlotCount = 8 };

    CGraIZServer() __asm__("FUN_08f2edf8");
    ~CGraIZServer() __asm__("FUN_08f2eef4");
    int findSlot(int way, int direction) const __asm__("FUN_08f2ef10");
    int findWays(unsigned short id, unsigned char count, int *from, int *to) const __asm__("FUN_08f2ef4c");
    int position(unsigned short id, SNavPoint *position) const __asm__("FUN_08f2efe4");
    const unsigned char *firstDescription(unsigned short id, unsigned short *size) __asm__("FUN_08f2f054");
    const unsigned char *nextDescription(unsigned short *size, unsigned short *id) __asm__("FUN_08f2f0e4");
    int points(unsigned short id, SGraIZManeuverPoint *points, unsigned char count) const __asm__("FUN_08f2f134");
    void fillManeuver(const SGraIZWay *ways, const SGraIZSlot *slot, SGraManeuverEntry *entry) const __asm__("FUN_08f2f1e8");
    void fillArms(const SGraIZWay *ways, const SGraIZSlot *slot, SGraManeuverArmsEntry *entry) const __asm__("FUN_08f2f2a4");
    int sendManeuvers(unsigned short first) __asm__("FUN_08f2f414");
    void measure(SGraIZSlot *slot) __asm__("FUN_08f2f4e8");
    void measureArms(SGraIZSlot *slot) __asm__("FUN_08f2f5e4");
    int fillSlot(const SGraIZWay *way, CGraIZRoute *route, unsigned short index, unsigned short slot) __asm__("FUN_08f2f99c");
    int setWays(const SGraIZWayList *ways) __asm__("FUN_08f2fba8");
    int sendPosition() __asm__("FUN_08f2fea4");
    CGraIZRouteExpander *expander() { return &m_expander; }

private:
    SGraIZSlot m_slots[SlotCount];
    CGraIZRouteExpander m_expander;
    short m_next;
    unsigned short m_first;
    unsigned short m_count;
    unsigned short m_lastId;
    SGraManeuver m_maneuver;
    SGraManeuverArms m_arms;
    int m_startDistance;
    int m_distance;
    int m_sendTime;
    short m_id;
    SGraState m_state;
    SGraState m_armState;
    int m_way;
    SGraIZWayList m_ways;
    int m_isCleared;
    unsigned short m_descriptionIndex;
};

#endif
