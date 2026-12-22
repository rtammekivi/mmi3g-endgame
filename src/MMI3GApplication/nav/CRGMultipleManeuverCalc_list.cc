/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
#include "navManeuvers.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

struct SVectorInfo {
    int m_0;
    int m_kind;
};

struct SRoutePosition {
    int m_0[5];
};

inline int flagsOf(const SManeuver *maneuver, int mask)
{
    return maneuver->m_flags & mask;
}

inline int isWaiting(const SManeuver *maneuver)
{
    return maneuver->m_state >= 1 && maneuver->m_state <= 2;
}

struct SVectorPair {
    int m_id;
    int m_direction;
};

struct SVectorSet {
    int m_0[112];
};

struct SManeuverPool {
    SManeuver m_items[8];
};

struct CRGMultipleManeuverCalc {
    void *m_route;
    int m_state[1526];
    SRoutePosition m_position;
    char m_17f0[640];
    short m_level;
};


extern SManeuver s_maneuverPool[8] __asm__("d_09cc7500");

extern const char delManDAndCopyLater[] __asm__("s_094678f0");

SVectorInfo *vectorInfo(int *vectors) __asm__("FUN_0821e91c");
int roadKindOf(void *route, int kind) __asm__("FUN_08298804");
short maneuverLevel() __asm__("FUN_0828b364");
void initCalcState(int *state, SRoutePosition *position, int mode) __asm__("FUN_0828c83e");
void clearPoint(SManeuverPoint *point) __asm__("FUN_082c30d4");
int routePoint(void *route, SManeuverPoint *point) __asm__("FUN_08297478");
void initRoutePosition(SRoutePosition *position, SManeuverPoint *point, int index, int offset) __asm__("FUN_08295be4");
void destroyRoutePosition(SRoutePosition *position) __asm__("FUN_08295c28");
int isPassed(SManeuver *maneuver) __asm__("FUN_0828b814");
int segmentLength(void *route, int index) __asm__("FUN_08298a14");
void initVectorPair(SVectorPair *pair) __asm__("FUN_082866dc");
void initVectorReader(int *reader) __asm__("FUN_08296ac4");
SVectorPair readVectorPair(int *reader, void *route, int index) __asm__("FUN_08296e68");
void initVectorSet(SVectorSet *set, const SVectorPair *pair) __asm__("FUN_082964e4");
int setVectors(int *vectors, const SVectorSet *set) __asm__("FUN_08296310");
void clearCalcState(int *state) __asm__("FUN_0828c7d4");
void deleteManeuversFrom(CRGMultipleManeuverCalc *self, int number) __asm__("FUN_082c5c30");

SManeuver *followingManeuver(void *const self, int isActiveOnly, SManeuver *maneuver) __asm__("FUN_082c498c");
int isTurnPair(void *const self, SManeuver *first, SManeuver *second) __asm__("FUN_082c4ccc");
int pairDistance(CRGMultipleManeuverCalc *const self, SManeuver *first, SManeuver *second) __asm__("FUN_082c4d38");
void deleteManeuver(CRGMultipleManeuverCalc *const self, int number) __asm__("FUN_082c4f90");
void startCalculation(CRGMultipleManeuverCalc *const self) __asm__("FUN_082c506c");
int passManeuvers(CRGMultipleManeuverCalc *const self, int index) __asm__("FUN_082c534c");
void readManeuverVectors(CRGMultipleManeuverCalc *const self) __asm__("FUN_082c55c8");
void initManeuvers(CRGMultipleManeuverCalc *const self) __asm__("FUN_082c6d84");

SManeuver *followingManeuver(void *const self, int isActiveOnly, SManeuver *maneuver)
{
    SManeuver *following;
    if (!maneuver)
        following = s_maneuvers[1];
    else {
        following = 0;
        for (int i = 1; i <= 6; i++) {
            if (maneuver == s_maneuvers[i]) {
                following = s_maneuvers[i + 1];
                break;
            }
        }
    }
    if (following && isManeuverActive(following))
        return following;
    if ((following && !isActiveOnly) != 0 && isWaiting(following))
        return following;
    return 0;
}

