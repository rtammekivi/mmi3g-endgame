#ifndef CTMCROADEXPANSION_H
#define CTMCROADEXPANSION_H

#include "tmcRoute.h"

struct STmcPathPosition {
    int m_segment;
    int m_distance;
    int m_time;
};

class CTmcOpenRoad {
public:
    int isFinished() __asm__("FUN_0826741c");
    int hasNext() __asm__("FUN_08261f7c");
    void reset() __asm__("FUN_08266ca2");
    int isUsed() __asm__("FUN_08266c8c");

    STmcPathPosition m_start;
    STmcPathPosition m_end;
    STmcRoadKey m_road;
};

class CTmcPathFilter {
public:
    virtual int accept();

    int m_isActive;
};

class CTmcPath;

class CTmcRoadExpansion {
public:
    CTmcRoadExpansion(CTmcRouteList *list);

    int isFinished() __asm__("FUN_0826741c");
    int hasNext() __asm__("FUN_08261f7c");
    void reset() __asm__("FUN_08266cb4");
    void finish(CTmcOpenRoad *road) __asm__("FUN_08266d38");
    int move(const STmcPathPosition *position, int count, const STmcRoadKey *roads) __asm__("FUN_08266e70");
    int close(const STmcPathPosition *position) __asm__("FUN_08267140");
    int follow(const STmcPathPosition *position, unsigned link) __asm__("FUN_08267190");
    int expand(CTmcPath *path, CTmcPathFilter *filter) __asm__("FUN_082672e0");

    CTmcRouteList *m_list;
    int m_last;
    int m_needed;
    int m_isLimited;
    int m_segment;
    unsigned m_link;
    CTmcOpenRoad m_roads[10];
};

#endif
