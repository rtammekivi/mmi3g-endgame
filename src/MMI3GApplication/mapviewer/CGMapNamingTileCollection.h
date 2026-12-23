#ifndef CGMAPNAMINGTILECOLLECTION_H
#define CGMAPNAMINGTILECOLLECTION_H

#pragma interface
#include "CGMapName.h"
#include "CGMapNameTiles.h"

struct SGMapNamingTile {
    enum { KindMap, KindPoi };
    int isTile(unsigned long long tile) const { return tile == m_id; }
    int isSame(const unsigned long long &tile) const { return tile == m_id; }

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
    unsigned short m_cityCount;
    float m_factor;
    int m_priority;
    short m_108;
    unsigned short m_maximumCityCount;
};

class CGMapNamingTileCollection {
public:
    enum { MaxTiles = 150, NotFound = 0xffff };

    void remove(unsigned index) __asm__("FUN_092a2b84");
    void allocateMarks(unsigned index, int type, unsigned first, unsigned last) __asm__("FUN_092a2d88");
    void clearMarks(unsigned index, int type) __asm__("FUN_092a2e94");
    void mark(unsigned index, unsigned element, int type, int isMarked) __asm__("FUN_092a2f38");
    int isMarked(unsigned index, unsigned element, int type) const __asm__("FUN_092a2ff0");
    int isValid(unsigned index) const { return index < m_count; }
    int isInvalid(unsigned short index) const { return index >= m_count; }
    unsigned count() const { return m_count; }
    const unsigned short &count2() const { return m_count; }
    unsigned nextName(unsigned short index) const { return m_tiles[index].m_nextName; }
    unsigned &nextElement(unsigned short index) { return m_tiles[index].m_nextElement; }
    const unsigned &nextElement(unsigned short index) const { return m_tiles[index].m_nextElement; }
    unsigned &nameIndex(unsigned short index) { return m_tiles[index].m_nextName; }
    unsigned short &cityCount(unsigned short index) { return m_tiles[index].m_cityCount; }
    unsigned short &maximumCityCount(unsigned short index) { return m_tiles[index].m_maximumCityCount; }
    int hasId(unsigned short index, const unsigned long long &tile) const { return tile == m_tiles[index].m_id; }
    void skipName(unsigned short index) { m_tiles[index].m_nextName++; }
    int hasName(unsigned short index) const { return m_tiles[index].m_nextName < m_tiles[index].m_endName; }
    int contains(const unsigned &index) const { return index < m_count; }
    void setFactor(unsigned short index, float factor) { m_tiles[index].m_factor = factor; }
    const CGNamingTileDataPtr &data(unsigned short index) const { return m_data[index]; }
    const CGMapNameRect &bounds(unsigned short index) const { return m_tiles[index].m_bounds; }
    const SGMapNamingTile &tile(unsigned short index) const { return m_tiles[index]; }
    SGMapNamingTile &tile(unsigned short index) { return m_tiles[index]; }
    int name(unsigned tile, unsigned index, int language, SGMapNamingItem *item) const { return m_data[tile].geometry()->name(index, language, 0, 0, item); }
    int nameAt(unsigned short tile, unsigned index, int language, SGMapNamingItem *item) const { return m_data[tile].geometry()->name(index, language, 0, 0, item); }
    unsigned short indexOf(unsigned long long tile) const
    {
        unsigned short index = 0;
        while (index < m_count && m_tiles[index].m_id != tile)
            index++;
        if (index >= m_count)
            index = NotFound;
        return index;
    }
    void limits(unsigned short index, unsigned short element, SGMapNameShapeLimits &limits) const { m_data[index].geometry()->limits(element, limits); }
    void describe(unsigned short index, unsigned short element, SGMapNameShapeInfo &info) const { m_data[index].geometry()->describe(element, info); }
    const unsigned &endName(unsigned short index) const { return m_tiles[index].m_endName; }
    int flags(unsigned short index) const { return m_count > index ? m_tiles[index].m_flags : m_tiles[0].m_flags; }
    int isMap(unsigned short index) const { return index < m_count && m_tiles[index].m_kind == SGMapNamingTile::KindMap; }
    const int &isLoaded(unsigned short index) const { return m_count > index ? m_tiles[index].m_4 : m_tiles[MaxTiles - 1].m_4; }
    int &loaded(unsigned short index) { return m_count > index ? m_tiles[index].m_4 : m_tiles[MaxTiles - 1].m_4; }
    const int &isRemoved(unsigned short index) const { return m_count > index ? m_tiles[index].m_0 : m_tiles[MaxTiles - 1].m_0; }
    const int &isPending(unsigned short index) const { return m_count > index ? m_tiles[index].m_8 : m_tiles[MaxTiles - 1].m_8; }
    int isPoiTile(unsigned index) const { return index < m_count && m_tiles[index].m_kind == SGMapNamingTile::KindPoi; }
    const int &level(unsigned short index) const { return m_tiles[index].m_level; }
    unsigned long long id(unsigned short index) const { return m_tiles[index].m_id; }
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
