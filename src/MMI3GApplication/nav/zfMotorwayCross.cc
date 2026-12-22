/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 _ZN14SCrossManeuverC1Ev=0x0828b9c8 _ZN14SCrossManeuverD1Ev=0x082c4844 _ZN11SVectorPairC1Ev=0x082866dc */
#include "navManeuvers.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
struct SCrossManeuver : SManeuver {
    SCrossManeuver();
    ~SCrossManeuver();
};
struct SVectorPair {
    SVectorPair();
    int m_id;
    int m_direction;
};
struct SVectorSet {
    int m_0[65];
};
struct SWayEnd {
    int m_way;
    int m_4[3];
    int m_flags;
    int m_kind;
};
struct SStartFlags {
    int m_flags;
};
struct CRGMultipleManeuverCalc {
    void *m_route;
    char m_4[3036];
    char m_times[4];
};

extern int s_request[] __asm__("d_09cb8888");
extern char s_isPairRequired __asm__("d_098749a6");
extern char s_isStraightDropped __asm__("d_098749a7");
extern char s_isForkCombined __asm__("d_09a5b27c");

extern const char bABKreuzFirst[] __asm__("s_09467a40");
extern const char bABKreuzAb[] __asm__("s_09467a68");
extern const char bABKreuzCount[] __asm__("s_09467aa8");
extern const char bABKreuz2xAbfahren[] __asm__("s_09467acc");
extern const char bABKreuzGabelung[] __asm__("s_09467aec");
extern const char bABKreuzAktiviert[] __asm__("s_09467b20");
extern const char bABKreuzKlein[] __asm__("s_09467b54");
extern const char bABKreuzGross[] __asm__("s_09467b78");
extern const char calcBabKreuzPFB[] __asm__("s_09467b9c");
extern const char calcBabKreuzErr[] __asm__("s_09467bb8");

int laneCount(SStartFlags flags) __asm__("FUN_08296f6c");
int isBridgeAt(void *route, int index) __asm__("FUN_082983c0");
int isTunnelAt(void *route, int index) __asm__("FUN_08298380");
int findManeuver(CRGMultipleManeuverCalc *self, int index, int next, SManeuver **maneuver) __asm__("FUN_082c4de0");
int isSameVectors(const int *vectors, const int *other) __asm__("FUN_082965a4");
void initVectorSet(SVectorSet *set, const SVectorPair *pair) __asm__("FUN_082964e4");
int setVectors(int *vectors, const SVectorSet *set) __asm__("FUN_08296310");
const char *maneuverFlags(const SManeuver *maneuver) __asm__("FUN_0828c430");
void addFlag(const char *flags, int flag) __asm__("FUN_0828b5d4");
void removeFlag(const char *flags, int flag) __asm__("FUN_0828b84c");
int isJoined(void *route, int position, int end) __asm__("FUN_08298400");
int isTurnPair(CRGMultipleManeuverCalc *self, SManeuver *first, SManeuver *second) __asm__("FUN_082c4ccc");
void removeManeuver(CRGMultipleManeuverCalc *self, int index, int mode) __asm__("FUN_082c5d20");
int copyManeuver(void *to, const void *from) __asm__("FUN_0829dbb0");
int maneuverDistance(SManeuver *maneuver) __asm__("FUN_0828f7dc");
int calculateTimes(void *times, const int *request, SManeuver *maneuver) __asm__("FUN_082c73e8");

int checkCross(CRGMultipleManeuverCalc *self, int index) __asm__("FUN_082c60a8");

static inline int flagOf(int flags, int mask)
{
    return flags & mask;
}

