#ifndef CRGMANEUVERCALC_H
#define CRGMANEUVERCALC_H

#include "CRGManeuver.h"

struct CRGJunction {
    char m_pad0[2];
    signed char m_turnRoads;
    signed char m_turnIndex;
    bool m_isNarrow;
    bool m_isRoundabout;
    char m_pad6[7 - 6];
    bool m_isSmall;
    char m_pad8[9 - 8];
    bool m_isPassed;
    bool m_isSharp;
    bool m_isSquare;
    char m_pad12[15 - 12];
    bool m_isPlain;
    char m_pad16[18 - 16];
    signed char m_mainRoads;
    signed char m_sideRoads;
    signed char m_throughRoads;
    bool m_isMotorway;
    signed char m_exits;
    signed char m_exitIndex;
    char m_pad24[26 - 24];
    bool m_isFerry;
    bool m_isTunnel;
    bool m_isTollRoad;
    signed char m_entryLinks;
    signed char m_exitLinks;
    char m_pad31[32 - 31];
    bool m_isRamp;
    char m_pad33[34 - 33];
    bool m_isSlipRoad;
    bool m_isSlipExit;
    bool m_isParallel;
    bool m_isMerged;
    char m_pad38[40 - 38];
    bool m_isWide;
    char m_pad41[42 - 41];
    signed char m_isRight;
    char m_pad43[62 - 43];
    bool m_isForced;
    char m_pad63[88 - 63];
    bool m_isInterchange;
    char m_pad89[112 - 89];
    short m_angle;
    short m_signedAngle;
    short m_nextAngle;
    int m_direction;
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

    int m_link;
    char m_pad4[20 - 4];
    unsigned int m_attributes;
};

class CRGManeuverCalc {
public:
    void setAction(CRGManeuver *maneuver, int action) __asm__("FUN_0828c83e");
    void setExitDirection(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828cc0c");
    void setDirectionChange(const CRGJunction *junction, CRGManeuver *maneuver) __asm__("FUN_0828cd04");
    void setLaneChange(CRGManeuver *maneuver) __asm__("FUN_0828cbb2");
    void setTurnOff(const CRGJunction *junction, CRGManeuver *maneuver, bool isForced) __asm__("FUN_0828d004");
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

    void *m_route;
    char m_pad4[0x2c - 4];
    unsigned int m_linkKind : 3;
    unsigned int m_linkDirection : 2;
    unsigned int m_linkFlags : 5;
    unsigned int m_linkClass : 3;
    unsigned int m_linkRest : 19;
    char m_pad30[0x52 - 0x30];
    signed char m_country;
    char m_pad53;
    int m_offset;
    char m_pad58[0x70 - 0x58];
    CRGLinkAttributes m_link;
    char m_pad88[0xca - 0x88];
    signed char m_leftLinks;
    signed char m_rightLinks;
};

#endif
