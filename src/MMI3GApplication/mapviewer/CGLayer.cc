/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZThn4_N7CGLayer12processEventEPKi=0x092664b0 _ZN13CGPointerListI12CGTileUpdateE6insertEiiPKPv=0x0805f480 _ZN7CGLayerC1EP13IGHydraClientP18CGLayerDescriptionP11IGCollectoriPiS5_=0x09264e50 _ZN7CGLayerD1Ev=0x09264a48 _ZN7CGLayerD0Ev=0x0926495c _ZN7CGLayer7releaseEv=0x092645e0 _ZN7CGLayer13releaseObjectEv=0x09264668 _ZN7CGLayer12collectTilesER7CHBListI11TGReferenceI6CGTileEE=0x09264d74 _ZN7CGLayer14areaUpdateDoneEi=0x0926522c _ZN7CGLayer11requestAreaERK6CGAreaS2_ii=0x0926530c _ZN7CGLayer7addTileERK11TGReferenceI6CGTileERKyi=0x092658b4 _ZN7CGLayer12cancelUpdateEv=0x09266314 _ZN7CGLayer12processEventEPKi=0x092664bc _ZN7CGLayer19setDummyTilesInAreaEv=0x09266bf0 _ZN7CGLayer14setTilesInAreaERK7CHBListI18SGContainerElementE=0x09266d30 _ZN7CGLayer14tileUpdateDoneEP12CGTileUpdatei=0x09266e94 _ZGVZN7CGLayer8findTileERKyR7CHBListI11TGReferenceI6CGTileEEE11unknownTile=0x09d83b50 _ZN12CGTileUpdateC1EP13IGHydraClientRK11TGReferenceI11IGTileLayerEP11IGCollectorRKySA_RK6SGAreai=0x0926847c _ZN6CGAreaC1Ev=0x09261e98 _ZN6CGAreaD1Ev=0x09261e80 _ZN7CHBListI11TGReferenceI6CGTileEE6resizeEiRKS2_=0x09265118 _ZN7CHBListI11TGReferenceI6CGTileEE7squeezeEv=0x092648a4 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZN7CHBListI11TGReferenceI6CGTileEEixEi=0x0925c90c _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI12CScreenPointE6resizeEiRKS0_=0x0925c85c _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZN7CHBListI18SGContainerElementE6insertEiiPKS0_=0x08c8f5d4 _ZN7CHBListI18SGContainerElementE6removeEii=0x08c8f248 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c _ZN7CHBListI18SGContainerElementEixEi=0x09264b58 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK7CHBListI18SGContainerElementEixEi=0x08c84368 _ZZN7CGLayer8findTileERKyR7CHBListI11TGReferenceI6CGTileEEE11unknownTile=0x09d83b58 _Znwj=0x0807e738 __sdivsi3_i4=0x08048e3c __tcf_0=0x09264b30 atexit=0x0804bfac _ZN11IGTileLayerC2Ev=0x09268350 _ZN11IGTileLayerD2Ev=0x09268368 _ZN12CGAreaUpdateC1EP13IGHydraClientP11IGTileLayeri=0x09267d9c _ZN12CGAreaUpdateD1Ev=0x09267d54 _ZN13CGPointerListI12CGTileUpdateE2atEi=0x0805f3e4 _ZN13CGPointerListI12CGTileUpdateE6removeEii=0x080772e0 _ZN13CGPointerListI12CGTileUpdateE6resizeEiRKPv=0x080774b0 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 _ZN18CGLayerDescriptionD1Ev=0x09264380 _ZN7CHBListI11TGReferenceI6CGTileEE6insertEiiPKS2_=0x09265748 _ZN7CHBListI11TGReferenceI6CGTileEEaSERKS3_=0x09264d34 _ZN7CHBListI12CScreenPointEaSERKS1_=0x08d149bc _ZN7CHBListI17CGSceneryMapPointED1Ev=0x08c89970 _ZN7CHBListI18SGContainerElementE6resizeEiRKS0_=0x08c9f850 _ZN7CHBListI18SGContainerElementE7squeezeEv=0x09264fd8 _ZN7CHBListI18SGContainerElementEaSERKS1_=0x08c8800c _ZNK13CGPointerListI12CGTileUpdateE7indexOfERKPv=0x0807be4c _ZNK7CHBListI11TGReferenceI6CGTileEEixEi=0x09264be8 _ZTV7CGLayer=0x099f9bc0 _ZdlPv=0x0807e414 */
#include "CGLayer.h"

