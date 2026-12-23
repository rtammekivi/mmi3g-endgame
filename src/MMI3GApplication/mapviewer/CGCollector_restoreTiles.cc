/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CGGdbTileAccessorC1Ev=0x09263828 _ZN17CGGdbTileAccessorD1Ev=0x09263850 _ZN17CGGdbTileAccessorC1EP6CGTile=0x0926383c _ZN7CHBListI17CGGdbTileAccessorEC1Ev=0x0925b4c4 _ZN7CHBListI17CGGdbTileAccessorED1Ev=0x0925b4e4 _ZN7CHBListI17CGGdbTileAccessorEixEi=0x0925c77c _ZNK7CHBListI17CGGdbTileAccessorEixEi=0x0925c8d8 _ZN7CHBListI17CGGdbTileAccessorE6insertEiiPKS0_=0x0925ef90 _ZN7CHBListI17CGGdbTileAccessorE6resizeEiRKS0_=0x0925f370 _ZN7CHBListI17CGGdbTileAccessorE7squeezeEv=0x0925f2a8 _Z10hbListCopyI17CGGdbTileAccessorEvPT_PKS1_i=0x0925ef18 _ZN17CGPoiTileAccessorC1Ev=0x09263894 _ZN17CGPoiTileAccessorD1Ev=0x092638bc _ZN17CGPoiTileAccessorC1EP6CGTile=0x092638a8 _ZN7CHBListI17CGPoiTileAccessorEC1Ev=0x0925bb68 _ZN7CHBListI17CGPoiTileAccessorED1Ev=0x0925bb88 _ZN7CHBListI17CGPoiTileAccessorEixEi=0x0925c748 _ZN7CHBListI17CGPoiTileAccessorE6insertEiiPKS0_=0x0925fc08 _ZN7CHBListI17CGPoiTileAccessorE6resizeEiRKS0_=0x0925fac8 _ZN7CHBListI17CGPoiTileAccessorE7squeezeEv=0x0925fb40 _Z10hbListCopyI17CGPoiTileAccessorEvPT_PKS1_i=0x0925f988 _ZN19CGRouteTileAccessorC1Ev=0x0925a6d4 _ZN19CGRouteTileAccessorD1Ev=0x0925a6fc _ZN19CGRouteTileAccessorC1EP6CGTile=0x0925a6e8 _ZN7CHBListI19CGRouteTileAccessorEC1Ev=0x08d35604 _ZN7CHBListI19CGRouteTileAccessorED1Ev=0x08d35624 _ZN7CHBListI19CGRouteTileAccessorEixEi=0x08d37210 _ZNK7CHBListI19CGRouteTileAccessorEixEi=0x0925c940 _ZN7CHBListI19CGRouteTileAccessorE6insertEiiPKS0_=0x092601c0 _ZN7CHBListI19CGRouteTileAccessorE6resizeEiRKS0_=0x092605a0 _ZN7CHBListI19CGRouteTileAccessorE7squeezeEv=0x092604d8 _Z10hbListCopyI19CGRouteTileAccessorEvPT_PKS1_i=0x09260148 _ZN19CGTrailTileAccessorC1Ev=0x0925a578 _ZN19CGTrailTileAccessorD1Ev=0x0925a5a0 _ZN19CGTrailTileAccessorC1EP6CGTile=0x0925a58c _ZN7CHBListI19CGTrailTileAccessorEC1Ev=0x08d36f84 _ZN7CHBListI19CGTrailTileAccessorED1Ev=0x08d36fa4 _ZN7CHBListI19CGTrailTileAccessorEixEi=0x08d36ff8 _ZN7CHBListI19CGTrailTileAccessorE6insertEiiPKS0_=0x09260e38 _ZN7CHBListI19CGTrailTileAccessorE6resizeEiRKS0_=0x09260cf8 _ZN7CHBListI19CGTrailTileAccessorE7squeezeEv=0x09260d70 _Z10hbListCopyI19CGTrailTileAccessorEvPT_PKS1_i=0x09260bb8 _ZN11CGCollector12restoreTilesI17CGGdbTileAccessorEEiR7CHBListIT_ERKS4_=0x0925f0ec _ZN11CGCollector12restoreTilesI19CGRouteTileAccessorEEiR7CHBListIT_ERKS4_=0x0926031c _ZN11CGCollector10storeTilesI17CGGdbTileAccessorEEiR7CHBListIT_ES5_=0x0925f668 _ZN11CGCollector10storeTilesI19CGRouteTileAccessorEEiR7CHBListIT_ES5_=0x09260898 _ZN11CGCollector12collectTilesI17CGGdbTileAccessorEEvR7CHBListIT_ES5_i=0x0925f3e8 _ZN11CGCollector12collectTilesI17CGPoiTileAccessorEEvR7CHBListIT_ES5_i=0x0925fd64 _ZN11CGCollector12collectTilesI19CGRouteTileAccessorEEvR7CHBListIT_ES5_i=0x09260618 _ZN11CGCollector12collectTilesI19CGTrailTileAccessorEEvR7CHBListIT_ES5_i=0x09260f94 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZN7CHBListI12CScreenPointE6resizeEiRKS0_=0x0925c85c _ZN7CHBListI12CScreenPointEaSERKS1_=0x08d149bc _ZNK7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925c634 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZN7CHBListI11TGReferenceI6CGTileEEixEi=0x0925c90c */
#include "CGCollector.h"

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

template <class T> int CGCollector::restoreTiles(CHBList<T> &tiles, const CHBList<T> &notified)
{
    CGMutexGuard guard(m_mutex);
    if (m_isScrolling && m_notifiedArea.count()) {
        if (m_drawArea.count() == m_notifiedArea.count()) {
            int i = m_drawArea.count();
            while (--i != -1) {
                CScreenPoint &current = m_drawArea[i];
                CScreenPoint &notifiedPoint = m_notifiedArea[i];
                if (current.m_x != notifiedPoint.m_x || current.m_y != notifiedPoint.m_y)
                    break;
            }
            if (i < 0) {
                for (int k = 0; k < notified.count(); k++)
                    append(tiles, notified[k]);
                return 1;
            }
        } else {
            m_notifiedArea.m_points.resize(0, CScreenPoint());
        }
    }
    return 0;
}

template int CGCollector::restoreTiles(CHBList<CGGdbTileAccessor> &tiles, const CHBList<CGGdbTileAccessor> &notified);
template int CGCollector::restoreTiles(CHBList<CGRouteTileAccessor> &tiles, const CHBList<CGRouteTileAccessor> &notified);
