/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "maneuverRecord.h"

struct SZone;
struct SExitSearch;

struct STurnShape {
    char m_roads;
    char m_repeatedRoads;
    char m_turnRoads;
    char m_pad3[8 - 3];
    char m_8;
    char m_isPassed;
    char m_isSharp;
    char m_branches;
    char m_pad12[16 - 12];
    char m_16;
    char m_17;
    char m_pad18[21 - 18];
    unsigned char m_exits;
    char m_exitIndex;
    char m_pad23[24 - 23];
    char m_24;
    char m_branchLinks;
    char m_pad26[28 - 26];
    char m_entryLinks;
    char m_pad29[38 - 29];
    char m_isLeftOut;
    char m_pad39[40 - 39];
    char m_isWide;
    char m_pad41[43 - 41];
    char m_43;
    char m_straightRoads;
    char m_isJunctionEnd;
    char m_pad46[49 - 46];
    char m_49;
    char m_pad50[51 - 50];
    char m_51;
    char m_isLastRoad;
    char m_hasEntry;
    char m_54;
    char m_pad55[56 - 55];
    char m_isExcluded;
    char m_57;
    char m_pad58[59 - 58];
    char m_59;
    char m_isNamed;
    char m_pad61[65 - 61];
    char m_65;
    char m_66;
    char m_67;
    char m_68;
    char m_isTight;
    char m_pad70[71 - 70];
    char m_71;
    char m_pad72[74 - 72];
    char m_74;
    char m_pad75[76 - 75];
    char m_76;
    char m_77;
    char m_78;
    char m_pad79[82 - 79];
    char m_isCrossed;
    char m_hasExit;
    char m_84;
    char m_isTurnPoint;
    char m_pad86[87 - 86];
    char m_isOnMainRoad;
    char m_isInterchange;
    char m_pad89[91 - 89];
    char m_junctionExits;
    char m_92;
    char m_pad93[96 - 93];
    int m_96;
    int m_turnKind;
    char m_pad104[106 - 104];
    short m_entries;
    short m_leaving;
    char m_pad110[112 - 110];
    short m_angle;
    char m_pad114[120 - 114];
    int m_direction;
    unsigned short m_junctionKind;
    unsigned short m_nextJunctionKind;
};

struct SLinkBits {
    unsigned int m_kind : 3;
    unsigned int m_direction : 2;
    unsigned int m_flags : 5;
    unsigned int m_class : 3;
    unsigned int m_rest : 19;
};

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline const SLinkBits &linkBits(const int &attributes)
{
    return (const SLinkBits &)attributes;
}

static inline int isEither(int first, int second)
{
    return first | second;
}

struct SArm {
    short m_angle;
};

int laneCount(const void *lanes, const SExitSearch *search) __asm__("FUN_0828f8c0");
const SArm *armAt(const void *arms, int index) __asm__("FUN_0828ccec");
int angleDifference(int first, int second) __asm__("FUN_08e80d30");

struct CTurnSearch {
    char m_pad0[44];
    SLinkBits m_link;
    char m_pad48[94 - 48];
    short m_angle;
    char m_pad96[200 - 96];
    char m_isLeft;
    char m_pad201[208 - 201];
    short m_heading;
    char m_pad210[224 - 210];
    char m_arms[4];

    void setRepeated(const SExitSearch *search, const STurnShape *turn, SManeuverRecord *maneuver) const
        __asm__("FUN_0828de9c");
    void setMotorwayExit(SManeuverRecord *maneuver) const __asm__("FUN_0828e208");
    void setBranch(const STurnShape *turn, SManeuverRecord *maneuver, char isForced, short exits) const
        __asm__("FUN_0828d128");
    void setExit(const STurnShape *turn, SManeuverRecord *maneuver) const __asm__("FUN_0828cc0c");
    void setFerry(const STurnShape *turn, SManeuverRecord *maneuver) const __asm__("FUN_0828dfc8");
    void setFollow(const STurnShape *turn, SManeuverRecord *maneuver) const __asm__("FUN_0828cfac");
    void setStraight(SManeuverRecord *maneuver) const __asm__("FUN_0828cbb2");
    int findTurn(const SZone *zone, const SExitSearch *search, STurnShape *turn, SManeuverRecord *maneuver) const
        __asm__("FUN_0828fd38");
};

