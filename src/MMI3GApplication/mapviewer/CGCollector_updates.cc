/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memset=0x0804b7cc _ZN14CGListenerListI13IGLayerUpdateE6removeERKPS0_=0x0807bf28 _ZNK14CGListenerListI14IGTileConsumerE2atEi=0x0805f3e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925be50 _ZNK7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925c634 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6insertEiiPKS2_=0x0925cb5c _ZN7CHBListI11TGReferenceI11IGTileLayerEE6removeEii=0x0925c974 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6resizeEiRKS2_=0x0925d670 _ZN7CHBListI11TGReferenceI11IGTileLayerEE7squeezeEv=0x0925bd9c _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ei=0x0925bbdc _ZN7CHBListI11TGReferenceI11IGTileLayerEED1Ev=0x0925b2b0 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZNK7CHBListIP18CGLayerDescriptionEixEi=0x0807193c _ZN7CHBListIP18CGLayerDescriptionEixEi=0x0807193c */
#include "CGCollector.h"

extern const CHBTraceInfo traceUpdateConsumers __asm__("d_09d837a0");
extern const CHBTraceInfo traceLayerUpdateTerminated __asm__("d_09d837d0");
extern const CHBTraceInfo traceRestartUpdate __asm__("d_09d8380c");
extern const CHBTraceInfo traceTilesLoaded __asm__("d_09d837c4");
extern const CHBTraceInfo traceTilesUpdated __asm__("d_09d837b8");
extern const CHBTraceInfo traceHandleErrors __asm__("d_09d83794");
extern const char s_consumers[] __asm__("s_099f84f8");
extern const char s_layerTerminated[] __asm__("s_099f89c0");
extern const char s_typeLayers[] __asm__("s_099f7ec4");
extern const char s_currentPending[] __asm__("s_099f7ef0");
extern const char s_layerRange[] __asm__("s_099f7f2c");
extern const char s_loadedLayer[] __asm__("s_099f83b8");
extern const char s_updateDone[] __asm__("s_099f8404");
extern const char s_restartUpdate[] __asm__("s_099f8424");
extern const char s_prefetching[] __asm__("s_099f8444");
extern const char s_loadedTiles[] __asm__("s_099f8490");
extern const char s_removeLayer[] __asm__("s_099f84d4");
extern const char s_updatedLayer[] __asm__("s_099f8538");
extern const char s_updatedTiles[] __asm__("s_099f8584");
extern const char s_notifyGdb[] __asm__("s_099f85c8");
extern const char s_notifyForcedGdb[] __asm__("s_099f85ec");
extern const char s_notifyPoi[] __asm__("s_099f8618");
extern const char s_notifyRoute[] __asm__("s_099f862c");
extern const char s_errorStart[] __asm__("s_099f81a0");
extern const char s_errorStopsLayer[] __asm__("s_099f81c8");
extern const char s_errorReinserts[] __asm__("s_099f8214");
extern const char s_errorPending[] __asm__("s_099f8258");
extern const char s_errorOutdated[] __asm__("s_099f8298");
extern const char s_errorScaledAreas[] __asm__("s_099f82e4");
extern const char s_errorRestart[] __asm__("s_099f8314");
extern const char s_errorNoRestart[] __asm__("s_099f8340");
extern const char s_errorRestartsLayer[] __asm__("s_099f8378");

void swapLayers(CGTileLayerList &layers, CGTileLayerList &other) __asm__("FUN_0925bc38");
void removeItem(CGTileLayerList &layers, const CGTileLayerPointer &layer) __asm__("FUN_0925ca08");
extern "C" void *memset(void *target, int value, unsigned size);

void CGCollector::updateConsumers()
{
    CHBTrace trace(&traceUpdateConsumers);
    trace.info(s_consumers, m_poiConsumers.count(), m_routeConsumers.count(), m_staticConsumers.count(), m_trailConsumers.count(), this);
    int i = m_poiConsumers.count();
    while (--i != -1)
        m_poiConsumers[i]->updateStarted();
    i = m_routeConsumers.count();
    while (--i != -1)
        m_routeConsumers[i]->updateStarted();
    i = m_staticConsumers.count();
    while (--i != -1)
        m_staticConsumers[i]->updateStarted();
    i = m_trailConsumers.count();
    while (--i != -1)
        m_trailConsumers[i]->updateStarted();
}

void CGCollector::layerUpdateTerminated(CGLayerUpdate *update)
{
    CHBTrace trace(&traceLayerUpdateTerminated);
    trace.info(s_layerTerminated, update);
    CGMutexGuard guard(m_mutex);
    m_layerUpdates.remove(update);
}

static inline int isOptional(int dataType)
{
    return dataType == CGCollector::Layer_Poi || dataType == CGCollector::Layer_Trail;
}