int checkCross(CRGMultipleManeuverCalc *self, int index)
{
    SVectorSet set;
    int isReplaced;
    int isStraightRemoved = 0;
    SManeuver *first = s_maneuvers[index];
    if (!isManeuverActive(first))
        return 0;
    if (isLastManeuver(first))
        return 0;
    if (first->m_combination == 1)
        return 0;
    if (first->m_combination > 1)
        return 2;
    if ((first->m_action != 7 && first->m_action != 11) != 0) {
        first->m_combination = 1;
        return 0;
    }
    memcpy(&set, &first->m_startFlags, 4);
    if (laneCount(*(SStartFlags *)&set) <= 1) {
        first->m_combination = 1;
        return 0;
    }
    if (isBridgeAt(self->m_route, first->m_start) || isTunnelAt(self->m_route, first->m_start)) {
        first->m_combination = 1;
        return 0;
    }
    const SWayEnd *end = (const SWayEnd *)first->m_d04;
    if (flagOf(end->m_flags, 7168) != 5120 && !flagOf(end->m_kind, 2048)) {
        first->m_combination = 1;
        return 0;
    }
    SManeuver *second;
    int next = index + 1;
    switch (findManeuver(self, index, next, &second)) {
    case 1:
        return 1;
    case 5:
        if (!second)
            return 0;
        if (first->m_action == 11) {
            if (first->m_endLength - second->m_startLength <= 799)
                return 0;
            if (first->m_laneKind == 20 && second->m_laneKind == 20 && isSameVectors(first->m_vectors, second->m_vectors)) {
                SVectorPair pair;
                pair.m_direction = first->m_endIndex;
                pair.m_id = *(int *)first->m_d04;
                initVectorSet(&set, &pair);
                setVectors(first->m_vectors, &set);
                return 0;
            }
        }
        break;
    case 6:
        if (second)
            break;
    case 0:
    case 2:
    case 3:
    case 4:
        return 0;
    }
    SManeuver *third;
    isReplaced = 0;
    if (((flagOf(first->m_flags, 256) && first->m_turnKind == 2 && second->m_turnKind == 1)
            || (!flagOf(first->m_flags, 256) && first->m_turnKind == 1 && second->m_turnKind == 2))
        && second->m_action == 11) {
        int isLinked = 1;
        switch (findManeuver(self, index, index + 2, &third)) {
        case 1:
            return 1;
        case 0:
            return 0;
        case 2:
        case 3:
        case 4:
        link:
            if (second->m_isLinked > 0 || second->m_isClose || first->m_endLength - second->m_startLength <= 599) {
                if (!second->m_isSameTurn) {
                    second->m_isLinked = 2;
                    if (isLinked) {
                        addFlag(maneuverFlags(second), 4);
                        addFlag(maneuverFlags(second), 8);
                        second->m_shownKind = 4;
                    }
                    if (!first->m_combination || !second->m_combination) {
                        if (isJoined(self->m_route, first->m_endIndex, second->m_start)) {
                            first->m_combination = 11;
                            second->m_combination = 26;
                        } else {
                            first->m_combination = 10;
                            second->m_combination = 24;
                            removeFlag(maneuverFlags(second), 8);
                        }
                    }
                    rgTrace(s_infoTrace, bABKreuzFirst, index, first->m_combination, second->m_combination);
                    return 2;
                }
            }
            return 0;
        case 5:
        case 6:
            if (!third || !isTurnPair(self, first, third))
                break;
            if (third->m_followCount <= 1 || isJoined(self->m_route, first->m_endIndex, third->m_start)) {
                if (third->m_followDistance + third->m_startLength + 50 >= second->m_endLength)
                    isLinked = 0;
                if (!isLinked && isJoined(self->m_route, first->m_endIndex, second->m_start)) {
                    if (!s_isStraightDropped) {
                        first->m_combination = 10;
                        second->m_combination = 24;
                        third->m_isLinked = -1;
                        goto link;
                    }
                    rgTrace(s_infoTrace, bABKreuzAb, index);
                    removeManeuver(self, next, 0);
                    isStraightRemoved = 1;
                    second = third;
                    if (!isManeuverActive(second))
                        return 0;
                    isReplaced = 1;
                    break;
                }
            }
            goto link;
        }
    }
    if (s_isPairRequired && !isTurnPair(self, first, second))
        return 0;
    if (second->m_followCount > 2) {
        rgTrace(s_infoTrace, bABKreuzCount, second->m_followCount);
        return 0;
    }
    {
        SCrossManeuver combined;
        copyManeuver(&combined, second);
        removeFlag(maneuverFlags(&combined), 16);
        addFlag(maneuverFlags(&combined), 2);
        int isWayJoined = isJoined(self->m_route, first->m_endIndex, combined.m_start);
        if (!isReplaced && second->m_followCount <= 1) {
            rgTrace(s_infoTrace, bABKreuz2xAbfahren);
            if (first->m_action == 11 && second->m_action == 11)
                combined.m_isClose = first->m_endLength - second->m_startLength <= 249;
            else
                combined.m_isClose = first->m_endLength - second->m_startLength <= 499;
            if (s_isForkCombined && first->m_action == 11
                && ((flagOf(*(int *)(first->m_d1c + 4), 256) && first->m_turnKind == 2)
                    || (!flagOf(*(int *)(first->m_d1c + 4), 256) && first->m_turnKind == 1))) {
                rgTrace(s_infoTrace, bABKreuzGabelung);
                first->m_action = 7;
            }
            combined.m_isSameTurn = first->m_action == second->m_action && first->m_turnKind == second->m_turnKind;
            addFlag(maneuverFlags(&combined), 4);
            if (second->m_isClose)
                addFlag(maneuverFlags(&combined), 8);
            else
                removeFlag(maneuverFlags(&combined), 8);
            combined.m_shownKind = 4;
            if (first->m_action == 11) {
                combined.m_combination = 25;
                if (!(second->m_startKind & 0x84000) && !(second->m_startFlags & 7175)
                    && (((unsigned int)second->m_startFlags >> 5) & 7) <= 1 && !combined.m_isClose) {
                    rgTrace(s_infoTrace, bABKreuzAktiviert);
                    combined.m_shownKind = 3;
                    removeFlag(maneuverFlags(&combined), 4);
                }
            } else if (first->m_turnKind == second->m_turnKind) {
                combined.m_combination = 21;
            } else {
                combined.m_combination = 24;
            }
        } else if (maneuverDistance(second) <= 499 && !isStraightRemoved) {
            rgTrace(s_infoTrace, bABKreuzKlein);
            addFlag(maneuverFlags(&combined), 4);
            removeFlag(maneuverFlags(&combined), 8);
            combined.m_combination = 22;
            combined.m_shownKind = 4;
        } else {
            rgTrace(s_infoTrace, bABKreuzGross);
            if (!isWayJoined) {
                rgTrace(s_infoTrace, calcBabKreuzPFB);
                return 0;
            }
            removeFlag(maneuverFlags(&combined), 4);
            removeFlag(maneuverFlags(&combined), 8);
            combined.m_combination = 23;
            int error = calculateTimes(self->m_times, s_request, &combined);
            if (error) {
                rgTrace(s_errorTrace, calcBabKreuzErr, error);
                return 0;
            }
        }
        first->m_combination = 10;
        copyManeuver(second, &combined);
    }
    second->m_isLinked = 2;
    if (first->m_endLength - second->m_startLength <= 79)
        second->m_isClose = 1;
    rgTrace(s_infoTrace, bABKreuzFirst, index, first->m_combination, second->m_combination);
    return 2;
}
