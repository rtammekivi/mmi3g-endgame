/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmCorridor.h"
#include "dbmTrace.h"

enum { NO_FE = -1, NEIGHBOUR_PARTS = 0x80, ALL_PARTS = 0x13d8, ABORT_REQUESTS = 0x10 };

extern const char s_init[] __asm__("s_09897da4");
extern const char s_noInitRoute[] __asm__("s_09897db8");
extern const char s_notLayer1[] __asm__("s_09897e3c");
extern const char s_routeEmpty[] __asm__("s_09897eb0");
extern const char s_allocFailed[] __asm__("s_09897f28");
extern const char s_routeTooLong[] __asm__("s_09897f40");
extern const char s_noLayer1[] __asm__("s_09897fdc");
extern const char s_fakeTarget[] __asm__("s_0989806c");
extern const char s_noPivotRoute[] __asm__("s_09898094");
extern const char s_off[] __asm__("s_09898130");
extern const char s_on[] __asm__("s_09898134");
extern const char s_scoutFlag[] __asm__("s_09898138");
extern const char s_pivotDecreased[] __asm__("s_09898150");
extern const char s_noLevel4Route[] __asm__("s_09898178");
extern const char s_updateFe[] __asm__("s_09898208");
extern const char s_noUpdateRoute[] __asm__("s_0989823c");
extern const char s_negativeIndex[] __asm__("s_098982d8");
extern const char s_noNeighbourRoute[] __asm__("s_09898350");
extern const char s_reduceCorridor[] __asm__("s_098984a0");
extern const char s_reduceFe[] __asm__("s_098984b8");
extern const char s_unloadFe[] __asm__("s_098984cc");
extern const char s_noReduceRoute[] __asm__("s_098984e0");
extern const char s_reduced[] __asm__("s_09898570");
extern const char s_noRewindRoute[] __asm__("s_09898588");
extern const char s_position[] __asm__("s_09898620");
extern const char s_rewind[] __asm__("s_09898654");

void openPosition(SKdvWayPos *position, SKdvWayPos *from) __asm__("FUN_08eccc34");
unsigned nextTwid(SKdvWayPos *position) __asm__("FUN_08ecd2a8");
unsigned previousTwid(SKdvWayPos *position) __asm__("FUN_08ecd33c");
unsigned currentTwid(SKdvWayPos *position) __asm__("FUN_08ecd214");
int positionIndex(SKdvWayPos *position) __asm__("FUN_08eccd98");
int seekIndex(SKdvWayPos *position, int index) __asm__("FUN_08ecccf4");
void splitBlockNumber(int block, short *fe, short *layer) __asm__("FUN_08ea4174");
int usedMemory() __asm__("FUN_08235cbc");
int unloadFe(int fe, int layer) __asm__("FUN_08ea5abc");
int initRoute(SCorridorRoute *route) __asm__("FUN_08ec26c8");
void setPivotLength(SCorridorRoute *route, int mode) __asm__("FUN_08ec28d8");
void setLevel4Length(SCorridorRoute *route, int mode) __asm__("FUN_08ec29f0");
int reduceCorridor(SCorridorRoute *route) __asm__("FUN_08ec2d4c");
void rewindRoute(SCorridorRoute *route) __asm__("FUN_08ec2eb4");

int initRoute(SCorridorRoute *route)
{
    int lastFe = NO_FE;
    dbmTrace(0, s_init);
    if (!route) {
        dbmTrace(&traceNavError, s_noInitRoute, -1, 302);
        return -1;
    }
    if (!route->m_position)
        return -1;
    if (routeState(route) != ROUTE_ALLOCATED)
        return -1;
    short *fes = (short *)route->m_block->m_data;
    short capacity = (unsigned)route->m_block->m_size / sizeof(short);
    short fe;
    short layer;
    SKdvWayPos position;
    openPosition(&position, route->m_position);
    unsigned twid;
    while ((twid = nextTwid(&position)) != 0) {
        splitBlockNumber(twid >> 16, &fe, &layer);
        if (fe == lastFe)
            continue;
        lastFe = fe;
        if (feDistance(route, fe) != FE_OUTSIDE)
            continue;
        if (layer != LAYER_1)
            dbmTrace(&traceNavError, s_notLayer1, -1, 345);
        if (route->m_length >= capacity) {
            dbmTrace(&traceDbm, s_allocFailed);
            return -1;
        }
        fes[route->m_length] = fe;
        route->m_length++;
    }
    if (route->m_length <= 0) {
        dbmTrace(&traceNavError, s_routeEmpty, -1, 363);
        return -1;
    }
    SAreaIterator iterator;
    for (iterator.m_index = 0; iterator.m_index < s_dbmData->m_targetFes.m_count; iterator.m_index++) {
        fe = s_dbmData->m_targetFes.m_areas[iterator.m_index];
        if (feDistance(route, fe) != FE_OUTSIDE)
            continue;
        if (!isFeLoaded(fe, LAYER_1)) {
            dbmTrace(&traceNavError, s_noLayer1, -1, 381, fe);
            continue;
        }
        if (route->m_length >= capacity) {
            dbmTrace(&traceNavError, s_routeTooLong, -1, 387, capacity, fe);
            break;
        }
        dbmTrace(&traceDbm, s_fakeTarget, fe);
        fes[route->m_length] = fe;
        route->m_length++;
    }
    setRouteState(route, ROUTE_FILLED);
    route->m_level = corridorLevel(route);
    return 0;
}