void CGCollector::restartUpdate()
{
    CHBTrace trace(&traceRestartUpdate);
    CGTileLayerList pending(10);
    int currentCount = 0;
    m_restartUpdate = 0;
    m_isPrefetching = 0;
    m_useScaledAreas = 0;
    int i;
    if (m_pendingLayers.count()) {
        i = m_pendingLayers.count();
        while (--i != -1) {
            if ((!m_pendingLayers[i]->isInScale(m_level) && m_isScrolling) || findLayer(m_pendingLayers[i]->id()).get()) {
                if (i < m_currentPendingLayers)
                    m_currentPendingLayers--;
                m_pendingLayers.remove(i, i);
            }
        }
        i = m_pendingLayers.count();
        while (--i != -1) {
            const CGTileLayerPointer &layer = m_pendingLayers[i];
            addPendingLayer(pending, layer, m_level, currentCount);
        }
    }
    i = DataTypes;
    while (--i != -1) {
        if (hasConsumers(i) && !(m_isScrolling && isOptional(i))) {
            int k = m_layers[i].count();
            while (--k != -1) {
                const CGTileLayerPointer &layer = m_layers[i][k];
                addPendingLayer(pending, layer, m_level, currentCount);
            }
            trace.info(s_typeLayers, this, i, m_layers[i].count());
        }
    }
    swapLayers(m_pendingLayers, pending);
    m_currentPendingLayers = currentCount;
    m_processedLayers = 0;
    trace.info(s_currentPending, this, currentCount, m_pendingLayers.count());
    if (trace.isEnabled(8)) {
        int i = m_pendingLayers.count();
        while (--i != -1) {
            IGTileLayer *layer = m_pendingLayers[i].get();
            trace.info(s_layerRange, this, layer->dataType(), layer->id(), layer, layer->description()->minScale(), layer->description()->maxScale());
        }
    }
}

void CGCollector::tilesLoaded(const CGTileLayerPointer &layer, int isNotifying)
{
    CHBTrace trace(&traceTilesLoaded);
    trace.info(s_loadedLayer, this, layer->dataType(), layer->id(), layer.get(), layer->description()->minScale(), layer->description()->maxScale(), m_scale);
    CGMutexGuard guard(m_mutex);
    int isPrefetching = 0;
    if (!findLayer(layer->id()).get()) {
        if (layer->dataType() >= DataTypes)
            hbAssertFailed(1067, s_CGCollector_cpp);
        CGTileLayerList &layers = m_layers[layer->dataType()];
        layers.insert(layers.m_count, 1, &layer);
    }
    layer->dataType();
    processPendingLayers(m_pendingLayers, m_currentPendingLayers, m_processedLayers);
    if (!m_currentLayer.get()) {
        if (m_useScaledAreas || m_isScrolling) {
            trace.info(s_updateDone, this);
            m_pendingLayers.resize(0, CGTileLayerPointer());
            m_pendingLayers.squeeze();
            m_currentPendingLayers = 0;
            m_processedLayers = 0;
            m_useScaledAreas = 0;
        } else {
            if (m_restartUpdate) {
                trace.info(s_restartUpdate, this);
                restartUpdate();
            } else {
                trace.info(s_prefetching, this, m_poiNotifications, m_routeNotifications);
                m_isPrefetchNotified = 1;
                isPrefetching = 1;
                m_useScaledAreas = 1;
                m_currentPendingLayers = m_pendingLayers.count();
                m_processedLayers = 0;
            }
            processPendingLayers(m_pendingLayers, m_currentPendingLayers, m_processedLayers);
        }
    }
    if (trace.isEnabled(8)) {
        int counts[DataTypes];
        memset(counts, 0, sizeof(counts));
        CGTileList tiles;
        int type = DataTypes;
        while (--type != -1) {
            int i = m_layers[type].count();
            while (--i != -1) {
                m_layers[type][i]->collectTiles(tiles);
                counts[type] += tiles.count();
            }
        }
        trace.info(s_loadedTiles, this, counts[0] + counts[1] + counts[2] + counts[3], counts[0], counts[1], counts[2], counts[3]);
    }
    if (layer->dataType() == Layer_Route) {
        int i = m_layers[Layer_Route].count();
        while (--i != -1) {
            if (m_layers[Layer_Route][i]->isObsolete()) {
                trace.info(s_removeLayer, m_layers[Layer_Route][i]->dataType(), m_layers[Layer_Route][i]->id());
                removeLayer(m_layers[Layer_Route][i]);
                removeItem(m_layers[Layer_Route], m_layers[Layer_Route][i]);
            }
        }
    }
    if (layer->isInScale(m_level) && (isNotifying || m_isScrollingFinished || m_notification))
        tilesUpdated(layer);
    if (isPrefetching)
        m_isPrefetching = 1;
}

