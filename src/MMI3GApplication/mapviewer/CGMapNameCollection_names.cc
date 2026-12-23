/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 __fpscr_values=0x09a61230 _ZN7CHBListI18CGMapPlacedTmcSignEixEi=0x09282134 _ZN7CHBListI14SGMapTargetPoiEixEi=0x09283298 _ZNK7CHBListI14SGMapTargetPoiEixEi=0x085633c8 _ZN7CHBListI14SGMapTargetPoiE6resizeEiRKS0_=0x0856ad18 _ZN7CHBListI14SGMapTargetPoiE6insertEiiPKS0_=0x0856adcc _ZN19CGMapNameCollection7indexOfEytt=0x092811f4 _ZN19CGMapNameCollection4markEytii=0x0927f6ec _ZN19CGMapNameCollection7markPoiERK15SGMapNameSourcei=0x092832d0 _ZN13CGMapNameRectC1Ev=0x080bbd60 */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

struct SGMapStyleElement {
    unsigned short m_type;
    unsigned short m_class;
    unsigned char m_4[14];
    char m_level;
    unsigned char m_19[10];
    char m_flags;
};

class CGMapStylePOIHandler {
public:
    CGMapStylePOI *find(int id, unsigned subId) __asm__("FUN_09273004");
    CGMapStylePOI *find(const SGMapStyleElement &element) { return find(element.m_class, 0); }
    CGMapStylePOI *tunnelStyle() { return &m_tunnelStyle; }

private:
    int m_0[5];
    CGMapStylePOI m_tunnelStyle;
};

class CGMapStyleHandler {
public:
    int m_0[268];
    CGMapStylePOIHandler m_points;
};

extern const CHBTraceInfo traceTmcSigns_ __asm__("d_09d85a0c");
extern const CHBTraceInfo traceSetPois __asm__("d_09d859a0");
extern const char s_099fdee4[] __asm__("s_099fdee4");
extern const char s_099fdef0[] __asm__("s_099fdef0");
extern const char s_099fdf1c[] __asm__("s_099fdf1c");
extern const char s_099fe1ec[] __asm__("s_099fe1ec");
extern const char s_099fe208[] __asm__("s_099fe208");
extern const char s_099fe220[] __asm__("s_099fe220");
extern const char s_099fe24c[] __asm__("s_099fe24c");
extern const char s_099fe290[] __asm__("s_099fe290");

void toMap(CGMapNameContext *view, const CGMapNameRect &from, CGMapNameRect *to) __asm__("FUN_092a22f8");
template <> const SGMapTargetPoi &CHBList<SGMapTargetPoi>::operator[](int index) const;
template <> void CHBList<SGMapTargetPoi>::resize(int count, const SGMapTargetPoi &value);
template <> void CHBList<SGMapTargetPoi>::insert(int index, int n, const SGMapTargetPoi *values);
int operator==(const CHBList<SGMapTargetPoi> &left, const CHBList<SGMapTargetPoi> &right) __asm__("FUN_09284584");

unsigned short CGMapNameCollection::indexOf(unsigned long long tile, unsigned short first, unsigned short index)
{
    unsigned tileIndex = m_tiles->indexOf(tile);
    unsigned short result = CGMapNamingTileCollection::NotFound;
    if (tileIndex < m_tiles->m_count) {
        SGMapNamingItem item;
        if (m_tiles->m_data[tileIndex].name(first + index, m_language, 0, 0, &item))
            result = item.m_element;
    }
    return result;
}

void CGMapNameCollection::mark(unsigned long long tile, unsigned short element, int type, int isMarked)
{
    unsigned index = m_tiles->indexOf(tile);
    if (index < m_tiles->m_count) {
        switch (type) {
        case 4:
        case 6:
        case 11:
        case 12:
            m_tiles->mark(index, element, type, isMarked);
            break;
        default:
            hbAssertFailed(1274, mapNameFile);
        }
    }
}

void CGMapNameCollection::markPoi(const SGMapNameSource &poi, int isMarked)
{
    if (poi.m_state == 1) {
        unsigned index = m_tiles->indexOf(poi.m_tile);
        if (index < m_tiles->m_count)
            m_tiles->mark(index, poi.m_element, 6, isMarked);
        for (int i = m_pois.count() - 1; i >= 0; i--) {
            if (m_pois[i].m_kind == SGMapTargetPoi::ByObjectId && poi.m_globalHigh == m_pois[i].m_high && poi.m_globalLow == m_pois[i].m_low) {
                m_pois[i].m_isPlaced = isMarked;
                break;
            }
            if (m_pois[i].m_kind == SGMapTargetPoi::ByElement && poi.m_element == m_pois[i].m_low && poi.m_tile == (unsigned)m_pois[i].m_high) {
                m_pois[i].m_isPlaced = isMarked;
                break;
            }
        }
    }
}

