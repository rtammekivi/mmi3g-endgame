#ifndef CRGMANEUVERCALC_H
#define CRGMANEUVERCALC_H

#include "CRGManeuver.h"

struct CRGJunction {
    union {
        bool m_isKnown;
        signed char m_roads;
    };
    bool m_isRepeated;
    signed char m_turnRoads;
    signed char m_turnIndex;
    bool m_isNarrow;
    bool m_isRoundabout;
    char m_pad6[7 - 6];
    bool m_isSmall;
    char m_pad8[9 - 8];
    bool m_isPassed;
    bool m_isSharp;
    union {
        bool m_isSquare;
        signed char m_branches;
    };
    signed char m_branchKind;
    signed char m_branchIndex;
    signed char m_otherBranchIndex;
    bool m_isPlain;
    char m_pad16[18 - 16];
    signed char m_mainRoads;
    signed char m_sideRoads;
    signed char m_throughRoads;
    bool m_isMotorway;
    signed char m_exits;
    signed char m_exitIndex;
    char m_pad24;
    signed char m_branchLinks;
    bool m_isFerry;
    bool m_isTunnel;
    bool m_isTollRoad;
    signed char m_entryLinks;
    signed char m_exitLinks;
    signed char m_exitLanes;
    bool m_isRamp;
    char m_pad33[34 - 33];
    bool m_isSlipRoad;
    bool m_isSlipExit;
    bool m_isParallel;
    bool m_isMerged;
    bool m_isLeftOut;
    bool m_isKeepingSide;
    bool m_isWide;
    bool m_isDivided;
    signed char m_isRight;
    char m_pad43[44 - 43];
    union {
        bool m_isStraight;
        signed char m_straightRoads;
    };
    bool m_isJunctionEnd;
    char m_pad46[52 - 46];
    bool m_isLastRoad;
    bool m_hasEntry;
    char m_pad54[56 - 54];
    bool m_isExcluded;
    char m_pad57[60 - 57];
    bool m_isNamed;
    char m_pad61;
    bool m_isForced;
    char m_pad63[69 - 63];
    bool m_isTight;
    char m_pad70[73 - 70];
    bool m_isSplit;
    char m_pad74[82 - 74];
    bool m_isCrossed;
    bool m_hasExit;
    char m_pad84;
    bool m_isTurnPoint;
    bool m_isBranchPoint;
    bool m_isOnMainRoad;
    bool m_isInterchange;
    char m_pad89[91 - 89];
    signed char m_junctionExits;
    char m_pad92[100 - 92];
    int m_turnKind;
    short m_ways;
    short m_entries;
    short m_leaving;
    short m_vectors;
    short m_angle;
    short m_signedAngle;
    short m_nextAngle;
    int m_direction;
    short m_junctionState;
};

struct CRGManeuverRequest {
    int m_type;
    int m_reason;
    int m_8;
    int m_position;
    unsigned int m_positionKind;
    bool m_isStartChecked;
    bool m_isEndChecked;
};

struct CRGManeuverVector {
    char m_pad0[16];
    int m_kind;
};

class CRGRoundabouts {
public:
    static CRGRoundabouts *instance() __asm__("FUN_0829ab84");
    int isEnabled() __asm__("FUN_0829ad00");
};

struct CRGLinkAttributes {
    int isCrossing() const { return m_attributes & 2; }
    int crossing() const { return m_attributes >> 1 & 1; }
    int isDestination() const { return m_attributes & 0x1000000; }

    int m_link;
    char m_pad4[20 - 4];
    unsigned int m_attributes;
};

struct CRGJunctionVector {
    int isTurnOff() const { return m_attributes & 16; }
    int isRoad() const { return m_attributes & 32; }
    int isEntry() const { return m_attributes & 1; }
    int isAgainstOneWay() const
    {
        if (((m_linkClass == 1 || m_linkClass == 3) != 0 || m_linkClass == 0) && m_linkDirection - m_country == 1)
            return 1;
        return 0;
    }

    int m_index;
    short m_angle;
    char m_pad6[20 - 6];
    int m_link;
    char m_pad24[36 - 24];
    unsigned int m_linkKind : 3;
    unsigned int m_linkDirection : 2;
    unsigned int m_linkFlags : 5;
    unsigned int m_linkClass : 3;
    unsigned int m_linkRest : 19;
    char m_pad40[74 - 40];
    signed char m_country;
    char m_pad75[78 - 75];
    short m_distance;
    unsigned int m_attributes;
};