int CTurnSearch::findTurn(const SZone *zone, const SExitSearch *search, STurnShape *turn,
    SManeuverRecord *maneuver) const
{
    if (isEither(!turn, !maneuver))
        return 1;
    if (turn->m_74 && maneuver->m_isSpoken == 3 && !turn->m_59) {
        setRepeated(search, turn, maneuver);
        return 1;
    }
    if (turn->m_isTight) {
        setMotorwayExit(maneuver);
        return 1;
    }
    if (turn->m_43) {
        if (turn->m_16)
            return 1;
        if (!turn->m_isOnMainRoad && turn->m_isInterchange) {
            setBranch(turn, maneuver, 0, 0);
            return 1;
        }
        if (!turn->m_16 && turn->m_isTurnPoint)
            return 1;
        if (!turn->m_16 && turn->m_branchLinks)
            return 1;
        return 1;
    }
    if (turn->m_71 && turn->m_roads) {
        if (turn->m_16 && !turn->m_exits)
            return 1;
        if (turn->m_exits) {
            setBranch(turn, maneuver, 1, turn->m_junctionExits);
            return 1;
        }
        setExit(turn, maneuver);
        return 1;
    }
    if (!turn->m_exitIndex && (maneuver->m_from.m_attributes & 0x300) && turn->m_isPassed)
        return 1;
    if (!turn->m_roads) {
        int isPlain = 0;
        if (turn->m_16 && !turn->m_isNamed)
            isPlain = 2;
        if ((turn->m_turnKind == 1 ? (!turn->m_isWide && turn->m_16 && !turn->m_isNamed) : (!turn->m_isWide
            && !turn->m_84 && !turn->m_isNamed)) || isPlain)
            return 1;
        if (!turn->m_77)
            return 0;
        return 1;
    }
    if (turn->m_exitIndex && (turn->m_entryLinks || turn->m_isOnMainRoad) && turn->m_isInterchange
        && !turn->m_isPassed && !turn->m_exits && turn->m_entries < 2 && !turn->m_isExcluded) {
        setFerry(turn, maneuver);
        return 1;
    }
    if (!turn->m_exitIndex && turn->m_isPassed) {
        if (turn->m_entries < 0 || turn->m_junctionKind == 6) {
            if (turn->m_angle < 70)
                goto plain;
        } else {
            if (turn->m_angle < 70 || !turn->m_84)
                goto plain;
            if (laneCount(m_arms, search) == 1 && turn->m_hasEntry == 1)
                return 0;
        plain:
            return 1;
        }
    }
    if (!turn->m_isLastRoad && turn->m_isNamed && turn->m_16 && !turn->m_exits && !turn->m_straightRoads) {
        setExit(turn, maneuver);
        return 1;
    }
    if (turn->m_16 && turn->m_branchLinks && turn->m_49 > turn->m_51 && !turn->m_exits && turn->m_isLeftOut)
        return 0;
    if (turn->m_16 && turn->m_branchLinks && !turn->m_isJunctionEnd && !turn->m_exits)
        return 1;
    if (!turn->m_exitIndex && turn->m_entries > 1) {
        if (turn->m_roads == 1 && turn->m_junctionKind == 6 && turn->m_nextJunctionKind <= 6 && turn->m_84)
            return 0;
        return 1;
    }
    if (turn->m_16 && turn->m_24 && !turn->m_isCrossed && turn->m_68 && turn->m_isPassed && !turn->m_66
        && !turn->m_exits)
        return 0;
    if (turn->m_16 && turn->m_24 && turn->m_isPassed && !turn->m_isNamed && !turn->m_exits) {
        if (turn->m_exitIndex == 1) {
            const SArm *arm = armAt(m_arms, 0);
            if (angleDifference(m_heading, arm->m_angle) > 175)
                return 0;
        }
        if (!turn->m_66 && !turn->m_78)
            return 1;
    }
    if (turn->m_67 && !turn->m_isLastRoad) {
        if (turn->m_16) {
            if (!turn->m_isPassed)
                setStraight(maneuver);
            return 1;
        }
        setFollow(turn, maneuver);
        return 1;
    }
    if (turn->m_54 && !turn->m_exits && turn->m_92) {
        if (m_isLeft)
            turn->m_direction = 2;
        else
            turn->m_direction = 1;
        return 0;
    }
    if (turn->m_16 && turn->m_hasEntry && !turn->m_branches && turn->m_65) {
        setExit(turn, maneuver);
        return 1;
    }
    if (turn->m_16 && turn->m_hasEntry && !turn->m_branches && !turn->m_77 && !turn->m_isSharp
        && turn->m_isPassed && !turn->m_8 && turn->m_96 != 2 && !turn->m_exits && turn->m_turnKind != 2) {
        setExit(turn, maneuver);
        return 1;
    }
    if (turn->m_16 && turn->m_hasEntry && turn->m_leaving > 0 && !turn->m_branches && !turn->m_77
        && !turn->m_exits && !turn->m_68)
        return turn->m_isNamed == 0;
    if (turn->m_16 && turn->m_hasEntry && turn->m_isPassed) {
        if (turn->m_exits) {
            setBranch(turn, maneuver, 1, turn->m_junctionExits);
            return 1;
        }
        if (turn->m_exitIndex && turn->m_77)
            return 0;
        if (turn->m_exitIndex && !turn->m_isWide && turn->m_54 && !turn->m_isSharp && turn->m_turnKind == 2
            && !turn->m_isExcluded)
            return 1;
        if (turn->m_exitIndex && !turn->m_isWide && turn->m_54 && !turn->m_isSharp)
            return 0;
        if (turn->m_exitIndex && turn->m_68)
            return 0;
        if (!turn->m_isWide && turn->m_turnKind == 2)
            return 1;
        if (!turn->m_exitIndex && !turn->m_isWide)
            return 1;
        setBranch(turn, maneuver, 0, turn->m_junctionExits);
        return 1;
    }
    if (turn->m_hasEntry && !turn->m_branches && turn->m_16 && m_angle < 110 && !turn->m_exits)
        return 1;
    if (turn->m_branchLinks) {
        if (areBoth(linkBits(maneuver->m_from.m_attributes).m_class != 1,
            linkBits(maneuver->m_from.m_attributes).m_class != 3)
            && linkBits(maneuver->m_from.m_attributes).m_class != 0
            && areBoth(linkBits(maneuver->m_to.m_attributes).m_class != 1,
            linkBits(maneuver->m_to.m_attributes).m_class != 3)
            && linkBits(maneuver->m_to.m_attributes).m_class != 0 && !turn->m_57 && turn->m_84 && turn->m_isJunctionEnd)
            return 0;
        if (m_link.m_class > 3 && turn->m_entries > 1 && !turn->m_16 && (!turn->m_76 || !turn->m_84)) {
            setFollow(turn, maneuver);
            return 1;
        }
        if (!turn->m_84 && turn->m_entries > 1 && !turn->m_straightRoads && !turn->m_68)
            return 1;
        if (turn->m_16 && turn->m_isPassed)
            return 1;
        if (!turn->m_16 && turn->m_isInterchange)
            return 0;
        if (!turn->m_16 && turn->m_entries < 3 && turn->m_isJunctionEnd)
            return 0;
        if (turn->m_84 && turn->m_68)
            return 0;
        if (turn->m_16 && turn->m_roads == turn->m_repeatedRoads && turn->m_entries > 0)
            return 1;
        setFollow(turn, maneuver);
        return 1;
    }
    if (!turn->m_turnRoads && !turn->m_isLastRoad && !turn->m_exits) {
        if ((turn->m_96 == 2 || turn->m_turnKind == 2) && turn->m_entries > 0) {
            if (!turn->m_16 && turn->m_straightRoads)
                return 0;
            if (turn->m_straightRoads && !turn->m_16)
                return 1;
        }
        if ((turn->m_isPassed && turn->m_entries > 0 && turn->m_hasExit && !turn->m_isCrossed
            && !turn->m_isExcluded) || (turn->m_entries > 1 && turn->m_isCrossed && !turn->m_77)) {
            if (turn->m_68)
                return 0;
            if (turn->m_isJunctionEnd)
                return 0;
            if (!turn->m_84)
                return 1;
            setFollow(turn, maneuver);
            return 1;
        }
        if (!turn->m_isExcluded && turn->m_16 && !turn->m_84 && turn->m_leaving > 0 && turn->m_hasExit
            && !turn->m_isCrossed && !turn->m_isJunctionEnd)
            return 1;
    }
    if (turn->m_16 && !turn->m_84 && turn->m_exits) {
        setBranch(turn, maneuver, turn->m_exits, turn->m_junctionExits);
        return 1;
    }
    if (turn->m_turnRoads)
        return 0;
    if (turn->m_isLastRoad)
        return 0;
    if (turn->m_isExcluded)
        return 0;
    if (!turn->m_17)
        return 0;
    if (!turn->m_isPassed)
        return 0;
    if (!turn->m_isSharp)
        return 0;
    setExit(turn, maneuver);
    return 1;
}