unsigned atomic_sub_value(volatile int *target, unsigned value) __asm__("FUN_0804aac8");
void swap(SGContainerList &a, SGContainerList &b) __asm__("FUN_08c87e08");
void swap(CGTileList &a, CGTileList &b) __asm__("FUN_092647b0");
void removeTile(CGTileList &tiles, const CGTilePointer &tile) __asm__("FUN_09266284");

extern const unsigned long long invalidTileId __asm__("d_099f9c44");

extern const CHBTraceInfo traceCreate __asm__("d_09d83b44");
extern const CHBTraceInfo traceCollectTiles __asm__("d_09d83ae4");
extern const CHBTraceInfo traceRequestArea __asm__("d_09d83b2c");
extern const CHBTraceInfo traceAddTile __asm__("d_09d83afc");
extern const CHBTraceInfo traceCancelUpdate __asm__("d_09d83b38");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d83af0");
extern const CHBTraceInfo traceCollectTilesInArea __asm__("d_09d83b08");
extern const CHBTraceInfo traceSetDummyTilesInArea __asm__("d_09d83b14");
extern const CHBTraceInfo traceSetTilesInArea __asm__("d_09d83b20");
extern const CHBTraceInfo traceTileUpdateDone __asm__("d_09d83acc");
extern const CHBTraceInfo traceSortTiles __asm__("d_09d83ad8");
extern const char s_layerCreationOfCollector[] __asm__("s_099f9c6c");
extern const char s_gettiles[] __asm__("s_099f9c58");
extern const char s_cglayerRequestsAreaN[] __asm__("s_099f9c90");
extern const char s_cglayerAreaUpdateAlready[] __asm__("s_099f9cb8");
extern const char s_cglayerDrawarea[] __asm__("s_099f9d0c");
extern const char s_big[] __asm__("s_099f9d00");
extern const char s_small[] __asm__("s_099f9d04");
extern const char s_cglayerPrefetcharea[] __asm__("s_099f9d24");
extern const char s_lCglayerArea[] __asm__("s_099f9d3c");
extern const char s_cglayerTileToAdd[] __asm__("s_099f9d64");
extern const char s_cglayerTileAdded[] __asm__("s_099f9d9c");
extern const char s_cglayerCanNotOutdate[] __asm__("s_099f9dc8");
extern const char s_cglayerAsset[] __asm__("s_099f9dfc");
extern const char s_rCglayerUpdatedTile[] __asm__("s_099f9e14");
extern const char s_cglayerNewTiles[] __asm__("s_099f9e64");
extern const char s_cglayerTileAdded2[] __asm__("s_099f9e7c");
extern const char s_cglayerTileToAdd2[] __asm__("s_099f9ea4");
extern const char s_cglayerTileAddedN[] __asm__("s_099f9edc");
extern const char s_cglayerTileAddedN2[] __asm__("s_099f9f00");
extern const char s_cglayerTileUpdateDone[] __asm__("s_099f9f24");
extern const char s_cglayerTileAlreadyIn[] __asm__("s_099f9f4c");
extern const char s_cglayerTileAlreadyIn2[] __asm__("s_099f9f7c");
extern const char s_cglayerTileUpdateUpdates[] __asm__("s_099f9fa8");
extern const char s_rCglayerUnsortedTile[] __asm__("s_099fa008");
extern const char s_rCglayerSortedTile[] __asm__("s_099fa048");
extern const char s_cglayerStopLayerUpdate[] __asm__("s_099fa090");
extern const char s_cglayerUpdateType[] __asm__("s_099fa0c0");
extern const char s_cglayerUpdate[] __asm__("s_099fa0e0");
extern const char s_cglayerKeepTile[] __asm__("s_099fa100");
extern const char s_cglayerTileAlreadyIn3[] __asm__("s_099fa11c");
extern const char s_cglayerTile[] __asm__("s_099fa15c");
extern const char s_replace[] __asm__("s_099fa150");
extern const char s_add[] __asm__("s_099fa158");
extern const char s_cglayerTileRequestedTwice[] __asm__("s_099fa174");
extern const char s_cglayerDelayTile[] __asm__("s_099fa19c");
extern const char s_cglayerRequestedTilesC[] __asm__("s_099fa1b8");
extern const char s_cglayerCollecttilesinarea[] __asm__("s_099fa208");
extern const char s_multipleTimesInNew[] __asm__("s_099fa1e8");
extern const char s_cglayerNewTileList[] __asm__("s_099fa234");
extern const char s_cglayerGetsTiles[] __asm__("s_099fa27c");
extern const char s_cglayerNewTileList2[] __asm__("s_099fa2a0");
extern const char s_cglayerMoreTilesTo[] __asm__("s_099fa2e4");