void setPivotLength(SCorridorRoute *route, int mode)
{
    if (corridorLevel(route) <= 0)
        return;
    if (!route) {
        dbmTrace(&traceNavError, s_noPivotRoute, -1, 707);
        return;
    }
    route->m_pivotLength = route->m_length + 1;
    if (corridorLevel(route) == 5) {
        const char *flag;
        if (isScoutFe(s_startFe) > 0) {
            flag = s_on;
            route->m_pivotLength = 0;
        } else {
            flag = s_off;
        }
        dbmTrace(&traceDbm, s_scoutFlag, flag);
    }
    if (corridorLevel(route) == 1) {
        switch (mode) {
        case 0:
            route->m_pivotLength = 0;
            break;
        case 1:
            route->m_pivotLength = 0;
            break;
        case 2:
            route->m_pivotLength = 1;
            break;
        default:
            if (route->m_pivotLength > 3)
                route->m_pivotLength = 3;
            break;
        }
    }
    int capacity = ((unsigned)route->m_block->m_size / sizeof(short)) - s_dbmHeader->m_feCount;
    if (capacity < 0)
        capacity = 0;
    if (route->m_pivotLength > capacity) {
        dbmTrace(&traceDbm, s_pivotDecreased);
        route->m_pivotLength = capacity;
    }
}

void setLevel4Length(SCorridorRoute *route, int mode)
{
    int level = corridorLevel(route);
    if (level <= 0)
        return;
    if (!route) {
        dbmTrace(&traceNavError, s_noLevel4Route, -1, 790);
        return;
    }
    if (level > 1)
        route->m_level4Length = route->m_length;
    else if (mode == 0)
        route->m_level4Length = 0;
    else
        route->m_level4Length = 2;
}

int updateRouteFe(SCorridorRoute *route, int index)
{
    dbmTrace(0, s_updateFe, index);
    if (!isRouteReady(route))
        return -1;
    if (!route) {
        dbmTrace(&traceNavError, s_noUpdateRoute, -1, 890);
        return -1;
    }
    if (index < 0) {
        dbmTrace(&traceNavError, s_negativeIndex, -1, 896);
        return -1;
    }
    if (route->m_length <= index)
        return 0;
    int fe = ((const short *)route->m_block->m_data)[index];
    int level;
    if (route->m_hasEnds && (index == 0 || index + 1 == route->m_length))
        level = LEVEL_END;
    else if (route->m_level4Length > index)
        level = LEVEL_ROUTE;
    else
        level = LEVEL_NEIGHBOUR;
    return loadCorridorFe(fe, level, &route->m_loader);
}

static inline const short *fesOf(const SCorridorRoute *route)
{
    return (const short *)route->m_block->m_data;
}


int updateNeighbours(SCorridorRoute *route, int index)
{
    int error = 0;
    if (!isRouteReady(route))
        return -1;
    if (!route) {
        dbmTrace(&traceNavError, s_noNeighbourRoute, -1, 1028);
        return -1;
    }
    if (route->m_pivotLength <= index)
        return 0;
    const short *ends = (const short *)route->m_block->m_data + route->m_length;
    short start = 0;
    if (index > 0)
        start = ends[index - 1];
    int end = ends[index];
    for (short i = start; i < end; i++) {
        const short *neighbours = fesOf(route) + route->m_length + route->m_pivotLength;
        error = loadCorridorFe(neighbours[i], LEVEL_NEIGHBOUR, &route->m_loader);
        if (error)
            break;
    }
    return error;
}

int reduceCorridor(SCorridorRoute *route)
{
    int before = usedMemory();
    dbmTrace(&traceDbm, s_reduceCorridor);
    if (!isRouteReady(route))
        return -1;
    for (short fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
        if (corridorType(fe) <= 0)
            continue;
        if (fe == navState()->m_startFe)
            continue;
        if (containsArea(&s_dbmData->m_targetFes, fe))
            continue;
        switch (feDistance(route, fe)) {
        case FE_NEIGHBOUR:
            dbmTrace(&traceDbm, s_reduceFe, fe);
            unloadFe(fe, 2);
            unloadParts(fe, LAYER_1, NEIGHBOUR_PARTS);
            break;
        case FE_OUTSIDE:
            dbmTrace(0, s_unloadFe, fe);
            if (corridorLevel(route) == 5)
                unloadFe(fe, 2);
            else
                unloadParts(fe, LAYER_1, ALL_PARTS);
            break;
        }
    }
    if (!route) {
        dbmTrace(&traceNavError, s_noReduceRoute, -1, 1216);
        return -1;
    }
    if (before != usedMemory()) {
        dbmTrace(0, s_reduced);
        route->m_isReduced = 1;
    }
    return 0;
}


void rewindRoute(SCorridorRoute *route)
{
    if (routeState(route) == ROUTE_NONE)
        return;
    if (!route) {
        dbmTrace(&traceNavError, s_noRewindRoute, -1, 1248);
        return;
    }
    SKdvWayPos *position = route->m_position;
    dbmTrace(&traceDbm, s_position, positionIndex(position));
    if (!route->m_isReduced) {
        seekIndex(position, -1);
    } else {
        short fe;
        short previous;
        short layer;
        unsigned twid = currentTwid(position);
        if (twid)
            splitBlockNumber(twid >> 16, &fe, &layer);
        else
            fe = NO_FE;
        while (feDistance(route, fe) == FE_ON_ROUTE) {
            do {
                twid = previousTwid(position);
                if (twid)
                    splitBlockNumber(twid >> 16, &previous, &layer);
                else
                    previous = NO_FE;
            } while (previous == fe);
            fe = previous;
        }
    }
    dbmTrace(&traceDbm, s_rewind, positionIndex(position));
}
