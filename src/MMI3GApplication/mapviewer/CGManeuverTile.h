#ifndef CGMANEUVERTILE_H
#define CGMANEUVERTILE_H

#pragma interface

#include "CGIZPagedArray.h"

struct CGIZSegmentFlags {
    int direction() const __asm__("FUN_08d57d84");

    unsigned m_flags;
};

struct CGManeuverStreet {
    enum { Link = 2, Ramp = 3, SlipRoad = 5 };

    CGManeuverStreet();

    unsigned kind() const { return m_kind; }
    int isLink() const { return kind() == Link; }
    int isRamp() const { return kind() == Ramp; }
    unsigned restriction() const { return m_restriction; }
    int isTunnel() const { return m_isTunnel; }
    int isOneWay() const { return m_restriction == 1 || m_restriction == 2; }
    unsigned type() const { return m_type; }
    unsigned roadClass() const { return m_roadClass; }

    unsigned short m_firstNode;
    unsigned short m_lastNode;
    int m_segment;
    int m_segmentTile;
    unsigned short m_nextAtFirst;
    unsigned short m_nextAtLast;
    unsigned short m_10;
    unsigned char m_streetType;
    unsigned short m_firstLane;
    unsigned short m_angle;
    int m_isRepeated;
    short m_1c;
    unsigned m_1e_0 : 1;
    unsigned m_hasType : 1;
    unsigned m_1e_2 : 1;
    unsigned m_1e_3 : 1;
    unsigned m_isUsable : 1;
    unsigned m_1e_5 : 11;
    union {
        CGIZSegmentFlags m_flags;
        struct {
            unsigned m_directionAtLast : 1;
            unsigned m_directionAtFirst : 1;
            unsigned m_restriction : 2;
            unsigned m_type : 4;
            unsigned m_roadClass : 3;
            unsigned m_b : 1;
            unsigned m_kind : 2;
            unsigned m_connection : 3;
            unsigned m_17 : 4;
            unsigned m_isTunnel : 1;
            unsigned m_16 : 2;
            unsigned m_isDivided : 1;
            unsigned m_25 : 2;
            unsigned m_isManeuverStart : 1;
            unsigned m_isManeuverEnd : 1;
            unsigned m_isManeuverExit : 1;
            unsigned m_30 : 2;
        };
    };
};

struct CGManeuverNode {
    CGManeuverNode() : m_x(0), m_y(0), m_z(0), m_kind(0), m_5(0), m_6(0)
    {
        m_c = 0xffff;
        m_e = 0xffff;
    }

    int m_x;
    int m_y;
    int m_z;
    unsigned short m_c;
    unsigned short m_e;
    unsigned m_kind : 5;
    unsigned m_5 : 1;
    unsigned m_6 : 1;
    unsigned m_7 : 25;
};

struct CGManeuverConnections {
    CGManeuverConnections() : m_amount(0), m_20(0)
    {
        for (unsigned i = 0; i < 7; i++)
            m_amounts[i] = 0;
    }

    unsigned m_amounts[7];
    int m_amount;
    int m_20;
};

extern const CGManeuverStreet noStreet __asm__("d_09d0f364");

class CGManeuverSymbol {
public:
    enum { Exit = 11, Turn = 12, FirstFork = 15, FirstSplit = 17, Fork2 = 19, FirstTripleExit = 34, FirstDoubleExit = 40, Size = 38 };

    CGManeuverSymbol();
    int side() const __asm__("FUN_080cf5b2");

    unsigned m_type;
    unsigned m_directions;
    int m_8[5];
    unsigned m_amount;
    int m_20;
    unsigned short m_24;
};

class CGArrayReader;
struct CGManeuver;

struct CGManeuverPoint {
    int m_x;
    int m_y;
    unsigned short m_8;
    unsigned short m_a;
};

struct CGManeuverLanes {
    int m_0;
    int m_before;
    int m_after;
    int m_removed;
};

struct CGManeuverTile {
    enum { ManeuverAmount = 2, NoManeuver = 255 };

