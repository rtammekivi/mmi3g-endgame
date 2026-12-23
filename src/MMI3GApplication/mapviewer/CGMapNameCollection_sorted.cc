/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

class CGMapNameElementStyle {
public:
    virtual void style0();
    virtual void style1();
    virtual int isShown();
    virtual int isVisible();
    virtual void style4();
    virtual void style5();
    virtual void style6();
    virtual int hasText();
};

class CGMapStyleStreetSignHandler {
public:
    CGMapNameElementStyle &sign(unsigned type) __asm__("FUN_09271dbc");
};

class CGMapStyleStreetHandler {
public:
    CGMapNameElementStyle *style(const SGMapNameShapeInfo &info) __asm__("FUN_09268db4");
};

class CGMapStyleAreaHandler {
public:
    CGMapNameElementStyle *area(const SGMapNameShapeInfo &info, int height) __asm__("FUN_09272200");
};

class CGMapStyleHandler {
public:
    int m_0[320];
    CGMapStyleAreaHandler m_areas;
    int m_1284[16];
    CGMapStyleStreetHandler m_streets;
    int m_1352[152];
    CGMapStyleStreetSignHandler m_streetSigns;
};

void releaseCandidates(SGMapNameCandidate *candidates) __asm__("FUN_09294000");

static inline unsigned lacksKind(unsigned kinds, int kind)
{
    return ((kinds >> kind) ^ 1) & 1;
}

inline int CGMapNameCollection::collectNames(unsigned short tile, int isSorted)
{
    if (m_candidates[tile])
        releaseCandidates(m_candidates[tile]);
    SGMapNameSize size;
    m_candidates[tile] = collectCandidates(size, isSorted, tile);
    return !m_candidates[tile];
}

inline int CGMapNameCollection::isPointUnused(unsigned short tile, unsigned kinds) const
{
    const unsigned short &type = elementClass(tile);
    int isUnused = 0;
    if ((type >= SGMapNameShapeInfo::FirstCity && type <= SGMapNameShapeInfo::LastCity
         && (lacksKind(kinds, 4) || m_tiles->cityCount(tile) >= m_tiles->maximumCityCount(tile)))
        || (type == 1 && lacksKind(kinds, 12)) || (type == 212 && lacksKind(kinds, 11)) || type == 211)
        isUnused = 1;
    return isUnused;
}

inline void CGMapNameCollection::startTile(unsigned short tile, unsigned kinds)
{
    int isStarted = 0;
    int isUnused;
    do {
        isUnused = 0;
        if (isStarted)
            m_tiles->nameIndex(tile) += m_items[tile].m_nameCount + 1;
        isStarted = 1;
        if (!nextName(tile))
            break;
        switch (m_elementKinds[tile]) {
        case 1:
            m_tiles->describe(tile, m_items[tile].m_element, m_poiInfos[tile]);
            isUnused = isPointUnused(tile, kinds);
            break;
        case 2:
            if (m_items[tile].m_signType) {
                isUnused = ((kinds >> 2) ^ 1) & 1;
                if (!isUnused) {
                    m_signStyles[tile] = &m_styles->m_streetSigns.sign(m_items[tile].m_signType);
                    isUnused = !m_signStyles[tile]->isShown();
                    if (!isUnused)
                        isUnused = collectNames(tile, 1);
                }
            } else {
                m_tiles->describe(tile, m_items[tile].m_element, m_poiInfos[tile]);
                if ((m_poiInfos[tile].m_type == 1 && lacksKind(kinds, 3))
                    || (m_poiInfos[tile].m_type == 3 && elementClass(tile) == 9 && lacksKind(kinds, 7)))
                    isUnused = 1;
                if (!isUnused) {
                    m_lineStyles[tile] = m_styles->m_streets.style(m_poiInfos[tile]);
                    if (!m_lineStyles[tile]->isShown() || !m_lineStyles[tile]->hasText())
                        isUnused = 1;
                    if (!isUnused)
                        isUnused = collectNames(tile, 1);
                }
            }
            break;
        case 5:
            isUnused = ((kinds >> 5) ^ 1) & 1;
            if (!isUnused) {
                m_tiles->describe(tile, m_items[tile].m_element, m_poiInfos[tile]);
                m_areaStyles[tile] = m_styles->m_areas.area(m_poiInfos[tile], 0);
                if (!m_areaStyles[tile] || !m_areaStyles[tile]->isVisible() || !m_areaStyles[tile]->isShown())
                    isUnused = 1;
                if (!isUnused)
                    isUnused = collectNames(tile, 0);
            }
            break;
        default:
            isUnused = 1;
        }
    } while (isUnused == 1);
}

void CGMapNameCollection::startPresorted(int, unsigned kinds)
{
    unsigned i = 0;
    m_356 = 0;
    m_candidateTileCount = 0;
    for (; i < m_selectedTileCount; i++) {
        unsigned short tile = m_selectedTiles[i];
        m_elementKinds[tile] = 0;
        m_signStyles[tile] = 0;
        m_lineStyles[tile] = 0;
        m_areaStyles[tile] = 0;
        if (m_candidates[tile]) {
            releaseCandidates(m_candidates[tile]);
            m_candidates[tile] = 0;
        }
        m_tiles->nameIndex(tile) = 0;
        m_tiles->cityCount(tile) = 0;
        m_tiles->maximumCityCount(tile) = -1;
        m_candidateTiles[m_candidateTileCount] = tile;
        m_candidateTileCount++;
        if (!m_tiles->isMap(tile))
            hbAssertFailed(2234, mapNameFile);
    }
    while (--m_candidateTileCount >= 0)
        startTile(m_candidateTiles[m_candidateTileCount], kinds);
}
