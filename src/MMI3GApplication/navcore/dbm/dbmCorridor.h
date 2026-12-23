#ifndef DBMCORRIDOR_H
#define DBMCORRIDOR_H

#include "../kdv/kdvWay.h"
#include "dbmData.h"

enum ERouteState {
    ROUTE_NONE,
    ROUTE_CREATED,
    ROUTE_ALLOCATING,
    ROUTE_ALLOCATED,
    ROUTE_FILLED,
    ROUTE_READY
};

enum ECorridorState { CORRIDOR_IDLE, CORRIDOR_STARTED, CORRIDOR_LOADING, CORRIDOR_LOADED, CORRIDOR_ABORTED };

enum EFeDistance { FE_ILLEGAL, FE_ON_ROUTE, FE_NEIGHBOUR, FE_OUTSIDE };

enum { LAYER_1 = 1, LEVEL_NEIGHBOUR = 2, LEVEL_ROUTE = 4, LEVEL_END = 5 };

struct SCorridorLoader {
    int m_state;
    int m_unknown4;
    int m_isActive;
    int m_unknown12;
};

struct SCorridorRoute {
    char m_state;
    char m_isReduced;
    char m_hasEnds;
    short m_level;
    short m_length;
    short m_pivotLength;
    short m_neighbourCount;
    short m_level4Length;
    SMemoryBlock *m_block;
    SKdvWayPos *m_position;
    SCorridorLoader m_loader;
};

struct SNeighbourIterator {
    int m_offset;
};

struct SNavState {
    char m_unknown0[188];
    int m_unknown188[9];
    int m_jobStatus;
    char m_unknown228[16];
    short m_startFe;
    SAreaList m_startFes;
};

extern SNavState s_navState __asm__("d_09d22aa4");
extern short s_startFe __asm__("d_09d22b98");

static inline SNavState *navState()
{
    return &s_navState;
}

int firstNeighbour(int fe, SNeighbourIterator *iterator) __asm__("FUN_08278188");
int nextNeighbour(SNeighbourIterator *iterator) __asm__("FUN_08278138");
int isScoutFe(int fe) __asm__("FUN_08eb4c78");

unsigned char routeState(const SCorridorRoute *route) __asm__("FUN_08ec20fc");
int isRouteReady(const SCorridorRoute *route) __asm__("FUN_08ec2238");
void setRouteState(SCorridorRoute *route, int state) __asm__("FUN_08ec2130");
int feDistance(const SCorridorRoute *route, int fe) __asm__("FUN_08ec2384");
int corridorLevel(const SCorridorRoute *route) __asm__("FUN_08ec260c");
int updateRouteFe(SCorridorRoute *route, int index) __asm__("FUN_08ec2a60");
int updateNeighbours(SCorridorRoute *route, int index) __asm__("FUN_08ec2b20");

int externalRequests() __asm__("FUN_08ec307c");
void setLoaderActivity(SCorridorLoader *loader, int activity) __asm__("FUN_08ec30ac");
void setLoaderState(SCorridorLoader *loader, int state) __asm__("FUN_08ec30e4");
int checkAbort(SCorridorLoader *loader, unsigned requests) __asm__("FUN_08ec3118");
SCorridorLoader *initLoader(SCorridorLoader *loader) __asm__("FUN_08ec31d8");
int isLoaderActive(SCorridorLoader *loader) __asm__("FUN_08ec3264");
void startLoading(SCorridorLoader *loader) __asm__("FUN_08ec3298");
int isLegalFe(int fe) __asm__("FUN_08ec3368");
int corridorType(int fe) __asm__("FUN_08ec33d4");
unsigned loadedCorridorParts(int fe) __asm__("FUN_08ec3488");
short loadCorridorFe(int fe, int level, SCorridorLoader *loader) __asm__("FUN_08ec34e8");
int unloadParts(int fe, int layer, int parts) __asm__("FUN_08ec4430");

#endif
