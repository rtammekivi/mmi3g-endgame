#ifndef CGDBREFFINDER_H
#define CGDBREFFINDER_H

#pragma interface

#include "CGdbLineRef.h"
#include "CGdbRawRoute.h"

class CGdb;

class CGdbLineRefCache {
public:
    CGdbLineRefCache(int size);

    void clear() __asm__("FUN_08cad8f0");

    int m_0[5];
};

struct TGdbRefFinderLine {
    TGdbRefFinderLine() {}
    TGdbRefFinderLine(unsigned twid, int x1, int y1, int x2, int y2)
        : m_twid(twid & ~1), m_x1(x1), m_y1(y1), m_x2(x2), m_y2(y2), m_isOdd(twid & 1)
    {
    }

    TGdbRefFinderLine(const TGdbRawRouteVector &first, const TGdbRawRouteVector &second)
        : m_twid(first.m_twid & ~1), m_x1(first.m_x), m_y1(first.m_y), m_x2(second.m_x), m_y2(second.m_y),
          m_isOdd(first.m_twid & 1)
    {
    }

    TGdbRefFinderLine(unsigned twid, const TGdbRawRouteVector &first, const TGdbRawRouteVector &second)
        : m_twid(twid & ~1), m_x1(first.m_x), m_y1(first.m_y), m_x2(second.m_x), m_y2(second.m_y), m_isOdd(twid & 1)
    {
    }

    unsigned m_twid;
    int m_x1;
    int m_y1;
    int m_x2;
    int m_y2;
    char m_isOdd;
};

class CGdbRefFinder {
public:
    enum { OptionWaitForData = 1, OptionUseCache = 2, OptionMetaRoute = 4, ResultError = 367 };

    CGdbRefFinder(const TGdbRefFinderLine &line, short level, CGdbLineRef *references, int maximumReferences, CGdb *gdb,
                  CGdbLineRefCache *cache);

    int findByCoord(int options, int &referenceAmount) __asm__("FUN_08cb6578");
    int findByTwid(int options, int &referenceAmount, int isExact) __asm__("FUN_08cb6ee0");

    TGdbRefFinderLine m_line;
    short m_level;
    CGdbLineRef *m_references;
    int m_maximumReferences;
    CGdb *m_gdb;
    CGdbLineRefCache *m_cache;
};

int findGdbReferences(CGdb *gdb, const TGdbRefFinderLine &line, int isDetailed, CGdbLineRef *references,
                      short level, int maximumReferences, CGdbLineRefCache *cache, int loadAndWait) __asm__("FUN_08cb32dc");

#endif
