/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI14SGMapTargetPoiEixEi=0x09283298 */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

class CGMapStylePOIHandler {
public:
    CGMapStylePOI *find(int id, unsigned subId) __asm__("FUN_09273004");
};

class CGMapStyleHandler {
public:
    CGMapStylePOI *findPoi(const SGMapNameShapeInfo &info, unsigned subId)
    {
        if (info.m_type == 6)
            return m_points.find(info.m_class, subId);
        return 0;
    }

    int m_0[268];
    CGMapStylePOIHandler m_points;
};

static inline int classify(const CGNamingTileDataPtr &data, int element, unsigned short *subClass, int value = 0)
{
    return data->classify(element, value, value, value, value, subClass, value);
}

SGMapNameSource *CGMapNameCollection::findPoi(unsigned long long tile, unsigned short element, int low, int high, int isForced, int isAll)
{
    SGMapNameSource *source = 0;
    int i = isAll ? (int)m_tiles->count() : (int)m_selectedTileCount;
    for (i--; i >= 0; i--) {
        unsigned index = isAll ? (unsigned short)i : (unsigned short)m_selectedTiles[i];
        if (tile == m_tiles->m_tiles[index].m_id && m_tiles->isPoiTile(index)) {
            SGMapNameShapeInfo info;
            SGMapNameShapeLimits limits;
            unsigned short subClass = 0;
            m_tiles->geometry(index)->describe(element, info);
            m_tiles->geometry(index)->limits(element, limits);
            classify(m_tiles->data(index), element, &subClass);
            if (isForced || (info.m_rank >= m_minimumRank && isTypeVisible(info.m_class))) {
                CGMapStylePOI *style = m_styles->findPoi(info, subClass);
                if (style && style->isVisible()) {
                    m_containerSource.m_type = 6;
                    m_containerSource.m_priority = info.m_class;
                    m_containerSource.m_element = element;
                    m_containerSource.m_tile = tile;
                    m_containerSource.m_globalLow = m_tiles->geometry(index)->property(element, 6);
                    m_containerSource.m_globalHigh = m_tiles->geometry(index)->property(element, 5);
                    m_containerSource.m_style = style;
                    SGMapNameSource *poi = &m_containerSource;
                    poi->m_position = SGMapNamePoint(limits.m_left, limits.m_top);
                    source = poi;
                }
            }
            break;
        }
    }
    if (!source) {
        for (int i = 0; i < m_pois.count(); i++) {
            if ((m_pois[i].m_kind == SGMapTargetPoi::ByElement && element == m_pois[i].m_low && tile == (unsigned)m_pois[i].m_high)
                || (m_pois[i].m_kind == SGMapTargetPoi::ByObjectId && high == m_pois[i].m_high && low == m_pois[i].m_low)) {
                m_containerSource.m_state = 1;
                m_containerSource.m_type = 6;
                m_containerSource.m_priority = m_pois[i].m_type;
                m_containerSource.m_element = element;
                m_containerSource.m_tile = tile;
                m_containerSource.m_globalLow = low;
                m_containerSource.m_globalHigh = high;
                source = &m_containerSource;
                break;
            }
        }
    }
    return source;
}
