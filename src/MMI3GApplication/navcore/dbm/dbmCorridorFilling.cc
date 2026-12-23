/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-if-conversion */
#include "dbmCorridor.h"
#include "dbmTrace.h"

enum { NO_FE = -1, ABORT_REQUESTS = 0x10 };

extern const char s_noCorridorRoute[] __asm__("s_098983e4");
extern const char s_updateCorridor[] __asm__("s_09898474");

int updateCorridor(SCorridorRoute *route) __asm__("FUN_08ec2be8");

int updateCorridor(SCorridorRoute *route)
{
    if (!route) {
        dbmTrace(&traceNavError, s_noCorridorRoute, -1, 826);
        return -1;
    }
    dbmTrace(&traceDbm, s_updateCorridor, route->m_level, route->m_length);
    if (!isRouteReady(route))
        return -1;
    if (checkAbort(&route->m_loader, ABORT_REQUESTS))
        return -1;
    short k = 0;
    updateRouteFe(route, 0);
    updateRouteFe(route, 1);
    if (isRouteReady(route) && corridorLevel(route) <= 1) {
        for (; k <= 1; k++) {
            SNeighbourIterator iterator;
            int fe = firstNeighbour(((const short *)route->m_block->m_data)[k], &iterator);
            for (; fe != NO_FE; fe = nextNeighbour(&iterator))
                if (corridorType(fe) == 1 && feDistance(route, fe) == FE_ON_ROUTE)
                    loadCorridorFe(fe, LEVEL_NEIGHBOUR, &route->m_loader);
        }
    }
    for (short i = 0; i <= 2; i++)
        updateNeighbours(route, i);
    for (short i = 2; i < route->m_length; i++) {
        if (updateRouteFe(route, i))
            break;
        if (updateNeighbours(route, (short)(i + 1)))
            break;
    }
    return 0;
}
