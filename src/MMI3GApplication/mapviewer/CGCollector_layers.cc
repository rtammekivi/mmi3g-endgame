/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGAreaC1Ev=0x09261e98 _ZNK14CGListenerListI14IGTileConsumerE2atEi=0x0805f3e4 _ZNK14CGListenerListI17IGRequestListenerE2atEi=0x0805f3e4 _ZNK14CGListenerListI20IGStatisticsListenerE2atEi=0x0805f3e4 atexit=0x0804bfac __tcf_0=0x0925a804 _ZGVZN11CGCollector9findLayerERKiE7noLayer=0x09d83878 _ZZN11CGCollector9findLayerERKiE7noLayer=0x09d83880 memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925be50 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6insertEiiPKS2_=0x0925cb5c _ZN7CHBListIiEixEi=0x0806baf8 _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI12CScreenPointEaSERKS1_=0x08d149bc _ZN6CGAreaD1Ev=0x09261e80 */
#include "CGCollector.h"

struct CGStatistics {
    int m_values[4];
};

extern const CHBTraceInfo traceConnect __asm__("d_09d837ac");
extern const CHBTraceInfo traceProcessLayerEvent __asm__("d_09d83800");
extern const char s_layerUpdateEvent[] __asm__("s_099f87f4");

int CGCollector::hasConsumers(unsigned dataType) const
{
    switch (dataType) {
    case Layer_Poi:
        return m_poiConsumers.count() != 0;
    case Layer_Route:
        return m_routeConsumers.count() != 0;
    case Layer_Static:
        return m_staticConsumers.count() != 0;
    case Layer_Trail:
        return m_trailConsumers.count() != 0;
    }
    hbAssertFailed(998, s_CGCollector_cpp);
    return 0;
}

void CGCollector::removeAllTiles()
{
    int type = DataTypes;
    while (--type != -1) {
        int i = m_layers[type].count();
        while (--i != -1)
            m_layers[type][i]->removeTiles();
    }
    m_isTileRemovalDone = 1;
}

CGTileLayerPointer &CGCollector::findLayer(const int &id)
{
    static CGTileLayerPointer noLayer;
    for (int type = 0; type < DataTypes; type++) {
        int i = m_layers[type].count();
        while (--i != -1) {
            if (id == m_layers[type][i]->id())
                return m_layers[type][i];
        }
    }
    return noLayer;
}

static inline int isInScale(IGTileLayer *layer, const int &level)
{
    return layer->isInScale(level);
}

static inline void setZoomLevel(IGTileLayer *layer, const int &level)
{
    layer->setZoomLevel(level);
}

static inline void setPitchAngle(IGTileLayer *layer, const int &angle)
{
    layer->setPitchAngle(angle);
}

void CGCollector::updateZoomLevels()
{
    int type = DataTypes;
    while (--type != -1) {
        int i = m_layers[type].count();
        while (--i != -1) {
            int last = 0x7fffffff;
            m_layers[type][i]->setZoomLevel(0);
            int k = m_optimizedZoomLevels.count();
            while (--k != -1) {
                if (isInScale(m_layers[type][i].get(), m_optimizedZoomLevels[k])
                    && m_optimizedZoomLevels[k] > m_layers[type][i]->zoomLevel()) {
                    last = k;
                    setZoomLevel(m_layers[type][i].get(), m_optimizedZoomLevels[k]);
                    if (k < m_pitchAngles.count())
                        setPitchAngle(m_layers[type][i].get(), m_pitchAngles[k]);
                }
            }
            if (last < m_zoomLevels.count())
                setZoomLevel(m_layers[type][i].get(), m_zoomLevels[last]);
        }
    }
}

int CGCollector::updateCenter(const CScreenPoint &center)
{
    if (m_centeredArea.count() && m_centerLevel != -1) {
        CGArea area;
        area.m_scale = m_centeredArea.scale();
        area.m_level = m_centeredArea.level();
        int i;
        for (i = 0; i < m_centeredArea.count(); i++)
            area.append(m_centeredArea[i] + (center - m_centeredArea.center()));
        area.m_center = center;
        m_centeredArea = area;
        i = m_centeredArea.count();
        while (--i != -1) {
            if (!m_allowedArea.contains(m_centeredArea[i].x(), m_centeredArea[i].y()))
                return 0;
        }
    }
    return 1;
}

void CGCollector::addLayer(const CGTileLayerPointer &layer)
{
    int id = layer->id();
    CGMutexGuard guard(m_mutex);
    CGTileLayerPointer &present = findLayer(id);
    if (present.get()) {
        present->cancelUpdate();
        present = layer;
    } else {
        if (layer->dataType() >= DataTypes)
            hbAssertFailed(1021, s_CGCollector_cpp);
        CGTileLayerList &layers = m_layers[layer->dataType()];
        layers.insert(layers.m_count, 1, &layer);
    }
}

void CGCollector::addPendingLayer(CGTileLayerList &pending, const CGTileLayerPointer &layer, int level, int &currentCount)
{
    if (layer->isObsolete())
        return;
    if (layer->isInScale(level)) {
        if (m_drawArea.m_points.count()) {
            pending.insert(0, 1, &layer);
            currentCount++;
        }
    } else if (m_prefetchArea.m_points.count()) {
        if (m_useScaledAreas)
            currentCount++;
        pending.insert(pending.count(), 1, &layer);
    }
}

void CGCollector::notifyLayerRemoved(const CGTileLayerPointer &layer)
{
    if (layer->isInScale(m_level) && layer->dataType() == Layer_Route) {
        int i = m_routeConsumers.count();
        while (--i != -1) {
            IGTileConsumer *consumer = m_routeConsumers[i];
            int dataSet = layer->description()->m_dataSet;
            CGTileGrid grid = layer->description()->m_grid;
            consumer->layerRemoved(dataSet, grid, layer->description()->m_level);
        }
    }
}

void CGCollector::updateStatistics()
{
    updateConsumers();
    CGStatistics current = *statistics();
    int i = m_statisticsListeners.count();
    while (--i != -1)
        m_statisticsListeners[i]->statisticsChanged(current);
}

void CGCollector::notifyRequest()
{
    if (!m_isRequestNotified && m_layers[Layer_Static].count()) {
        int i = m_requestListeners.count();
        while (--i != -1)
            m_requestListeners[i]->requestStarted();
        m_isRequestNotified = 1;
    }
}

void CGCollector::connect()
{
    CHBTrace trace(&traceConnect);
    m_retryTimer.start();
    m_client->addListener(0xc0000000, this);
    updateLayers();
}

void CGCollector::processLayerEvent(const int *event)
{
    CHBTrace trace(&traceProcessLayerEvent);
    switch (event[0]) {
    case 512:
    case 514:
        if (event[1] == static_cast<int>(0xc0000000)) {
            trace.info(s_layerUpdateEvent);
            updateLayers();
        } else {
            hbAssertFailed(556, s_CGCollector_cpp);
        }
        break;
    default:
        hbAssertFailed(561, s_CGCollector_cpp);
    }
}