enum { Trace_Error = 2, Trace_Notice = 8, Trace_Alert = 32, Trace_Debug = 64 };
enum { Listener_Layers = 0xc0000002 };
enum { Event_Response = 512, Event_Change = 514 };
enum { Statistics_Layers = 12, Statistics_References = 16, Statistics_ObjectReferences = 20 };
enum { Update_Drawing, Update_Collecting };

struct CGLayerChange {
    enum { Tile_Added, Tile_Changed, Tile_Removed, Tile_Replaced };

    unsigned m_type;
    int m_layer;
    unsigned long long m_outdated;
    unsigned long long m_tile;
    SGArea m_area;
};

struct CGTileOffset {
    CGTileOffset(long long x, long long y) : m_x(x), m_y(y) {}

    long long m_x;
    long long m_y;
};

CGLayer::CGLayer(IGHydraClient *client, CGLayerDescription *description, IGCollector *collector, int configuration, int *mutex, int *statistics)
    : m_description(description), m_collector(collector), m_client(client), m_mutex(mutex), m_configuration(configuration),
      m_areaUpdate(client, this, configuration), m_references(0), m_objectReferences(1), m_burst(1), m_isUpdateRequested(0),
      m_isObsolete(0), m_scale(0), m_zoomLevel(0), m_pitchAngle(0), m_statistics(statistics)
{
    if (!m_description)
        hbAssertFailed(142, s_CGLayer_cpp);
    m_statistics[Statistics_Layers + m_description->type()]++;
    m_statistics[Statistics_ObjectReferences + m_description->type()]++;
    CHBTrace trace(&traceCreate);
    m_client->addListener(Listener_Layers, this);
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_layerCreationOfCollector, m_collector);
}

CGLayer::~CGLayer()
{
    int *statistics = m_statistics;
    int type = m_description->type();
    statistics[Statistics_Layers + type]--;
    m_client->removeListener(Listener_Layers, this);
    delete m_description;
}

void CGLayer::release()
{
    if (!m_references)
        hbAssertFailed(176, s_CGLayer_cpp);
    int *statistics = m_statistics;
    int type = m_description->type();
    statistics[Statistics_References + type]--;
    int isReferenced = atomic_sub_value(&m_references, 1) != 1;
    if (!isReferenced) {
        if (m_references)
            hbAssertFailed(180, s_CGLayer_cpp);
        releaseObject();
    }
}

void CGLayer::releaseObject()
{
    if (!m_objectReferences)
        hbAssertFailed(188, s_CGLayer_cpp);
    int *statistics = m_statistics;
    int type = m_description->type();
    statistics[Statistics_ObjectReferences + type]--;
    int isReferenced = atomic_sub_value(&m_objectReferences, 1) != 1;
    if (!isReferenced) {
        if (m_references || m_objectReferences)
            hbAssertFailed(192, s_CGLayer_cpp);
        delete this;
    }
}

int CGLayer::containsRequested(const unsigned long long &id)
{
    int i = m_requestedTiles.count();
    while (--i != -1) {
        if (id == m_requestedTiles[i].m_container)
            return 1;
    }
    return 0;
}

