/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "maneuverRecord.h"

struct STurnShape {
    char m_roads;
    char m_pad1[2 - 1];
    char m_turnRoads;
    char m_pad3[5 - 3];
    char m_isJunction;
    char m_6;
    char m_7;
    char m_8;
    char m_isPassed;
    char m_isSharp;
    char m_branches;
    char m_12;
    char m_pad13[18 - 13];
    char m_18;
    char m_pad19[21 - 19];
    char m_exits;
    char m_exitIndex;
    char m_turnIndex;
    char m_24;
    char m_branchLinks;
    char m_pad26[29 - 26];
    char m_29;
    char m_30;
    char m_pad31[38 - 31];
    char m_isLeftOut;
    char m_39;
    char m_isWide;
    char m_pad41[42 - 41];
    char m_42;
    char m_pad43[44 - 43];
    char m_straightRoads;
    char m_isJunctionEnd;
    char m_pad46[52 - 46];
    char m_isLastRoad;
    char m_hasEntry;
    char m_54;
    char m_pad55[56 - 55];
    char m_isExcluded;
    char m_57;
    char m_58;
    char m_59;
    char m_isNamed;
    char m_pad61[62 - 61];
    char m_62;
    char m_63;
    char m_64;
    char m_pad65[67 - 65];
    char m_67;
    char m_pad68[72 - 68];
    char m_72;
    char m_pad73[75 - 73];
    char m_75;
    char m_76;
    char m_77;
    char m_pad78[80 - 78];
    char m_80;
    char m_isDecision;
    char m_isCrossed;
    char m_hasExit;
    char m_pad84[87 - 84];
    char m_isOnMainRoad;
    char m_isInterchange;
    char m_89;
    char m_pad90[91 - 90];
    char m_junctionExits;
    char m_92;
    char m_pad93[96 - 93];
    int m_96;
    int m_turnKind;
    char m_pad104[106 - 104];
    short m_entries;
    short m_leaving;
    short m_vectors;
    short m_angle;
    char m_pad114[116 - 114];
    short m_nextAngle;
    char m_pad118[120 - 118];
    int m_direction;
    unsigned short m_junctionKind;
};

struct SLinkBits {
    unsigned int m_type : 3;
    unsigned int m_direction : 2;
    unsigned int m_kind : 3;
    unsigned int m_flags : 2;
    unsigned int m_class : 3;
    unsigned int m_rest : 19;
};

struct SRoad {
    char m_pad0[36];
    SLinkBits m_link;
    char m_pad40[84 - 40];
};

struct SArm {
    short m_angle;
};

struct SGuidanceData {
    char m_pad0[216];
    unsigned int m_country;
};

extern SGuidanceData guidanceData __asm__("d_0987496c");

extern "C" int abs(int value) __asm__("FUN_08049574");
const SArm *armAt(const void *arms, int index) __asm__("FUN_0828ccec");

static inline int isEither(int first, int second)
{
    return first | second;
}

struct CJunctionTurnSearch {
    char m_pad0[44];
    SLinkBits m_from;
    char m_pad48[128 - 48];
    SLinkBits m_to;
    char m_pad132[196 - 132];
    char m_isBuiltUp;
    char m_pad197[200 - 197];
    char m_isLeft;
    char m_pad201;
    char m_leftLinks;
    char m_rightLinks;
    char m_pad204[224 - 204];
    char m_arms[576 - 224];
    SRoad m_roads[20];

    void setBranch(const STurnShape *turn, SManeuverRecord *maneuver, char isForced, short exits) const
        __asm__("FUN_0828d128");
    void setExit(const STurnShape *turn, SManeuverRecord *maneuver) const __asm__("FUN_0828cc0c");
    void setStraight(SManeuverRecord *maneuver) const __asm__("FUN_0828cbb2");
    int findJunctionTurn(STurnShape *turn, SManeuverRecord *maneuver) const __asm__("FUN_0828d4dc");
};