class CRGManeuverCalc {
public:
    int setDestination(const CRGManeuverRequest *request, CRGManeuver *maneuver) __asm__("FUN_0828c878");
    void countExits(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828e488");
    void setEntryLanes(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828f8d4");
    int isSmallRoundabout(CRGManeuver *maneuver) __asm__("FUN_0828fa38");
    int calculateRoundabout(CRGManeuver *previous, void *vector, const CRGJunction *junction,
                            CRGManeuver *maneuver) __asm__("FUN_0828fad4");
    void setAction(CRGManeuver *maneuver, int action) __asm__("FUN_0828c83e");
    void setExitDirection(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828cc0c");
    void setDirectionChange(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828cd04");
    void setLaneChange(CRGManeuver *maneuver) __asm__("FUN_0828cbb2");
    void setTurnOff(const CRGJunction *junction, CRGManeuver *maneuver, bool isForced) __asm__("FUN_0828d004");
    void setBranch(CRGJunction *junction, CRGManeuver *maneuver, bool isForced,
                   short exits) __asm__("FUN_0828d128");
    int setNarrowTurn(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828e04c");
    int hasJunctionAhead(int first, int last) __asm__("FUN_0828e6f0");
    int setMotorwayTurn(CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828e7a8");
    void setCountedTurn(const CRGJunction *junction, CRGManeuver *maneuver, int action) __asm__("FUN_0828deb4");
    void setFerry(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828dfc8");
    void setMotorwayExit(CRGManeuver *maneuver) __asm__("FUN_0828e208");
    void setRoundabout(CRGManeuver *previous, const CRGJunction *junction,
                       CRGManeuver *maneuver) __asm__("FUN_0828e2a8");
    void checkFollowingBend(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828ecb8");
    int setTurnByAngle(CRGManeuverVector *vector, const CRGJunction *junction, CRGManeuver *maneuver,
                       bool isFinal) __asm__("FUN_0828ed98");
    int readAngle(const char **text, int *size) __asm__("FUN_0828edf0");
    int getTextLength(const char *text, int size) __asm__("FUN_0828ee38");
    int setVectorKind(CRGManeuverVector *vector, int kind) __asm__("FUN_0828ee88");
    bool setTurn(CRGManeuver *maneuver, unsigned int angle) __asm__("FUN_0828eed8");
    bool setExit(const CRGJunction *junction, CRGManeuver *maneuver, int exit) __asm__("FUN_0828ef74");
    bool isAngle(const CRGJunction *junction, CRGManeuver *maneuver, unsigned int angle) __asm__("FUN_0828eff8");
    bool readSign(CRGManeuver *maneuver, const char **text, int *size) __asm__("FUN_0828f034");
    void clearLanes(CRGManeuver *maneuver) __asm__("FUN_0828f140");
    bool applyAction(CRGManeuver *maneuver, int action) __asm__("FUN_0828f18c");
    bool applyDefault(CRGManeuverVector *vector, CRGManeuver *previous, const CRGJunction *junction,
                      CRGManeuver *maneuver, int kind) __asm__("FUN_0828f280");
    void applyDescription(CRGManeuver *previous, CRGManeuverVector *vector, const CRGJunction *junction,
                          CRGManeuver *maneuver, const char *text, int size) __asm__("FUN_0828f3ac");
    void suppressKnown(int state, CRGManeuver *maneuver) __asm__("FUN_0828f6ec");

    int isDestination() const { return m_linkAttributes & 0x1000000; }

    void *m_route;
    char m_pad4[0x2c - 4];
    unsigned int m_linkKind : 3;
    unsigned int m_linkDirection : 2;
    unsigned int m_linkFlags : 5;
    unsigned int m_linkClass : 3;
    unsigned int m_linkRest : 19;
    unsigned int m_linkAttributes;
    char m_pad34[0x52 - 0x34];
    signed char m_country;
    char m_pad53;
    int m_offset;
    char m_pad58[0x70 - 0x58];
    CRGLinkAttributes m_link;
    char m_pad88[0xac - 0x88];
    short m_exitDistance;
    char m_padae[0xbf - 0xae];
    bool m_hasZoom;
    short m_zoomLinks;
    char m_padc2[0xc8 - 0xc2];
    bool m_isTurningRight;
    char m_padc9;
    signed char m_leftLinks;
    signed char m_rightLinks;
    int m_turnDirection;
    char m_padd0[0x240 - 0xd0];
    CRGJunctionVector m_vectors[20];
};

#endif