CGTilePointer &CGLayer::findTile(const unsigned long long &id, CGTileList &tiles)
{
    static CGTilePointer unknownTile;
    int i = tiles.count();
    while (--i != -1) {
        if (id == tiles[i]->identifier())
            return tiles[i];
    }
    return unknownTile;
}

void CGLayer::collectTiles(CGTileList &tiles)
{
    CHBTrace trace(&traceCollectTiles);
    CGMutexGuard guard(m_mutex);
    if (trace.isEnabled(Trace_Notice)) {
        int i = m_tiles.count();
        while (--i != -1) {
            if (trace.isEnabled(Trace_Debug))
                trace.debug(s_gettiles, dataType(), id(), static_cast<const CGTileList &>(m_tiles)[i]->identifier());
        }
    }
    tiles = m_tiles;
}

void CGLayer::areaUpdateDone(int isSuccessful)
{
    CGMutexGuard guard(m_mutex);
    if (!isSuccessful)
        m_collector->layerUpdated(this, 0);
    if (m_isUpdateRequested) {
        m_isUpdateRequested = 0;
        clear(m_requestedTiles);
        clear(m_tilesInArea);
        m_areaUpdate.requestArea(m_area.points());
    }
}

void CGLayer::requestArea(const CGArea &area, const CGArea &drawArea, int scale, int isUpdate)
{
    CHBTrace trace(&traceRequestArea);
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_cglayerRequestsAreaN, dataType(), id(), this);
    m_area = area;
    m_drawArea = drawArea;
    m_scale = scale;
    if (!isUpdate) {
        clear(m_requestedTiles);
        clear(m_tilesInArea);
    }
    if (m_areaUpdate.isRunning())
        trace.error(s_cglayerAreaUpdateAlready, dataType(), id(), isUpdate);
    if (isInScale(m_scale)) {
        if (trace.isEnabled(Trace_Debug))
            trace.debug(s_cglayerDrawarea, isUpdate ? s_big : s_small);
        m_burst = 1;
    } else {
        if (trace.isEnabled(Trace_Debug))
            trace.debug(s_cglayerPrefetcharea);
        m_burst = 1;
    }
    if (trace.isEnabled(Trace_Notice)) {
        int next = 0;
        int i = m_area.count();
        while (--i != -1) {
            if (trace.isEnabled(Trace_Debug))
                trace.debug(s_lCglayerArea, m_area[next].x(), m_area[next].y(), m_area[i].x(), m_area[i].y());
            next = i;
        }
    }
    if (m_requestedTiles.count() && m_tilesInArea.count())
        m_areaUpdate.repeat();
    else
        m_areaUpdate.requestArea(m_area.points());
}