int isTurnPair(void *const self, SManeuver *first, SManeuver *second)
{
    if (isManeuverActive(first) && isManeuverActive(second) && first->m_turnKind == second->m_turnKind) {
        if (flagsOf(first, 256)) {
            if (first->m_turnKind != 2)
                return 0;
        } else if (first->m_turnKind != 1)
            return 0;
        return 1;
    }
    return 0;
}

int pairDistance(CRGMultipleManeuverCalc *const self, SManeuver *first, SManeuver *second)
{
    int distance = 2500;
    if (vectorInfo(first->m_vectors)->m_kind && vectorInfo(second->m_nextVectors)->m_kind) {
        int kind = roadKindOf(self->m_route, vectorInfo(first->m_vectors)->m_kind);
        if (kind != 7 && (kind != 0 && kind != 5) != 0)
            distance = 800;
        if (distance == 2500) {
            kind = roadKindOf(self->m_route, vectorInfo(second->m_nextVectors)->m_kind);
            if (kind != 7 && (kind != 0 && kind != 5) != 0)
                distance = 800;
        }
    }
    return distance;
}

void deleteManeuver(CRGMultipleManeuverCalc *const self, int number)
{
    rgTrace(s_maneuverTrace, delManDAndCopyLater, number);
    SManeuver *deleted = s_maneuvers[number];
    int i;
    for (i = number; i <= 6; i++)
        s_maneuvers[i] = s_maneuvers[i + 1];
    s_maneuvers[i] = deleted;
    resetManeuver(deleted);
}

void startCalculation(CRGMultipleManeuverCalc *const self)
{
    resetManeuver((SManeuver *)&self->m_position);
    initCalcState(self->m_state, &self->m_position, 4);
    self->m_level = maneuverLevel();
    SManeuverPoint point;
    clearPoint(&point);
    if (routePoint(self->m_route, &point)) {
        SRoutePosition position;
        initRoutePosition(&position, &point, -1, 0);
        memcpy(&self->m_position, &position, 20);
        destroyRoutePosition(&position);
    }
}

int passManeuvers(CRGMultipleManeuverCalc *const self, int index)
{
    SManeuver *maneuver = s_maneuvers[1];
    if (!maneuver)
        return 0;
    if (isManeuverActive(maneuver)) {
        if (!isPassed(maneuver))
            return 1;
        deleteManeuver(self, 1);
        while (isManeuverActive(maneuver) && !isLastManeuver(maneuver) && index >= maneuver->m_endIndex)
            deleteManeuver(self, 1);
        goto done;
    }
    if (!isWaiting(maneuver))
        return 1;
    {
        while (index > maneuver->m_index) {
            maneuver->m_length -= segmentLength(self->m_route, maneuver->m_index);
            maneuver->m_index++;
        }
        if (maneuver->m_passed < maneuver->m_index)
            maneuver->m_passed = maneuver->m_index;
        if (maneuver->m_passed > maneuver->m_endIndex || maneuver->m_length <= 0)
            maneuver->m_state = 0;
    }
done:
    return 1;
}

void readManeuverVectors(CRGMultipleManeuverCalc *const self)
{
    for (short i = 1; i <= 7 && isManeuverActive(s_maneuvers[i]); i++) {
        SManeuver *maneuver = s_maneuvers[i];
        if (!isLastManeuver(maneuver)) {
            SVectorPair pair;
            initVectorPair(&pair);
            int reader;
            initVectorReader(&reader);
            pair = readVectorPair(&reader, self->m_route, maneuver->m_endIndex);
            if (pair.m_id && vectorInfo(maneuver->m_vectors)->m_0 != pair.m_id) {
                SVectorSet set;
                initVectorSet(&set, &pair);
                setVectors(maneuver->m_vectors, &set);
            }
        }
    }
}

void initManeuvers(CRGMultipleManeuverCalc *const self)
{
    for (int i = 0; i <= 7; i++)
        s_maneuvers[i] = &s_maneuverPool[i];
    deleteManeuversFrom(self, 0);
    clearCalcState(self->m_state);
}
