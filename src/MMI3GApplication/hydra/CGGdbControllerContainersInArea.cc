/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceC2ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN20CGGdbTileSetIteratorC1EP13CGGdbDatabasejP22CGGdbCoordinateRectSet=0x08caa024 _ZN7CHBListI18SGContainerElementE6insertEiiPKS0_=0x08c8f5d4 _ZN7CHBListI7SGPointEixEi=0x08c84ebc */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbTileSet.h"

template <> SGPoint &CHBList<SGPoint>::operator[](int i);
template <> void CHBList<SGContainerElement>::insert(int index, int n, const SGContainerElement *values);

extern const CGnTraceContext traceContainersInArea __asm__("d_0980f190");
extern const char textFalse[] __asm__("s_0980e610");
extern const char textLevelOverflow[] __asm__("s_0980eff0");
extern const char textEmpty[] __asm__("d_0980f008");
extern const char textNoTile[] __asm__("s_0980f00c");
extern const char textInvalidTile[] __asm__("s_0980f024");
extern const char textHeader[] __asm__("d_0980f044");
extern const char textTooLarge[] __asm__("s_0980f048");
extern const char textMaximumSize[] __asm__("s_0980f068");
extern const char textLarge[] __asm__("s_0980f090");
extern const char textAreaPoint[] __asm__("s_0980f0d8");

enum { MaximumResultSetSize = 1000, EmptyTileSize = 328 };

inline const int &getX(const SGPoint &point) { return point.m_x; }
inline const int &getY(const SGPoint &point) { return point.m_y; }

bool CGGdbController::executeGetContainersInArea(CGGdbGetContainersInAreaTask *const task)
{
    CGnTraceScope trace(&traceContainersInArea);
    SGGdbDatabase *database = task->m_database;
    CHBList<SGPoint> &area = task->m_area;
    SGArea bounds;
    bounds.m_from.m_x = area[0].m_x;
    bounds.m_from.m_y = area[0].m_y;
    bounds.m_to.m_x = area[0].m_x;
    bounds.m_to.m_y = area[0].m_y;
    for (int i = 1; i < area.count(); i++) {
        if (bounds.m_from.m_x > area[i].m_x)
            bounds.m_from.m_x = area[i].m_x;
        if (bounds.m_from.m_y > area[i].m_y)
            bounds.m_from.m_y = area[i].m_y;
        if (bounds.m_to.m_x < area[i].m_x)
            bounds.m_to.m_x = area[i].m_x;
        if (bounds.m_to.m_y < area[i].m_y)
            bounds.m_to.m_y = area[i].m_y;
    }
    CGGdbDatabaseReference gdb = database->m_database;
    int levelIndex = task->m_layer & 0xffff;
    levelIndex -= database->m_firstLayer;
    if (levelIndex < 0 || levelIndex >= gdb.get()->m_levelAmount) {
        GN_ASSERT(&traceContainersInArea, GnError, 719, textFalse, (textLevelOverflow));
        return true;
    }
    CGGdbLevel *level = gdb.get()->getLevel(levelIndex);
    CGGdbTileSetIterator iterator(gdb.get(), 11, 0);
    iterator.init(levelIndex, bounds.m_from.m_x, bounds.m_from.m_y, bounds.m_to.m_x, bounds.m_to.m_y, 0);
    for (int isCluster = iterator.isClusterValid(); isCluster; isCluster = iterator.nextCluster()) {
        CGGdbClusterReference cluster = iterator.getCluster(0, 0);
        if (!cluster.isValid())
            break;
        for (int isTile = iterator.openCluster(1); isTile; isTile = iterator.nextClusterTile(1)) {
            int tileId = iterator.getTileId();
            if (tileId == CGGdbTileSetIterator::NoTile) {
                GN_ASSERT(&traceContainersInArea, GnError, 744, textNoTile, (textEmpty));
                GN_TRACE(&traceContainersInArea, GnError,
                         (textInvalidTile, bounds.m_from.m_x, bounds.m_from.m_y, bounds.m_to.m_x, bounds.m_to.m_y));
                break;
            }
            int state = iterator.getState();
            SGContainerElement container;
            container.m_layer = task->m_layer;
            container.m_container = (unsigned)tileId | (unsigned long long)state << 32;
            int index = cluster->findTile(tileId, state == 1, gdb.get());
            int bottom;
            int right;
            int top;
            int left;
            cluster->getTileArea(level, index, left, bottom, right, top);
            container.m_area.m_from.set(left, bottom);
            container.m_area.m_to.set(right, top);
            CGGdbTileReference tile = cluster->getTile(index, gdb.get(), level, 0, 0);
            if (tile.isValid()) {
                container.m_32 = tile.get()->m_size;
                CGGdbTileAttributesReference attributes = createTileAttributes(tile.get(), 0);
                if (attributes.isValid()) {
                    int size = attributes.get()->m_size;
                    container.m_32 += size;
                    container.m_28 = attributes.get()->m_attributes.isInitialized();
                } else {
                    unsigned short offset;
                    container.m_32 += getAttributesSize(*(unsigned short *)tile.get()->m_28,
                                                        gdb.get()->m_version > 35, tile, &offset);
                    container.m_28 = 0;
                }
            } else {
                container.m_28 = 0;
                container.m_32 = EmptyTileSize;
                SGGdbClusterTile *header = cluster->getTileHeader(index);
                if (!header) {
                    GN_ASSERT(&traceContainersInArea, GnError, 790, textHeader, (textEmpty));
                }
                if (header)
                    container.m_32 += header->m_size;
            }
            CHBList<SGContainerElement> &containers = task->m_containers;
            containers.insert(containers.count(), 1, &container);
            if (task->m_containers.count() >= MaximumResultSetSize) {
                GN_ASSERT(&traceContainersInArea, GnError, 803, textMaximumSize, (textTooLarge));
                return false;
            }
            if ((task->m_containers.count() & 127) == 0) {
                GN_TRACE(&traceContainersInArea, GnInfo,
                         (textLarge, levelIndex, containers.count(), (unsigned)(container.m_container >> 32),
                          (unsigned)container.m_container));
                for (int j = 0; j < area.count(); j++)
                    GN_TRACE(&traceContainersInArea, GnInfo,
                             (textAreaPoint, j, area.count(), getX(area[j]), getY(area[j])));
            }
        }
    }
    task->m_result = 1;
    return true;
}