void CGLayer::addTile(const CGTilePointer &tile, const unsigned long long &outdated, int mode)
{
    CHBTrace trace(&traceAddTile);
    CGMutexGuard guard(m_mutex);
    switch (mode) {
    case Update_Drawing:
        if (outdated != static_cast<unsigned long long>(-1)) {
            CGTilePointer &known = findTile(outdated, m_tiles);
            if (known.get()) {
                known = tile;
            } else {
                if (findTile(tile->identifier(), m_tiles).get()) {
                    trace.error(s_cglayerTileToAdd, dataType(), id(), tile->identifier());
                } else {
                    m_tiles.insert(m_tiles.count(), 1, &tile);
                    if (trace.isEnabled(Trace_Debug))
                        trace.debug(s_cglayerTileAdded, m_tiles.count(), this, id(), m_collector);
                }
                if (trace.isEnabled(Trace_Notice)) {
                    trace.warning(s_cglayerCanNotOutdate, id(), outdated);
                    int i = m_tiles.count();
                    while (--i != -1) {
                        if (trace.isEnabled(Trace_Debug))
                            trace.debug(s_cglayerAsset, m_tiles[i]->identifier());
                    }
                    if (trace.isEnabled(Trace_Debug))
                        trace.debug(s_rCglayerUpdatedTile, tile->bounds().x(), tile->bounds().y(), tile->bounds().right(), tile->bounds().bottom(), tile->identifier(), tile->layer()->description()->dataSet());
                    i = m_newTiles.count();
                    while (--i != -1) {
                        if (trace.isEnabled(Trace_Debug))
                            trace.debug(s_cglayerNewTiles, m_newTiles[i]->identifier());
                    }
                    if (trace.isEnabled(Trace_Debug))
                        trace.debug(s_cglayerTileAdded2, m_tiles.count(), this, id(), m_collector);
                }
            }
        } else {
            if (findTile(tile->identifier(), m_tiles).get()) {
                trace.error(s_cglayerTileToAdd2, dataType(), id(), tile->identifier());
            } else {
                m_tiles.insert(m_tiles.count(), 1, &tile);
                if (trace.isEnabled(Trace_Debug))
                    trace.debug(s_cglayerTileAddedN, m_tiles.count(), id());
            }
            if (trace.isEnabled(Trace_Debug))
                trace.debug(s_cglayerTileAddedN2, m_tiles.count(), id());
        }
        if (trace.isEnabled(Trace_Debug))
            trace.debug(s_cglayerTileUpdateDone, this, id(), m_collector);
        m_collector->tilesUpdated(this);
        break;
    case Update_Collecting: {
        CGTilePointer &known = findTile(tile->identifier(), m_newTiles);
        if (known.get()) {
            if (trace.isEnabled(Trace_Error))
                trace.critical(s_cglayerTileAlreadyIn, id(), tile->identifier());
            known = tile;
        } else {
            m_newTiles.insert(m_newTiles.count(), 1, &tile);
        }
        if (!dataType()) {
            known = findTile(tile->identifier(), m_tiles);
            if (known.get()) {
                if (trace.isEnabled(Trace_Alert))
                    trace.alert(s_cglayerTileAlreadyIn2, id(), tile->identifier());
                known = tile;
            } else {
                m_tiles.insert(m_tiles.count(), 1, &tile);
            }
        }
        if (m_updates.count() <= 0)
            hbAssertFailed(651, s_CGLayer_cpp);
        break;
    }
    }
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_cglayerTileUpdateUpdates, dataType(), id(),
                    m_updates.count(), m_delayedTiles.count(), m_pendingUpdates.count());
}

static inline const SGContainerElement &tileAt(SGContainerList &tiles, int index)
{
    return tiles[index];
}

static inline void append(SGContainerList &tiles, const SGContainerElement &tile)
{
    tiles.insert(tiles.count(), 1, &tile);
}

void CGLayer::sortTiles(SGContainerList &tiles, SGContainerList &extra)
{
    CHBTrace trace(&traceSortTiles);
    if (tiles.count() > 1) {
        SGContainerList sorted;
        CScreenPoint center = m_drawArea.center();
        int color = 0;
        int step = 200 / tiles.count();
        if (trace.isEnabled(Trace_Notice)) {
            if (!step)
                step = 1;
            for (int i = 0; i < tiles.count(); i++) {
                if (trace.isEnabled(Trace_Debug))
                    trace.debug(s_rCglayerUnsortedTile, tileAt(tiles, i).m_area.m_from.m_x, tileAt(tiles, i).m_area.m_from.m_y, tileAt(tiles, i).m_area.m_to.m_x, tileAt(tiles, i).m_area.m_to.m_y, color + 55, color, color, i,
                                dataType(), id(), tileAt(tiles, i).m_container);
                color += step;
                if (color > 200)
                    color = 200;
            }
            color = 0;
        }
        int i = tiles.count();
        while (--i != -1) {
            int farthest = 0;
            long long maximum = 0;
            int j = tiles.count();
            while (--j != -1) {
                CGTileOffset offset((tiles[j].m_area.m_from.m_x + tiles[j].m_area.m_to.m_x) / 2 - center.m_x,
                                    (tiles[j].m_area.m_from.m_y + tiles[j].m_area.m_to.m_y) / 2 - center.m_y);
                long long distance = offset.m_x * offset.m_x + offset.m_y * offset.m_y;
                if (distance >= maximum) {
                    farthest = j;
                    maximum = distance;
                }
            }
            append(sorted, tiles[farthest]);
            if (isInScale(m_scale) && isTileInDrawArea(tiles[farthest]))
                append(extra, tiles[farthest]);
            tiles.remove(farthest, farthest);
            if (trace.isEnabled(Trace_Notice)) {
                int last = sorted.count() - 1;
                if (trace.isEnabled(Trace_Debug))
                    trace.debug(s_rCglayerSortedTile, tileAt(sorted, last).m_area.m_from.m_x,
                                tileAt(sorted, last).m_area.m_from.m_y, tileAt(sorted, last).m_area.m_to.m_x, tileAt(sorted, last).m_area.m_to.m_y, color, color,
                                color + 55, last, dataType(), id(), tileAt(sorted, last).m_container, maximum);
                color += step;
                if (color > 200)
                    color = 200;
            }
        }
        swap(tiles, sorted);
    }
}