void CGCollector::tilesUpdated(const CGTileLayerPointer &layer)
{
    CHBTrace trace(&traceTilesUpdated);
    trace.info(s_updatedLayer, this, layer->dataType(), layer->id(), &layer, layer->description()->minScale(), layer->description()->maxScale(), m_scale);
    if (trace.isEnabled(8)) {
        int counts[DataTypes];
        memset(counts, 0, sizeof(counts));
        CGTileList tiles;
        int type = DataTypes;
        while (--type != -1) {
            int i = m_layers[type].count();
            while (--i != -1) {
                m_layers[type][i]->collectTiles(tiles);
                counts[type] += tiles.count();
            }
        }
        trace.info(s_updatedTiles, this, counts[0] + counts[1] + counts[2] + counts[3], counts[0], counts[1], counts[2], counts[3]);
    }
    if (((m_isPrefetching && layer->dataType()) || m_isScrolling) && !m_isScrollingFinished && !m_notification)
        return;
    int i;
    switch (layer->dataType()) {
    case Layer_Static:
        trace.info(s_notifyGdb, this);
        if (m_notification) {
            trace.info(s_notifyForcedGdb, this);
            m_notification = 0;
        }
        i = m_staticConsumers.count();
        while (--i != -1)
            m_staticConsumers[i]->tilesChanged();
        break;
    case Layer_Trail:
        i = m_trailConsumers.count();
        while (--i != -1)
            m_trailConsumers[i]->tilesChanged();
        break;
    case Layer_Route:
        m_routeNotifications++;
        if (layer->isValid()) {
            i = m_routeConsumers.count();
            while (--i != -1) {
                IGTileConsumer *consumer = m_routeConsumers[i];
                int dataSet = layer->description()->m_dataSet;
                CGTileGrid grid = layer->description()->m_grid;
                consumer->layerChanged(dataSet, grid, layer->description()->m_level);
            }
        } else {
            notifyLayerRemoved(layer);
        }
        break;
    case Layer_Poi:
        m_poiNotifications++;
        break;
    default:
        hbAssertFailed(1250, s_CGCollector_cpp);
    }
    if (m_isPrefetchNotified) {
        m_isPrefetchNotified = 0;
        if (m_poiNotifications) {
            trace.info(s_notifyPoi);
            m_poiNotifications = 0;
            i = m_poiConsumers.count();
            while (--i != -1)
                m_poiConsumers[i]->tilesChanged();
        }
        if (m_routeNotifications) {
            trace.info(s_notifyRoute);
            m_routeNotifications = 0;
            i = m_routeConsumers.count();
            while (--i != -1)
                m_routeConsumers[i]->tilesChanged();
        }
    }
}

void CGCollector::handleErrors(const CGTileLayerList &failed)
{
    CHBTrace trace(&traceHandleErrors);
    CGMutexGuard guard(m_mutex);
    trace.info(s_errorStart, this);
    if (m_currentLayer.get()) {
        int i = failed.count();
        while (--i != -1) {
            if (m_currentLayer->id() == failed[i]->id()) {
                trace.info(s_errorStopsLayer, this, m_currentLayer->id());
                m_currentLayer->cancelUpdate();
                m_currentLayer.clear();
                break;
            }
        }
    }
    const CHBList<CGLayerDescription *> &descriptions = *static_cast<const CHBList<CGLayerDescription *> *>(m_client->layerDescriptions());
    int i = failed.count();
    while (--i != -1) {
        const CGTileLayerPointer &layer = failed[i];
        int k = descriptions.count();
        while (--k != -1) {
            if (layer->id() == descriptions[k]->m_tileType) {
                int j = m_pendingLayers.count();
                while (--j != -1) {
                    if (layer->id() == m_pendingLayers[j]->id()) {
                        trace.info(s_errorPending, this, layer->id());
                        break;
                    }
                }
                if (j < 0) {
                    trace.info(s_errorReinserts, this, layer->id());
                    m_pendingLayers.insert(m_pendingLayers.count(), 1, &layer);
                    m_currentPendingLayers++;
                }
                break;
            }
        }
        if (k < 0) {
            IGTileLayer *outdated = findLayer(layer->id()).get();
            if (outdated) {
                trace.info(s_errorOutdated, this, outdated->id());
                removeLayer(outdated);
                removeItem(m_layers[outdated->dataType()], outdated);
            }
        }
    }
    if (!m_currentLayer.get()) {
        if (m_useScaledAreas) {
            trace.info(s_errorScaledAreas);
            m_currentPendingLayers = m_pendingLayers.count();
            m_processedLayers = 0;
            m_useScaledAreas = 0;
        } else if (m_restartUpdate) {
            trace.info(s_errorRestart);
            restartUpdate();
        } else {
            trace.info(s_errorNoRestart);
            m_isPrefetching = 1;
            m_useScaledAreas = 1;
            m_currentPendingLayers = m_pendingLayers.count();
            m_processedLayers = 0;
        }
        if (m_pendingLayers.count() > 0) {
            trace.info(s_errorRestartsLayer, this, m_pendingLayers[m_processedLayers]->id());
            processPendingLayers(m_pendingLayers, m_currentPendingLayers, m_processedLayers);
        }
    }
}
