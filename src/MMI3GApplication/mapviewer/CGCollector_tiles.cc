/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CGGdbTileAccessorC1Ev=0x09263828 _ZN17CGGdbTileAccessorD1Ev=0x09263850 _ZN17CGGdbTileAccessorC1EP6CGTile=0x0926383c _ZN7CHBListI17CGGdbTileAccessorEC1Ev=0x0925b4c4 _ZN7CHBListI17CGGdbTileAccessorED1Ev=0x0925b4e4 _ZN7CHBListI17CGGdbTileAccessorEixEi=0x0925c77c _ZNK7CHBListI17CGGdbTileAccessorEixEi=0x0925c8d8 _ZN7CHBListI17CGGdbTileAccessorE6insertEiiPKS0_=0x0925ef90 _ZN7CHBListI17CGGdbTileAccessorE6resizeEiRKS0_=0x0925f370 _ZN7CHBListI17CGGdbTileAccessorE7squeezeEv=0x0925f2a8 _Z10hbListCopyI17CGGdbTileAccessorEvPT_PKS1_i=0x0925ef18 _ZN17CGPoiTileAccessorC1Ev=0x09263894 _ZN17CGPoiTileAccessorD1Ev=0x092638bc _ZN17CGPoiTileAccessorC1EP6CGTile=0x092638a8 _ZN7CHBListI17CGPoiTileAccessorEC1Ev=0x0925bb68 _ZN7CHBListI17CGPoiTileAccessorED1Ev=0x0925bb88 _ZN7CHBListI17CGPoiTileAccessorEixEi=0x0925c748 _ZN7CHBListI17CGPoiTileAccessorE6insertEiiPKS0_=0x0925fc08 _ZN7CHBListI17CGPoiTileAccessorE6resizeEiRKS0_=0x0925fac8 _ZN7CHBListI17CGPoiTileAccessorE7squeezeEv=0x0925fb40 _Z10hbListCopyI17CGPoiTileAccessorEvPT_PKS1_i=0x0925f988 _ZN19CGRouteTileAccessorC1Ev=0x0925a6d4 _ZN19CGRouteTileAccessorD1Ev=0x0925a6fc _ZN19CGRouteTileAccessorC1EP6CGTile=0x0925a6e8 _ZN7CHBListI19CGRouteTileAccessorEC1Ev=0x08d35604 _ZN7CHBListI19CGRouteTileAccessorED1Ev=0x08d35624 _ZN7CHBListI19CGRouteTileAccessorEixEi=0x08d37210 _ZNK7CHBListI19CGRouteTileAccessorEixEi=0x0925c940 _ZN7CHBListI19CGRouteTileAccessorE6insertEiiPKS0_=0x092601c0 _ZN7CHBListI19CGRouteTileAccessorE6resizeEiRKS0_=0x092605a0 _ZN7CHBListI19CGRouteTileAccessorE7squeezeEv=0x092604d8 _Z10hbListCopyI19CGRouteTileAccessorEvPT_PKS1_i=0x09260148 _ZN19CGTrailTileAccessorC1Ev=0x0925a578 _ZN19CGTrailTileAccessorD1Ev=0x0925a5a0 _ZN19CGTrailTileAccessorC1EP6CGTile=0x0925a58c _ZN7CHBListI19CGTrailTileAccessorEC1Ev=0x08d36f84 _ZN7CHBListI19CGTrailTileAccessorED1Ev=0x08d36fa4 _ZN7CHBListI19CGTrailTileAccessorEixEi=0x08d36ff8 _ZN7CHBListI19CGTrailTileAccessorE6insertEiiPKS0_=0x09260e38 _ZN7CHBListI19CGTrailTileAccessorE6resizeEiRKS0_=0x09260cf8 _ZN7CHBListI19CGTrailTileAccessorE7squeezeEv=0x09260d70 _Z10hbListCopyI19CGTrailTileAccessorEvPT_PKS1_i=0x09260bb8 _ZN11CGCollector12restoreTilesI17CGGdbTileAccessorEEiR7CHBListIT_ERKS4_=0x0925f0ec _ZN11CGCollector12restoreTilesI19CGRouteTileAccessorEEiR7CHBListIT_ERKS4_=0x0926031c _ZN11CGCollector10storeTilesI17CGGdbTileAccessorEEiR7CHBListIT_ES5_=0x0925f668 _ZN11CGCollector10storeTilesI19CGRouteTileAccessorEEiR7CHBListIT_ES5_=0x09260898 _ZN11CGCollector12collectTilesI17CGGdbTileAccessorEEvR7CHBListIT_ES5_i=0x0925f3e8 _ZN11CGCollector12collectTilesI17CGPoiTileAccessorEEvR7CHBListIT_ES5_i=0x0925fd64 _ZN11CGCollector12collectTilesI19CGRouteTileAccessorEEvR7CHBListIT_ES5_i=0x09260618 _ZN11CGCollector12collectTilesI19CGTrailTileAccessorEEvR7CHBListIT_ES5_i=0x09260f94 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZN7CHBListI12CScreenPointE6resizeEiRKS0_=0x0925c85c _ZN7CHBListI12CScreenPointEaSERKS1_=0x08d149bc _ZNK7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925c634 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZN7CHBListI11TGReferenceI6CGTileEEixEi=0x0925c90c */
#include "CGCollector.h"