void CGLayer::cancelUpdate()
{
    CHBTrace trace(&traceCancelUpdate);
    CGMutexGuard guard(m_mutex);
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_cglayerStopLayerUpdate, this, id(), dataType());
    int i = m_updates.count();
    while (--i != -1)
        m_updates[i]->cancel();
    i = m_pendingUpdates.count();
    while (--i != -1)
        m_pendingUpdates[i]->cancel();
    clear(m_delayedTiles);
    clear(m_newTiles);
    clear(m_requestedTiles);
    clear(m_tilesInArea);
    m_updates.clear();
    m_pendingUpdates.clear();
    m_isUpdateRequested = 0;
    m_areaUpdate.cancel();
}

void CGLayer::processEvent(const int *event)
{
    CHBTrace trace(&traceProcessEvent);
    CGMutexGuard guard(m_mutex);
    switch (event[0]) {
    case Event_Response:
    case Event_Change:
        if (event[1] == Listener_Layers) {
            if (m_area.count()) {
                const CGLayerChange *change = m_client->lastChange();
                if (m_description && change->m_layer == m_description->id()) {
                    if (trace.isEnabled(Trace_Debug))
                        trace.debug(s_cglayerUpdateType, dataType(), id(), change->m_type);
                    if (change->m_tile != 0 || change->m_outdated != 0) {
                        if (trace.isEnabled(Trace_Debug))
                            trace.debug(s_cglayerUpdate, change->m_outdated, change->m_tile);
                        switch (change->m_type) {
                        case CGLayerChange::Tile_Added:
                        case CGLayerChange::Tile_Changed:
                        case CGLayerChange::Tile_Replaced:
                            m_pendingUpdates.append(new CGTileUpdate(m_client, this, m_collector, change->m_tile, change->m_outdated, change->m_area, 0));
                            break;
                        case CGLayerChange::Tile_Removed:
                            removeTile(change->m_outdated);
                            break;
                        default:
                            hbAssertFailed(780, s_CGLayer_cpp);
                            break;
                        }
                    } else if (m_areaUpdate.isRunning()) {
                        m_areaUpdate.cancel();
                        m_isUpdateRequested = 1;
                    } else {
                        clear(m_requestedTiles);
                        clear(m_tilesInArea);
                        m_areaUpdate.requestArea(m_area.points());
                    }
                }
            }
        } else {
            hbAssertFailed(804, s_CGLayer_cpp);
        }
        break;
    default:
        hbAssertFailed(810, s_CGLayer_cpp);
    }
}