void CGMapNameCollection::removeGlobal(int low, int high, int type, int isMarked)
{
    if (type != 6) {
        hbAssertFailed(1176, mapNameFile);
    } else {
        for (int i = m_pois.count() - 1; i >= 0; i--) {
            if (m_pois[i].m_kind == SGMapTargetPoi::ByObjectId && low == m_pois[i].m_low && high == m_pois[i].m_high)
                m_pois[i].m_isPlaced = isMarked;
        }
        unsigned short element = 0;
        unsigned long long tile = 0;
        SGMapNamePoint position;
        if (findPoi(high, low, element, tile, position))
            mark(tile, element, 6, isMarked);
    }
}

SGMapNameSource *CGMapNameCollection::source(CGMapNameIcon *icon, int type)
{
    SGMapNameSource *source = 0;
    if (m_tiles->indexOf(icon->m_tile) != CGMapNamingTileCollection::NotFound) {
        m_source.m_type = type;
        m_source.m_tile = icon->m_tile;
        m_source.m_element = icon->m_element;
        m_source.m_id = icon->id();
        m_source.m_textPriority = 0xffffffff;
        if (type == 11) {
            m_source.m_style = m_styles->m_points.tunnelStyle();
        } else if (type == 12) {
            SGMapStyleElement element;
            element.m_type = 6;
            element.m_class = 1;
            m_source.m_style = m_styles->m_points.find(element);
        }
        SGMapNameSource *poi = &m_source;
        poi->m_position = SGMapNamePoint(icon->m_geoPosition);
        source = poi;
    }
    return source;
}

void CGMapNameCollection::traceTmcSigns()
{
    CHBTrace trace(&traceTmcSigns_);
    trace.info(s_099fdee4);
    for (int i = 0; i < m_tmcSigns.count(); i++)
        trace.info(s_099fdef0, i, m_tmcSigns[i].code(), m_tmcSigns[i].messageId(), m_tmcSigns[i].x(),
                   m_tmcSigns[i].y());
    trace.info(s_099fdf1c);
    for (int i = 0; i < m_routeTmcSigns.count(); i++)
        trace.info(s_099fdef0, i, m_routeTmcSigns[i].code(), m_routeTmcSigns[i].messageId(), m_routeTmcSigns[i].x(), m_routeTmcSigns[i].y());
}

static inline void append(CHBList<SGMapTargetPoi> &pois, const SGMapTargetPoi &poi)
{
    pois.insert(pois.count(), 1, &poi);
}

int CGMapNameCollection::setPois(const CHBList<SGMapTargetPoi> &pois)
{
    CHBTrace trace(&traceSetPois);
    int isChanged = 1;
    isChanged ^= m_pois == pois;
    if (isChanged) {
        m_pois.resize(0, SGMapTargetPoi());
        for (int i = pois.count() - 1; i >= 0; i--) {
            int j = m_pois.count() - 1;
            for (; j >= 0; j--) {
                if (m_pois[j] == pois[i]) {
                    trace.error(s_099fe1ec);
                    break;
                }
            }
            if (j < 0)
                append(m_pois, pois[i]);
        }
    }
    if (trace.isEnabled(8)) {
        trace.info(s_099fe208, m_pois.count());
        for (int i = 0; i < m_pois.count(); i++) {
            const SGMapTargetPoi &poi = m_pois[i];
            switch (poi.m_kind) {
            case SGMapTargetPoi::ByObjectId:
                trace.info(s_099fe220, poi.m_high, poi.m_low, poi.m_position.x(), poi.m_position.y());
                break;
            case SGMapTargetPoi::ByElement:
                trace.info(s_099fe24c, poi.m_high, poi.m_low);
                break;
            default:
                trace.info(s_099fe290);
            }
        }
    }
    return isChanged;
}

SGMapNameCandidate *CGMapNameCollection::takeCandidates(int isSorted)
{
    SGMapNameCandidate *first = 0;
    if (m_candidateTileCount == 1) {
        first = m_candidates[m_candidateTiles[0]];
        m_candidates[m_candidateTiles[0]] = 0;
    } else if (isSorted) {
        SGMapNameCandidate *last = 0;
        int best;
        do {
            int size = 0;
            best = -1;
            for (int i = m_candidateTileCount - 1; i >= 0; i--) {
                unsigned short tile = m_candidateTiles[i];
                if (m_candidates[tile] && m_candidates[tile]->m_size >= size) {
                    size = m_candidates[tile]->m_size;
                    best = tile;
                }
            }
            if (best >= 0) {
                if (!last) {
                    first = m_candidates[best];
                    last = first;
                } else {
                    last->m_next = m_candidates[best];
                    last = last->m_next;
                }
                m_candidates[best] = m_candidates[best]->m_next;
                last->m_next = 0;
            }
        } while (best >= 0);
    } else {
        SGMapNameCandidate *last = 0;
        for (short i = 0; i < m_candidateTileCount; i++) {
            unsigned short tile = m_candidateTiles[i];
            if (m_candidates[tile]) {
                if (!last)
                    first = m_candidates[tile];
                else
                    last->m_next = m_candidates[tile];
                last = m_candidates[tile];
                while (last->m_next)
                    last = last->m_next;
                m_candidates[tile] = 0;
            }
        }
    }
    return first;
}

