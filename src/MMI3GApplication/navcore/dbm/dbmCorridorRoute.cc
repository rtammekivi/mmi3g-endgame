/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc */
#include "dbmCorridor.h"
#include "dbmTrace.h"

enum { ABORT_REQUESTS = 0x10, NO_FE = -1 };

extern const char s_routeState[] __asm__("s_09897824");
extern const char s_noStateRoute[] __asm__("s_09897838");
extern const char s_noInitRoute[] __asm__("s_098978c4");
extern const char s_allocError[] __asm__("s_09897968");
extern const char s_noAllocRoute[] __asm__("s_098979e8");
extern const char s_route[] __asm__("s_09897a70");
extern const char s_noRouteMemory[] __asm__("s_09897a7c");
extern const char s_noDistanceRoute[] __asm__("s_09897b04");
extern const char s_distanceState[] __asm__("s_09897b98");
extern const char s_noNeighbourRoute[] __asm__("s_09897c1c");
extern const char s_addNeighbours[] __asm__("s_09897cac");
extern const char s_levelCancelled[] __asm__("s_09897cc8");
extern const char s_noLevelRoute[] __asm__("s_09897cf8");
extern const char s_corridorLevel[] __asm__("s_09897d8c");
extern STraceChannel traceCorridorLevel __asm__("d_09a5be18");

extern "C" void *memset(void *to, int value, unsigned size);

char *allocateBlock(SMemoryBlock *block, int size) __asm__("FUN_08ec43cc");
void collectGarbage(const char *reason, int size) __asm__("FUN_08ec4408");
void clearBlockCrc(SMemoryBlock *block) __asm__("FUN_08eae588");
void lockBlock(SMemoryBlock *block) __asm__("FUN_08eae854");
int isWayEmpty(SKdvWayPos *position) __asm__("FUN_08ecd61c");
SCorridorRoute *initCorridorRoute(SCorridorRoute *route, SKdvWayPos *position) __asm__("FUN_08ec2194");
int allocateRoute(SCorridorRoute *route, int count, SMemoryBlock *block) __asm__("FUN_08ec226c");
int addNeighbours(SCorridorRoute *route) __asm__("FUN_08ec2478");

void setRouteState(SCorridorRoute *route, int state)
{
    int old = routeState(route);
    if (old == ROUTE_NONE)
        return;
    if (old != state)
        dbmTrace(0, s_routeState, state);
    if (!route)
        dbmTrace(&traceNavError, s_noStateRoute, -1, 171);
    else
        route->m_state = state;
}

SCorridorRoute *initCorridorRoute(SCorridorRoute *route, SKdvWayPos *position)
{
    if (!route) {
        dbmTrace(&traceNavError, s_noInitRoute, -1, 132);
        return 0;
    }
    if (routeState(route) == ROUTE_NONE)
        return route;
    setRouteState(route, ROUTE_CREATED);
    initLoader(&route->m_loader);
    route->m_block = 0;
    route->m_length = 0;
    route->m_level = 0;
    route->m_pivotLength = 0;
    route->m_neighbourCount = 0;
    route->m_level4Length = 0;
    route->m_isReduced = 0;
    route->m_hasEnds = 0;
    route->m_position = position;
    if (!isWayEmpty(position))
        route->m_hasEnds = 1;
    return route;
}

int allocateRoute(SCorridorRoute *route, int count, SMemoryBlock *block)
{
    if (!block || routeState(route) != ROUTE_CREATED) {
        dbmTrace(&traceNavError, s_allocError, -1, 216);
        return -1;
    }
    if (!route) {
        dbmTrace(&traceNavError, s_noAllocRoute, -1, 221);
        return -1;
    }
    if (checkAbort(&route->m_loader, ABORT_REQUESTS))
        return -1;
    count *= sizeof(short);
    setRouteState(route, ROUTE_ALLOCATING);
    char *data = allocateBlock(block, count);
    if (!data) {
        collectGarbage(s_route, count);
        data = allocateBlock(block, count);
        if (!data) {
            dbmTrace(&traceNavError, s_noRouteMemory, -1, 259, count);
            return -1;
        }
    }
    memset(data, 0, count);
    clearBlockCrc(block);
    lockBlock(block);
    route->m_block = block;
    route->m_length = 0;
    route->m_pivotLength = 0;
    route->m_neighbourCount = 0;
    setRouteState(route, ROUTE_ALLOCATED);
    return 0;
}