void CGLayer::collectTilesInArea(const SGContainerList &tiles, int isNewRequest)
{
    CHBTrace trace(&traceCollectTilesInArea);
    int requested = 0;
    int isRequested = 0;
    int burst = 0;
    SGContainerList delayed;
    CGTileList kept;
    int i = tiles.count();
    while (--i != -1) {
        unsigned long long container = tiles[i].m_container;
        CGTilePointer &tile = findTile(container, m_tiles);
        if (tile.get() && !tile->content()->isOutdated()) {
            if (trace.isEnabled(Trace_Notice)) {
                if (trace.isEnabled(Trace_Debug))
                    trace.debug(s_cglayerKeepTile, container);
            }
            if (isNewRequest) {
                kept.insert(kept.count(), 1, &tile);
                if (findTile(container, m_newTiles).get())
                    trace.error(s_cglayerTileAlreadyIn3, dataType(), id(), container);
                else
                    m_newTiles.insert(m_newTiles.count(), 1, &tile);
            }
        } else if (!m_requestedTiles.count() || containsRequested(container)) {
            if (burst++ < static_cast<unsigned>(m_burst)) {
                trace.info(s_cglayerTile, container, tile.get() ? s_replace : s_add);
                if (findTile(container, m_newTiles).get()) {
                    if (trace.isEnabled(Trace_Error))
                        trace.critical(s_cglayerTileRequestedTwice, id(), container);
                }
                m_updates.append(new CGTileUpdate(m_client, this, m_collector, container, invalidTileId, tiles[i].m_area, 1));
            } else {
                if (trace.isEnabled(Trace_Notice)) {
                    if (trace.isEnabled(Trace_Debug))
                        trace.debug(s_cglayerDelayTile, container);
                }
                delayed.insert(0, 1, &tiles[i]);
            }
            isRequested = 1;
            m_collector->tilesRequested(this);
            requested++;
        }
    }
    swap(m_delayedTiles, delayed);
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_cglayerRequestedTilesC, requested, tiles.count(), m_tiles.count());
    if (isNewRequest)
        swap(m_tiles, kept);
    if (!m_updates.count()) {
        i = m_newTiles.count();
        while (--i != -1) {
            if (i > 0) {
                int j = i - 1;
                while (--j != -1) {
                    if (m_newTiles[i]->identifier() == m_newTiles[j]->identifier()) {
                        trace.error(s_cglayerCollecttilesinarea, dataType(), id(), m_newTiles[i]->identifier(), s_multipleTimesInNew);
                        ::removeTile(m_newTiles, m_newTiles[i]);
                        m_newTiles.squeeze();
                    }
                }
            }
        }
        swap(m_tiles, m_newTiles);
        clear(m_newTiles);
        m_collector->layerUpdated(this, isRequested);
    }
}

void CGLayer::setDummyTilesInArea()
{
    CHBTrace trace(&traceSetDummyTilesInArea);
    CGMutexGuard guard(m_mutex);
    if (m_requestedTiles.count() && m_tilesInArea.count()) {
        clear(m_requestedTiles);
        if (m_newTiles.count()) {
            trace.warning(s_cglayerNewTileList, m_newTiles.count(), dataType(), id());
            clear(m_newTiles);
        }
        collectTilesInArea(m_tilesInArea, 1);
        clear(m_tilesInArea);
    } else {
        m_collector->layerUpdated(this, 0);
    }
}

void CGLayer::setTilesInArea(const SGContainerList &tiles)
{
    CHBTrace trace(&traceSetTilesInArea);
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_cglayerGetsTiles, dataType(), id(), this, tiles.count());
    CGMutexGuard guard(m_mutex);
    if (tiles.count()) {
        m_tilesInArea = tiles;
        sortTiles(m_tilesInArea, m_requestedTiles);
        if (m_newTiles.count()) {
            trace.warning(s_cglayerNewTileList2, m_newTiles.count(), dataType(), id());
            clear(m_newTiles);
        }
        collectTilesInArea(m_tilesInArea, 1);
    } else {
        m_collector->layerUpdated(this, 0);
    }
}

void CGLayer::tileUpdateDone(CGTileUpdate *update, int isTileUpdate)
{
    CHBTrace trace(&traceTileUpdateDone);
    CGMutexGuard guard(m_mutex);
    if (m_updates.count() == 1) {
        if (m_delayedTiles.count()) {
            if (trace.isEnabled(Trace_Debug))
                trace.debug(s_cglayerMoreTilesTo, m_delayedTiles.count(), m_burst);
            collectTilesInArea(m_delayedTiles, 0);
        } else {
            swap(m_tiles, m_newTiles);
            clear(m_newTiles);
            m_collector->layerUpdated(this, 1);
        }
    }
    if (isTileUpdate == 1)
        m_updates.remove(update);
    else
        m_pendingUpdates.remove(update);
}