    CGManeuverTile();
    ~CGManeuverTile();
    void clear() __asm__("FUN_08d57b80");
    int isLoaded() const { return m_isLoaded; }
    int hasManeuver(int id) const
    {
        for (int i = m_maneuverAmount - 1; i >= 0; i--) {
            if ((unsigned char)m_maneuvers[i] == (unsigned char)id)
                return 1;
        }
        return 0;
    }
    unsigned char findManeuver(unsigned short id) const
    {
        unsigned char index = NoManeuver;
        int i;
        for (i = m_maneuverAmount - 1; i >= 0; i--) {
            if ((unsigned char)m_maneuvers[i] == (unsigned char)id)
                break;
        }
        if (i >= 0)
            index = i;
        return index;
    }
    unsigned short maneuver(unsigned index) const { return index > 1 ? 0 : m_maneuvers[index]; }
    int isHighwayAt(int index) const { return m_isHighway[index]; }
    int hasHighway() const __asm__("FUN_080c0a34");
    int isHighway(unsigned short maneuver) const
    {
        const unsigned char index = findManeuver(maneuver);
        return index > 1 ? 0 : m_isHighway[index];
    }
    unsigned kind(int index) const { return m_kinds[index]; }
    int isTunnel(unsigned short maneuver) const
    {
        int isTunnel = 0;
        const unsigned char index = findManeuver(maneuver);
        if (index <= 1) {
            const int street = streetOf(index);
            if (street >= 0 && street < m_streetAmount)
                isTunnel = this->street(street).isTunnel();
        }
        return isTunnel;
    }
    int streetClass(int index) const { return street(streetOf(index)).roadClass(); }
    int streetOf(unsigned index) const
    {
        int street = 0;
        if (index <= 1) {
            if (m_kinds[index] <= 1)
                street = m_endStreets[index];
            else
                street = m_startStreets[index];
        }
        return street;
    }
    int isStreet(int index) const { return index >= 0 && index < (int)m_streetAmount; }
    const CGManeuverStreet &street(int index) const { return m_streets ? m_streets[index] : noStreet; }
    int isRamp(int index) const
    {
        int isRamp = 0;
        if (m_streets && (unsigned)index < (unsigned)m_streetAmount) {
            if (!(m_streets[index].kind() != CGManeuverStreet::Link && m_streets[index].kind() != CGManeuverStreet::Ramp))
                isRamp = 1;
        }
        return isRamp;
    }

    int streetType(int index) const { return m_streets ? m_streets[index].m_streetType : 1; }
    const CGManeuverSymbol *symbol(unsigned short maneuver) const __asm__("FUN_08d58e00");
    int nextStreet(int street, int *direction) const __asm__("FUN_08d57e54");
    int startPosition(int *x, int *y, int maneuver) const __asm__("FUN_08d57ee8");
    const CGIZIndex *lane(unsigned short index) const
    {
        const CGIZIndex *lane = 0;
        if (index != 0xffff)
            lane = m_lanes.at(index);
        return lane;
    }
    const CGIZIndex *laneAt(int street, unsigned char lane) const
    {
        const CGIZIndex *index = 0;
        if (m_streets && m_streets[street].m_firstLane != 0xffff)
            index = m_lanes.at((unsigned short)(lane + m_streets[street].m_firstLane));
        return index;
    }
    unsigned laneAmount(int street, int direction) const __asm__("FUN_08d58e48");
    unsigned char connectionAmount(int street, int direction, CGManeuverConnections *connections, int isStrict) const __asm__("FUN_08d587d0");

    int load(CGArrayReader &reader, const CGManeuver *maneuvers, unsigned amount, int isCombined) __asm__("FUN_08d59a00");

    void markRepeatedStreets() __asm__("FUN_08d57dd8");

    CGManeuverNode &node(int index) const { return m_nodes[index]; }
    int startNode(int street, int direction) const
    {
        return direction ? m_streets[street].m_firstNode : m_streets[street].m_lastNode;
    }
    int endNode(int street, int direction) const
    {
        return direction ? m_streets[street].m_lastNode : m_streets[street].m_firstNode;
    }
    void getLanes(unsigned short maneuver, CGManeuverLanes *lanes) const __asm__("FUN_08d58f98");
    short angleBetween(unsigned street, int direction, unsigned nextStreet, int nextDirection) const __asm__("FUN_08d58990");
    void updateAngle(unsigned street) const;
    unsigned short restrictedStreet(unsigned short street, int *direction) const __asm__("FUN_08d58624");
    unsigned char restrictionAmount(unsigned street, int direction, int node) const __asm__("FUN_08d5870c");
    int forkSymbol(unsigned street, int direction, const CGManeuverConnections *connections) const __asm__("FUN_08d59110");
    void classifyFork(int node, int street, int direction) __asm__("FUN_08d58b0c");
    int widestTurn(unsigned street, int *direction) const __asm__("FUN_08d5831c");
    int narrowestTurn(unsigned street, int *direction) const __asm__("FUN_08d584a0");
    void classifyNodes() __asm__("FUN_08d596c8");
    void classifyNode(unsigned short street, int direction) __asm__("FUN_08d5939c");

    int m_isLoaded;
    int m_4;
    int m_id;
    int m_c;
    int m_10[ManeuverAmount];
    int m_isClassified;
    int m_1c;
    unsigned short m_20;
    unsigned short m_22;
    unsigned short m_24;
    unsigned short m_26;
    unsigned short m_28;
    CGManeuverNode *m_nodes;
    unsigned m_nodeAmount;
    CGManeuverStreet *m_streets;
    int m_streetAmount;
    unsigned short m_streetCount;
    int *m_40;
    unsigned short m_44;
    int m_48;
    int m_4c;
    unsigned char m_maneuverAmount;
    unsigned short m_maneuvers[ManeuverAmount];
    int m_58[2];
    int m_isHighway[2];
    unsigned m_kinds[2];
    CGManeuverSymbol m_symbols[ManeuverAmount];
    unsigned char m_c0;
    int m_startStreets[ManeuverAmount];
    int m_startDirections[ManeuverAmount];
    int m_endStreets[ManeuverAmount];
    CGManeuverPoint *m_paths[ManeuverAmount];
    int m_pathSizes[ManeuverAmount];
    unsigned char m_ec;
    CGIZPagedArray m_lanes;
};

#endif