int feDistance(const SCorridorRoute *route, int fe)
{
    if (!route) {
        dbmTrace(&traceNavError, s_noDistanceRoute, -1, 577);
        return FE_ILLEGAL;
    }
    const short *fes = (const short *)route->m_block->m_data;
    const short *neighbours = fes + (route->m_length + route->m_pivotLength);
    if (fe < 0 || s_dbmHeader->m_feCount <= fe)
        return FE_ILLEGAL;
    unsigned char state = routeState(route);
    if (state != ROUTE_ALLOCATED && state != ROUTE_FILLED && state != ROUTE_READY) {
        dbmTrace(&traceNavError, s_distanceState, -1, 596, state);
        return FE_ILLEGAL;
    }
    short i;
    for (i = 0; i < route->m_length; i++)
        if (fe == fes[i])
            return FE_ON_ROUTE;
    for (i = 0; i < route->m_neighbourCount; i++)
        if (fe == neighbours[i])
            return FE_NEIGHBOUR;
    return FE_OUTSIDE;
}

int addNeighbours(SCorridorRoute *route)
{
    short index = 0;
    if (routeState(route) != ROUTE_FILLED)
        return -1;
    if (!route) {
        dbmTrace(&traceNavError, s_noNeighbourRoute, -1, 432);
        return -1;
    }
    dbmTrace(0, s_addNeighbours);
    const short *fes = (const short *)route->m_block->m_data;
    short *ends = (short *)fes + route->m_length;
    short *neighbours = ends + route->m_pivotLength;
    route->m_neighbourCount = index;
    if (route->m_pivotLength <= 0) {
        setRouteState(route, ROUTE_READY);
        return 0;
    }
    if (route->m_length <= 0) {
        setRouteState(route, ROUTE_READY);
        return 0;
    }
    SNeighbourIterator outer;
    SNeighbourIterator inner;
    for (int fe = firstNeighbour(fes[0], &outer); fe != NO_FE; fe = nextNeighbour(&outer)) {
        for (int next = firstNeighbour(fe, &inner); next != NO_FE; next = nextNeighbour(&inner)) {
            if (fes[1] == next) {
                if (feDistance(route, fe) == FE_OUTSIDE) {
                    neighbours[route->m_neighbourCount] = fe;
                    route->m_neighbourCount++;
                }
                break;
            }
        }
    }
    ends[0] = route->m_neighbourCount;
    for (; index + 1 < route->m_pivotLength; index++) {
        for (int fe = firstNeighbour(fes[index], &outer); fe != NO_FE; fe = nextNeighbour(&outer)) {
            if (feDistance(route, fe) == FE_OUTSIDE) {
                neighbours[route->m_neighbourCount] = fe;
                route->m_neighbourCount++;
            }
        }
        ends[index + 1] = route->m_neighbourCount;
    }
    setRouteState(route, ROUTE_READY);
    return 0;
}

int corridorLevel(const SCorridorRoute *route)
{
    int level = 5;
    unsigned char state = routeState(route);
    if (state != ROUTE_FILLED && state != ROUTE_READY) {
        dbmTrace(&traceDbm, s_levelCancelled, state);
        return 0;
    }
    if (!route) {
        dbmTrace(&traceNavError, s_noLevelRoute, -1, 647);
        return 0;
    }
    if (route->m_level > 0)
        return route->m_level;
    const short *fes = (const short *)route->m_block->m_data;
    for (short i = 0; i < route->m_length; i++) {
        int type = corridorType(fes[i]);
        if (type < level)
            level = type;
    }
    dbmTrace(&traceCorridorLevel, s_corridorLevel, level);
    return level;
}