int isAreaIntersecting(const CScreenPoint *corners, const CScreenRect &bounds) __asm__("FUN_0925b310");

extern const CHBTraceInfo traceGetGdbTiles __asm__("d_09d83770");
extern const CHBTraceInfo traceGetPoiTiles __asm__("d_09d83764");
extern const CHBTraceInfo traceGetRouteTiles __asm__("d_09d83758");
extern const CHBTraceInfo traceGetTrailTiles __asm__("d_09d8374c");
extern const char s_erroneousGdbTile[] __asm__("s_099f889c");
extern const char s_gdbTile[] __asm__("s_099f88c8");
extern const char s_erroneousPoiTile[] __asm__("s_099f88ec");
extern const char s_poiTile[] __asm__("s_099f8918");
extern const char s_erroneousRouteTile[] __asm__("s_099f893c");
extern const char s_routeTile[] __asm__("s_099f896c");
extern const char s_trailTile[] __asm__("s_099f899c");

static inline int isShownWhileScrolling(int dataType)
{
    return dataType == 0 || dataType == 2;
}

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

template <class T> void CGCollector::collectTiles(CHBList<T> &tiles, CHBList<T> &duplicates, int dataType)
{
    tiles.resize(0, T());
    tiles.squeeze();
    duplicates.resize(0, T());
    duplicates.squeeze();
    CGMutexGuard guard(m_mutex);
    if (m_drawArea.count() != 4) {
        hbAssertFailed(237, s_CGCollector_cpp);
    } else if (!m_isScrolling || isShownWhileScrolling(dataType)) {
        const CScreenPoint *corners = &static_cast<const CHBList<CScreenPoint> &>(m_drawArea.m_points)[0];
        int i = m_layers[dataType].count();
        while (--i != -1) {
            if (layers(dataType)[i]->isInScale(m_level)) {
                CGTileList layerTiles;
                layers(dataType)[i]->collectTiles(layerTiles);
                int k = layerTiles.count();
                while (--k != -1) {
                    if (isAreaIntersecting(corners, layerTiles[k]->bounds())) {
                        int n = tiles.count();
                        while (--n != -1) {
                            if (tiles[n]->id() == layerTiles[k]->id()
                                && tiles[n]->layer()->description()->id() == layers(dataType)[i]->id()) {
                                append(duplicates, T(layerTiles[k].get()));
                                break;
                            }
                        }
                        if (n < 0)
                            append(tiles, T(layerTiles[k].get()));
                    }
                }
            }
        }
    }
}

template <class T> int CGCollector::storeTiles(CHBList<T> &tiles, CHBList<T> &notified)
{
    CGMutexGuard guard(m_mutex);
    if (m_isScrolling) {
        int i;
        if (m_drawArea.count() == m_notifiedArea.count() && notified.count() == tiles.count()) {
            i = notified.count();
            while (--i != -1) {
                int k = notified.count();
                while (--k != -1) {
                    if (tiles[i]->id() == notified[k]->id()
                        && tiles[i]->layer()->description()->id() == notified[k]->layer()->description()->id())
                        break;
                }
                if (k < 0)
                    break;
            }
            if (i < 0)
                return 1;
        }
        m_notifiedArea = m_drawArea;
        notified.resize(0, T());
        for (i = 0; i < tiles.count(); i++)
            append(notified, tiles[i]);
    } else {
        notified.resize(0, T());
        notified.squeeze();
    }
    return 0;
}