SGMapNameCandidate *CGMapNameCollection::collectCandidates(SGMapNameSize &size, int isSorted, int tile)
{
    SGMapNameCandidate *first = 0;
    const CGNamingTileDataPtr &data = m_tiles->data(tile);
    unsigned index = m_tiles->tile(tile).m_nextName;
    unsigned last = index + m_items[tile].m_nameCount;
    for (; index <= last; index++) {
        SGMapNamingItem item;
        if (data.geometry()->name(index, m_language, 0, 0, &item)) {
            SGMapNameShapeLimits limits;
            SGMapNameShapeInfo info;
            data.geometry()->describe(item.m_element, info);
            if (info.m_rank >= m_minimumRank) {
                data.geometry()->limits(item.m_element, limits);
                if (isOverlapping(m_area, limits.m_left, limits.m_top, limits.m_right, limits.m_bottom)) {
                    SGMapNameCandidate *candidate = new SGMapNameCandidate;
                    if (candidate) {
                        candidate->m_tile = m_tiles->m_tiles[(unsigned short)tile].m_id;
                        candidate->m_index = index;
                        candidate->m_left = limits.m_left;
                        candidate->m_top = limits.m_top;
                        candidate->m_right = limits.m_right;
                        candidate->m_bottom = limits.m_bottom;
                        candidate->m_size = candidate->m_right - candidate->m_left;
                        if (candidate->m_bottom - candidate->m_top > candidate->m_size)
                            candidate->m_size = candidate->m_bottom - candidate->m_top;
                        if (!first) {
                            first = candidate;
                        } else if (isSorted) {
                            SGMapNameCandidate *previous = 0;
                            SGMapNameCandidate *next = first;
                            do {
                                if (next->m_size <= candidate->m_size)
                                    break;
                                previous = next;
                                next = next->m_next;
                            } while (next);
                            if (!previous) {
                                candidate->m_next = first;
                                first = candidate;
                            } else {
                                candidate->m_next = previous->m_next;
                                previous->m_next = candidate;
                            }
                        } else {
                            candidate->m_next = first;
                            first = candidate;
                        }
                    }
                }
            }
        }
    }
    if (first) {
        size.m_width = first->m_right - first->m_left;
        size.m_height = first->m_bottom - first->m_top;
    }
    return first;
}

int CGMapNameCollection::findPoi(int high, int low, unsigned short &element, unsigned long long &tile, SGMapNamePoint &position)
{
    unsigned i = 0;
    int isFound = 0;
    for (; !isFound && i < m_tiles->m_count; i++) {
        if (m_tiles->isPoi(i)) {
            for (unsigned j = m_tiles->firstElement(i); j <= m_tiles->lastElement(i); j++) {
                unsigned short index = j;
                int first = m_tiles->geometry((unsigned short)i)->property(index, 5);
                int second = m_tiles->geometry((unsigned short)i)->property(index, 6);
                int isHigh = high == first;
                int isLow = low == second;
                if (isHigh & isLow) {
                    SGMapNameShapeLimits limits;
                    element = j;
                    m_tiles->geometry((unsigned short)i)->limits((unsigned short)j, limits);
                    position = SGMapNamePoint(limits.m_left, limits.m_top);
                    tile = m_tiles->m_tiles[(unsigned short)i].m_id;
                    isFound = 1;
                    break;
                }
            }
        }
    }
    return isFound;
}

void CGMapNameCollection::selectTiles(const unsigned long long *tiles, short count, CGMapNameContext &view)
{
    m_selectedTileCount = 0;
    if (tiles) {
        SGMapNamePoint size;
        view.displaySize(size);
        for (short i = count - 1; i >= 0; i--) {
            for (short j = m_tiles->m_count - 1; j >= 0; j--) {
                const unsigned long long id = m_tiles->m_tiles[(unsigned short)j].m_id;
                if (tiles[i] == id) {
                    const CGMapNameRect &bounds = m_tiles->tile(j).m_bounds;
                    CGMapNameRect rect;
                    toMap(&view, bounds, &rect);
                    const SGMapNameSize &area = rect.m_size;
                    float factorX = (float)area.width() / (float)size.x();
                    float factorY = (float)area.height() / (float)size.y();
                    m_tiles->m_tiles[(unsigned short)j].m_factor = factorX * factorY;
                    m_selectedTiles[m_selectedTileCount] = j;
                    m_selectedTileCount++;
                    break;
                }
            }
        }
    }
}