int CJunctionTurnSearch::findJunctionTurn(STurnShape *turn, SManeuverRecord *maneuver) const
{
    if (isEither(!turn, !maneuver))
        return 1;
    if (!turn->m_roads)
        return 1;
    if (turn->m_76) {
        if (!turn->m_7 && turn->m_junctionKind <= 4 && (!turn->m_hasEntry || turn->m_entries <= 2 || turn->m_isJunctionEnd)) {
            setBranch(turn, maneuver, 0, turn->m_junctionExits);
            return 1;
        }
        if (turn->m_exitIndex && turn->m_nextAngle <= 74 && (turn->m_leaving <= 1 || !turn->m_hasEntry)) {
            setBranch(turn, maneuver, 0, turn->m_junctionExits);
            return 1;
        }
    }
    if (turn->m_72 && turn->m_roads == 2 && !turn->m_8)
        return 0;
    if (turn->m_branchLinks && !turn->m_exits)
        return 1;
    if (turn->m_24 && turn->m_isPassed && !turn->m_exits && !turn->m_76)
        return 1;
    if (turn->m_24 && turn->m_63 && !turn->m_exits)
        return 1;
    if (turn->m_isPassed && !turn->m_branches && turn->m_54 && !turn->m_exits && turn->m_92) {
        if (turn->m_7) {
            setStraight(maneuver);
            return 1;
        }
        setExit(turn, maneuver);
        return 1;
    }
    if (turn->m_54 && !turn->m_exits && turn->m_92) {
        if (m_isLeft)
            turn->m_direction = 2;
        else
            turn->m_direction = 1;
        return 0;
    }
    if (turn->m_nextAngle > 150 && turn->m_angle <= 44 && turn->m_exitIndex == 1)
        return 1;
    if (turn->m_isPassed && !turn->m_12 && !turn->m_isLastRoad && !turn->m_exits) {
        if (!turn->m_exitIndex)
            return 1;
        if (turn->m_8 && !turn->m_branches)
            return 1;
        if (turn->m_24)
            return 1;
        if ((!turn->m_77 || !turn->m_isExcluded) && !turn->m_isNamed) {
            if (!turn->m_branches && !turn->m_isWide && !turn->m_57 && (turn->m_leaving >= 0 || turn->m_isLastRoad || turn->m_hasEntry))
                return 1;
            if (turn->m_isSharp && turn->m_entries >= 0)
                return 1;
            if (turn->m_exitIndex == 1 && turn->m_18 == 1 && !turn->m_isInterchange)
                return 1;
            if (turn->m_96 == 2 && turn->m_entries >= 0)
                return 1;
            if (!turn->m_isWide && turn->m_turnKind == 2)
                return 1;
            if (turn->m_exitIndex != 1 || turn->m_entries > 1)
                return 1;
        }
    }
    if (!turn->m_branches && turn->m_isLastRoad && !turn->m_exits && !turn->m_77 && !turn->m_57 && turn->m_8 && turn->m_hasExit)
        return 1;
    if (!turn->m_branches && !turn->m_exits && turn->m_39 && !turn->m_isLeftOut)
        return 1;
    if (!turn->m_branches && turn->m_isLastRoad && !turn->m_exits && turn->m_77 && turn->m_7) {
        setStraight(maneuver);
        return 1;
    }
    if (!turn->m_branches && turn->m_isLastRoad && !turn->m_exits && !turn->m_77) {
        if (guidanceData.m_country && turn->m_exitIndex == 2 && turn->m_roads == 2 && turn->m_turnIndex == 1) {
            int isSymmetric = 1;
            int limit = 15;
            int first = abs(armAt(m_arms, 0)->m_angle);
            int second = abs(armAt(m_arms, 1)->m_angle);
            if (90 - first > limit || 90 - second > limit)
                isSymmetric = 0;
            if (guidanceData.m_country > 1 && turn->m_junctionKind <= 3)
                limit = 30;
            if (abs(first + second - 180) <= limit && isSymmetric)
                return 1;
        }
        setStraight(maneuver);
        return 1;
    }
    if (turn->m_67 && !turn->m_isLastRoad && !turn->m_exits)
        return 1;
    if (turn->m_exitIndex == 1 && turn->m_branches == 1 && turn->m_80) {
        if (turn->m_direction == 1)
            turn->m_direction = 2;
        else
            turn->m_direction = 1;
        turn->m_turnRoads = 0;
    }
    if (turn->m_hasEntry && turn->m_8 && turn->m_29 && turn->m_30 && turn->m_75 && turn->m_roads == 1 && turn->m_89 && turn->m_branchLinks && !turn->m_exits)
        return 1;
    if (turn->m_exits) {
        setBranch(turn, maneuver, 1, turn->m_junctionExits);
        return 1;
    }
    if (!turn->m_turnRoads && !turn->m_isLastRoad && !turn->m_isExcluded && !turn->m_76) {
        if (turn->m_leaving > 0 && turn->m_hasExit && !turn->m_isCrossed)
            return 1;
        if (turn->m_leaving > 1 && turn->m_isCrossed)
            return 1;
    }
    if (turn->m_8 && turn->m_isPassed && !turn->m_isLastRoad) {
        if (!turn->m_branches)
            return 1;
        if (turn->m_vectors) {
            int kind = 8;
            int roadClass = 8;
            for (int i = 0; i < turn->m_vectors; i++) {
                if ((int)m_roads[i].m_link.m_kind < kind)
                    kind = m_roads[i].m_link.m_kind;
                if ((int)m_roads[i].m_link.m_class < roadClass)
                    roadClass = m_roads[i].m_link.m_class;
            }
            if (m_to.m_kind == m_from.m_kind && (int)m_to.m_kind < kind)
                return 1;
            if (m_to.m_class == m_from.m_class && (int)m_to.m_class < roadClass && turn->m_isPassed)
                return 1;
        }
        if (turn->m_62 && turn->m_64 - (int)m_from.m_class > 1 && !turn->m_39)
            return 1;
        if (!turn->m_isNamed && m_isBuiltUp && turn->m_exitIndex == 1)
            return 1;
        if (!turn->m_turnIndex) {
            turn->m_direction = 1;
            setBranch(turn, maneuver, 0, turn->m_junctionExits);
            return 1;
        }
        if (turn->m_turnIndex == turn->m_exitIndex) {
            turn->m_direction = 2;
            setBranch(turn, maneuver, 0, turn->m_junctionExits);
            return 1;
        }
        if (turn->m_exitIndex > 1 && turn->m_8 && !turn->m_isJunctionEnd && !turn->m_exits && turn->m_leaving > 0)
            return 1;
        setBranch(turn, maneuver, 0, 0);
        return 1;
    }
    if (!turn->m_isLastRoad && turn->m_isNamed && !turn->m_6)
        return 0;
    if (!turn->m_isLastRoad && !turn->m_isNamed && turn->m_isJunction && !turn->m_branches) {
        if (turn->m_7)
            return 1;
        if (turn->m_nextAngle > 74 && turn->m_leaving > 1)
            return 1;
    }
    if (!turn->m_isNamed) {
        if (turn->m_junctionKind > 3 && turn->m_leaving > 1)
            return 1;
        if (turn->m_hasEntry && m_isBuiltUp && !turn->m_57 && turn->m_exitIndex == 1)
            return 1;
        if (!turn->m_isLastRoad || turn->m_76) {
            setBranch(turn, maneuver, 0, turn->m_junctionExits);
            return 1;
        }
    }
    if (turn->m_92) {
        if (m_isLeft)
            turn->m_direction = 2;
        else
            turn->m_direction = 1;
        return 0;
    }
    if (turn->m_isNamed && turn->m_80) {
        setBranch(turn, maneuver, 0, turn->m_junctionExits);
        return 1;
    }
    if (!turn->m_isDecision)
        return 1;
    if (turn->m_isOnMainRoad && turn->m_exitIndex == 1 && turn->m_18 == 1 && turn->m_straightRoads)
        return 0;
    if (turn->m_isPassed) {
        setBranch(turn, maneuver, 0, turn->m_junctionExits);
        return 1;
    }
    if (turn->m_39 && !turn->m_isLeftOut && turn->m_62 && turn->m_hasExit)
        return 1;
    if (!turn->m_58 && turn->m_59) {
        if ((!turn->m_42 && m_leftLinks > 1 && !m_rightLinks) || (turn->m_42 && !m_leftLinks && m_rightLinks > 1)) {
            setStraight(maneuver);
            return 1;
        }
    }
    return 0;
}
