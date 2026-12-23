#ifndef CGMAPNAMINGTILECOLLECTION_H
#define CGMAPNAMINGTILECOLLECTION_H

#pragma interface
#include "CGMapName.h"
#include "CGMapNameTiles.h"

struct SGMapNamingTile {
    enum { KindMap, KindPoi };

    int m_0;
    int m_4;
    int m_8;
    int m_flags;
    unsigned m_first[2];
    unsigned m_last[2];
    unsigned char *m_marks[2];
    int m_firstName;
    int m_nameCount;
    int m_kind;
    CGMapNameRect m_bounds;
    unsigned m_nextElement;
    int m_72;
    unsigned m_nextName;
    unsigned m_endName;
    unsigned long long m_id;
    int m_level;
    short m_offsetX;
    short m_offsetY;
    float m_factor;
    int m_priority;
    short m_108;
    short m_110;
};

class CGMapNamingTileCollection {
public:
    enum { MaxTiles = 150, NotFound = 0xffff };

    void clearMarks(unsigned index, int type) __asm__("FUN_092a2e94");
    void mark(unsigned index, unsigned element, int type, int isMarked) __asm__("FUN_092a2f38");
    int isMarked(unsigned index, unsigned element, int type) const __asm__("FUN_092a2ff0");
    int isValid(unsigned index) const { return index < m_count; }
    unsigned short indexOf(unsigned long long tile) const
    {
        unsigned short index = 0;
        while (index < m_count && m_tiles[index].m_id != tile)
            index++;
        if (index >= m_count)
            index = NotFound;
        return index;
    }
    int isPoi(unsigned short index) const { return index < m_count && m_tiles[index].m_kind == SGMapNamingTile::KindPoi; }
    unsigned firstElement(unsigned short index) const { return index < m_count ? m_tiles[index].m_first[0] : 0xffffffff; }
    unsigned lastElement(unsigned short index) const { return index < m_count ? m_tiles[index].m_last[0] : 0xffffffff; }
    const CGMapNameGeometry *geometry(unsigned index) const { return m_data[index].geometry(); }

    unsigned short m_count;
    CGNamingTileDataPtr m_data[MaxTiles];
    int m_604[300];
    SGMapNamingTile m_tiles[MaxTiles];
};

#endif