int CGCollector::getGdbTiles(CHBList<CGGdbTileAccessor> &tiles)
{
    CHBTrace trace(&traceGetGdbTiles);
    if (restoreTiles(tiles, m_gdbTiles))
        return 1;
    CHBList<CGGdbTileAccessor> duplicates;
    collectTiles(tiles, duplicates, Layer_Static);
    int isUnchanged = storeTiles(tiles, m_gdbTiles);
    if (duplicates.count()) {
        int i = duplicates.count();
        while (--i != -1)
            trace.error(s_erroneousGdbTile, duplicates[i]->layer()->description()->type(), duplicates[i]->layer()->description()->id(), duplicates[i]->id());
        i = tiles.count();
        while (--i != -1)
            trace.error(s_gdbTile, tiles[i]->layer()->description()->type(), tiles[i]->layer()->description()->id(), tiles[i]->id());
    }
    return isUnchanged;
}

int CGCollector::getPoiTiles(CHBList<CGPoiTileAccessor> &tiles)
{
    CHBTrace trace(&traceGetPoiTiles);
    if (m_isScrolling && m_notifiedArea.count())
        return 1;
    CHBList<CGPoiTileAccessor> duplicates;
    collectTiles(tiles, duplicates, Layer_Poi);
    if (duplicates.count()) {
        int i = duplicates.count();
        while (--i != -1)
            trace.error(s_erroneousPoiTile, duplicates[i]->layer()->description()->type(), duplicates[i]->layer()->description()->id(), duplicates[i]->id());
        i = tiles.count();
        while (--i != -1)
            trace.error(s_poiTile, tiles[i]->layer()->description()->type(), tiles[i]->layer()->description()->id(), tiles[i]->id());
    }
    return 0;
}

int CGCollector::getRouteTiles(CHBList<CGRouteTileAccessor> &tiles)
{
    CHBTrace trace(&traceGetRouteTiles);
    if (restoreTiles(tiles, m_routeTiles))
        return 1;
    CHBList<CGRouteTileAccessor> duplicates;
    collectTiles(tiles, duplicates, Layer_Route);
    int isUnchanged = storeTiles(tiles, m_routeTiles);
    if (duplicates.count()) {
        int i = duplicates.count();
        while (--i != -1)
            trace.error(s_erroneousRouteTile, duplicates[i]->layer()->description()->type(), duplicates[i]->layer()->description()->id(), duplicates[i]->id());
        i = tiles.count();
        while (--i != -1)
            trace.error(s_routeTile, tiles[i]->layer()->description()->type(), tiles[i]->layer()->description()->id(), tiles[i]->id());
    }
    return isUnchanged;
}

int CGCollector::getTrailTiles(CHBList<CGTrailTileAccessor> &tiles)
{
    CHBTrace trace(&traceGetTrailTiles);
    if (m_isScrolling && m_notifiedArea.count())
        return 1;
    CHBList<CGTrailTileAccessor> duplicates;
    collectTiles(tiles, duplicates, Layer_Trail);
    if (duplicates.count()) {
        int i = duplicates.count();
        while (--i != -1)
            trace.error(s_erroneousRouteTile, duplicates[i]->layer()->description()->type(), duplicates[i]->layer()->description()->id(), duplicates[i]->id());
        i = tiles.count();
        while (--i != -1)
            trace.error(s_trailTile, tiles[i]->layer()->description()->type(), tiles[i]->layer()->description()->id(), tiles[i]->id());
    }
    return 0;
}

template int CGCollector::storeTiles(CHBList<CGGdbTileAccessor> &tiles, CHBList<CGGdbTileAccessor> &notified);
template int CGCollector::storeTiles(CHBList<CGRouteTileAccessor> &tiles, CHBList<CGRouteTileAccessor> &notified);
template void CGCollector::collectTiles(CHBList<CGGdbTileAccessor> &tiles, CHBList<CGGdbTileAccessor> &duplicates, int dataType);
template void CGCollector::collectTiles(CHBList<CGPoiTileAccessor> &tiles, CHBList<CGPoiTileAccessor> &duplicates, int dataType);
template void CGCollector::collectTiles(CHBList<CGRouteTileAccessor> &tiles, CHBList<CGRouteTileAccessor> &duplicates, int dataType);
template void CGCollector::collectTiles(CHBList<CGTrailTileAccessor> &tiles, CHBList<CGTrailTileAccessor> &duplicates, int dataType);
template void CHBList<CGGdbTileAccessor>::squeeze();
template void CHBList<CGPoiTileAccessor>::squeeze();
template void CHBList<CGRouteTileAccessor>::squeeze();
template void CHBList<CGTrailTileAccessor>::squeeze();
