/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 _ZN17SManeuverJunctionC1ERKS_=0x082a6f40 _ZN13SManeuverTurnC1ERKS_=0x082a6e60 _ZN16SManeuverVectorsC1ERKS_=0x082c4fec _ZN20SManeuverNextVectorsC1ERKS_=0x082c5038 */
inline void *operator new(__SIZE_TYPE__, void *place)
{
    return place;
}

struct SManeuverHeader {
    int m_0[5];
};

struct SManeuverRoad {
    int m_0[6];
};

struct SManeuverJunction {
    SManeuverJunction(const SManeuverJunction &other);

    int m_0[60];
};

struct SManeuverTurn {
    SManeuverTurn(const SManeuverTurn &other);

    int m_0[86];
};

struct SManeuverLinks {
    short m_0[2];
};

struct SManeuverText {
    int m_0[209];
};

struct SManeuverActions {
    int m_0[7];
};

struct SManeuverVectors {
    SManeuverVectors(const SManeuverVectors &other);

    int m_0[69];
};

struct SManeuverNextVectors {
    SManeuverNextVectors(const SManeuverNextVectors &other);

    int m_0[66];
};

struct SManeuverPair {
    int m_0;
    int m_4;
};

struct SManeuverLanes {
    int m_0[290];
};

struct SManeuverStart {
    int m_0;
};

struct SManeuverPoint {
    int m_0[14];
};

struct SManeuver {
    SManeuverHeader m_header;
    char m_14;
    char m_15;
    SManeuverRoad m_road;
    SManeuverJunction m_junction;
    SManeuverTurn m_turn;
    char m_278;
    int m_state;
    int m_length;
    int m_shownKind;
    int m_followDistance;
    int m_28c;
    short m_followCount;
    char m_292;
    short m_id;
    SManeuverLinks m_links;
    SManeuverText m_text;
    SManeuverActions m_actions;
    SManeuverVectors m_vectors;
    SManeuverPair m_710;
    SManeuverNextVectors m_nextVectors;
    SManeuverLanes m_lanes;
    SManeuverStart m_start;
    bool m_cac;
    int m_passed;
    int m_passedLength;
    int m_index;
    int m_cbc;
    SManeuverPoint m_point;
    int m_distance;
    int m_startLength;
    int m_endIndex;
    SManeuverPoint m_endPoint;
    SManeuverPair m_d3c;
    int m_endLength;
};

void copyConstructManeuver(SManeuver *to, const SManeuver &from) __asm__("FUN_082c56fc");

void copyConstructManeuver(SManeuver *to, const SManeuver &from)
{
    new (to) SManeuver(from);
}
