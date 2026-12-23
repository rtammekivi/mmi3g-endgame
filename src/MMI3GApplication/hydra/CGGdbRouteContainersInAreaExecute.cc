/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN20CGGdbTileSetIteratorC1EP13CGGdbDatabasejP22CGGdbCoordinateRectSet=0x08caa024 _ZN7CHBListI18SGContainerElementE6insertEiiPKS0_=0x08c8f5d4 _ZN7CHBListI7SGPointEixEi=0x08c8fbb0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteTasks.h"
#include "CGGdbTileSet.h"

template <> SGPoint &CHBList<SGPoint>::operator[](int i);
template <> void CHBList<SGContainerElement>::insert(int index, int n, const SGContainerElement *values);

extern const CGnTraceContext traceExecute __asm__("d_09810084");
extern const char textEmpty[] __asm__("d_0980fda0");
extern const char textLevelAndRoute[] __asm__("s_0980ff88");
extern const char textNoTile[] __asm__("s_0980ff9c");
extern const char textHeader[] __asm__("d_0980ffb4");
extern const char textTooLarge[] __asm__("s_0980ffb8");
extern const char textMaximumSize[] __asm__("s_0980ffd8");
extern const char textLarge[] __asm__("s_09810000");
extern const char textAreaPoint[] __asm__("s_09810050");

enum { MaximumResultSetSize = 1000, EmptyTileSize = 328, RouteMargin = 50 };

inline const int &getX(const SGPoint &point) { return point.m_x; }
inline const int &getY(const SGPoint &point) { return point.m_y; }

class CGGdbRouteTileReference : public CHeapReference {
public:
    CGGdbRouteTileReference() { m_object = 0; }
    int isValid() const { return m_object != 0; }
    CHeapObject *get() const { return m_object; }
};

class CGGdbRouteTileCacheReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CHeapObject *get() const { return m_object; }
};

CGGdbRouteTileCacheReference getTileCache(CGGdbRawRoute *rawRoute, CHeapObject *gdb) __asm__("FUN_08cbcae8");
CGGdbRouteTileReference findRouteTile(CHeapObject *cache, unsigned index) __asm__("FUN_08cb747c");
int findFirstLine(CGGdbRawPath *path, int left, int bottom, int right, int top, int margin, int first)
    __asm__("FUN_08ca9660");

inline const SGArea &getArea(CGGdbRawPath &path)
{
    if (!path.m_isAreaValid)
        path.calculateArea();
    return path.m_area;
}

bool CGGdbRouteContainersInAreaTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    CGGdbLevel *level = m_gdb->getLevel(m_level);
    if (!(level && m_rawRoute.isValid())) {
        GN_ASSERT(&traceExecute, GnError, 160, textLevelAndRoute, (textEmpty));
        return true;
    }
    int margin = RouteMargin << m_level;
    SGArea bounds;
    bounds.m_from.m_x = bounds.m_to.m_x = m_area[0].m_x;
    bounds.m_from.m_y = bounds.m_to.m_y = m_area[0].m_y;
    int j;
    for (j = 1; j < m_area.count(); j++) {
        if (m_area[j].m_x < bounds.m_from.m_x)
            bounds.m_from.m_x = m_area[j].m_x;
        if (m_area[j].m_y < bounds.m_from.m_y)
            bounds.m_from.m_y = m_area[j].m_y;
        if (m_area[j].m_x > bounds.m_to.m_x)
            bounds.m_to.m_x = m_area[j].m_x;
        if (m_area[j].m_y > bounds.m_to.m_y)
            bounds.m_to.m_y = m_area[j].m_y;
    }
    SGArea routeArea = getArea(m_rawRoute->m_path);
    if (bounds.m_from.m_x < routeArea.m_from.m_x - margin)
        bounds.m_from.m_x = routeArea.m_from.m_x - margin;
    if (bounds.m_from.m_y < routeArea.m_from.m_y - margin)
        bounds.m_from.m_y = routeArea.m_from.m_y - margin;
    if (bounds.m_to.m_x > routeArea.m_to.m_x + margin)
        bounds.m_to.m_x = routeArea.m_to.m_x + margin;
    if (bounds.m_to.m_y > routeArea.m_to.m_y + margin)
        bounds.m_to.m_y = routeArea.m_to.m_y + margin;
    CGGdbTileSetIterator iterator(m_gdb, 11, 0);
    iterator.init(m_level, bounds.m_from.m_x, bounds.m_from.m_y, bounds.m_to.m_x, bounds.m_to.m_y, 0);
    for (int isCluster = iterator.isClusterValid(); isCluster; isCluster = iterator.nextCluster()) {
        CGGdbClusterReference cluster = iterator.getCluster(0, 0);
        if (!cluster.isValid())
            break;
        for (int isTile = iterator.openCluster(1); isTile; isTile = iterator.nextClusterTile(1)) {
            int tileId = iterator.getTileId();
            int state = iterator.getState();
            if (tileId == CGGdbTileSetIterator::NoTile)
                GN_ASSERT(&traceExecute, GnError, 225, textNoTile, (textEmpty));
            SGContainerElement container;
            container.m_layer = m_layer;
            container.m_container = (unsigned)tileId | (unsigned long long)(unsigned)state << 32;
            container.m_28 = 0;
            int index = cluster->findTile(tileId, state == 1, m_gdb);
            int bottom;
            int right;
            int top;
            int left;
            cluster->getTileArea(level, index, left, bottom, right, top);
            if (findFirstLine(&m_rawRoute->m_path, left, bottom, right, top, margin, 0) < 0)
                continue;
            container.m_area.m_from.set(left, bottom);
            container.m_area.m_to.set(right, top);
            CGGdbTileReference tile = cluster->getTile(index, m_gdb, level, 0, 0);
            if (tile.isValid()) {
                container.m_32 = tile.get()->m_size;
                CGGdbTileAttributesReference attributes = createTileAttributes(tile.get(), 0);
                if (attributes.isValid()) {
                    container.m_32 += attributes.get()->m_size;
                    container.m_28 = attributes.get()->m_attributes.isInitialized();
                    CGGdbRouteTileCacheReference cache = getTileCache(m_rawRoute.operator->(), 0);
                    CGGdbRouteTileReference routeTile;
                    if (cache.isValid())
                        routeTile = findRouteTile(cache.get(), tileId);
                    if (routeTile.isValid()) {
                        int size = routeTile.get()->m_size;
                        container.m_32 += size;
                    } else {
                        container.m_28 = 0;
                    }
                } else {
                    unsigned short offset;
                    container.m_32 += getAttributesSize(*(unsigned short *)tile.get()->m_28,
                                                        m_gdb->m_version > 35, tile, &offset);
                    container.m_28 = 0;
                }
            } else {
                container.m_28 = 0;
                container.m_32 = EmptyTileSize;
                SGGdbClusterTile *header = cluster->getTileHeader(index);
                if (!header)
                    GN_ASSERT(&traceExecute, GnError, 287, textHeader, (textEmpty));
                if (header)
                    container.m_32 += header->m_size;
            }
            m_containers.insert(m_containers.count(), 1, &container);
            if (m_containers.count() >= MaximumResultSetSize) {
                GN_ASSERT(&traceExecute, GnError, 298, textMaximumSize, (textTooLarge));
                return false;
            }
            if ((m_containers.count() & 127) == 0) {
                GN_TRACE(&traceExecute, GnInfo,
                         (textLarge, m_level, m_containers.count(), (unsigned)(container.m_container >> 32),
                          (unsigned)container.m_container));
                for (j = 0; j < m_area.count(); j++)
                    GN_TRACE(&traceExecute, GnInfo,
                             (textAreaPoint, j, m_area.count(), getX(m_area[j]), getY(m_area[j])));
            }
        }
    }
    m_result = 1;
    return true;
}
