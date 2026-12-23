/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memset=0x0804b7cc _ZN14CGListenerListI13IGLayerUpdateE6removeERKPS0_=0x0807bf28 _ZNK14CGListenerListI14IGTileConsumerE2atEi=0x0805f3e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925be50 _ZNK7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925c634 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6insertEiiPKS2_=0x0925cb5c _ZN7CHBListI11TGReferenceI11IGTileLayerEE6removeEii=0x0925c974 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6resizeEiRKS2_=0x0925d670 _ZN7CHBListI11TGReferenceI11IGTileLayerEE7squeezeEv=0x0925bd9c _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ei=0x0925bbdc _ZN7CHBListI11TGReferenceI11IGTileLayerEED1Ev=0x0925b2b0 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZNK7CHBListIP18CGLayerDescriptionEixEi=0x0807193c _ZN7CHBListIP18CGLayerDescriptionEixEi=0x0807193c _ZN18CGLayerDescriptionC1ERK17CGClientTileLayer=0x092643b4 _Znwj=0x0807e738 _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ev=0x0925a714  _ZNK7CHBListIPK17CGClientTileLayerEixEi=0x0807193c _ZN7CGLayerC1EP13IGHydraClientP18CGLayerDescriptionP11IGCollectoriPiS6_=0x09264e50 */
#include "CGLayer.h"

class CGClientTileLayer {
public:
    virtual ~CGClientTileLayer();
    virtual void destroy();
    virtual const CGClientTileLayer *tileLayer() const;
    int handle() const { return m_handle; }

    int m_handle;
    int m_tileType;
};

extern const char s_099f8644[] __asm__("s_099f8644");
extern const char s_099f8664[] __asm__("s_099f8664");
extern const char s_099f8694[] __asm__("s_099f8694");
extern const char s_099f86c4[] __asm__("s_099f86c4");
extern const char s_099f86f0[] __asm__("s_099f86f0");
extern const char s_099f8720[] __asm__("s_099f8720");
extern const char s_099f8748[] __asm__("s_099f8748");
extern const char s_099f8790[] __asm__("s_099f8790");
extern const char s_099f87c8[] __asm__("s_099f87c8");

extern const CHBTraceInfo traceUpdateLayers __asm__("d_09d837dc");

void swapLayers(CGTileLayerList &layers, CGTileLayerList &other) __asm__("FUN_0925bc38");
void removeItem(CGTileLayerList &layers, const CGTileLayerPointer &layer) __asm__("FUN_0925ca08");

static inline void append(CGTileLayerList &layers, const CGTileLayerPointer &layer)
{
    layers.insert(layers.count(), 1, &layer);
}

static inline IGTileLayer *createLayer(IGHydraClient *client, CGLayerDescription *description, CGCollector *collector, IGLayerConfiguration *configuration, int *mutex, int *statistics)
{
    return new CGLayer(client, description, collector, reinterpret_cast<int>(configuration), mutex, statistics);
}

void CGCollector::updateLayers()
{
    CHBTrace trace(&traceUpdateLayers);
    CGMutexGuard guard(m_mutex);
    m_isPrefetching = 0;
    m_useScaledAreas = 0;
    const CHBList<const CGClientTileLayer *> &layers = *static_cast<const CHBList<const CGClientTileLayer *> *>(m_client->layerDescriptions());
    trace.info(s_099f8644, this, layers.count());
    CGTileLayerList updated[DataTypes];
    CGTileLayerList pending(layers.count());
    int currentCount = 0;
    int i = layers.count();
    while (--i != -1) {
        if (!layers[i])
            hbAssertFailed(861, s_CGCollector_cpp);
        const CGClientTileLayer *source = layers[i]->tileLayer();
        if (!source)
            continue;
        CGTileLayerPointer layer(findLayer(source->handle()));
        if (layer.get()) {
            append(updated[layer->dataType()], layer);
            removeItem(m_layers[layer->dataType()], layer);
            if (trace.isEnabled(8))
                trace.info(s_099f8664, this, layer->dataType(), layer->id(), layer->description()->minScale(), layer->description()->maxScale());
        } else {
            layer = createLayer(m_client, new CGLayerDescription(*source), this, m_configuration, m_mutex, m_tileStatistics->m_values);
            append(updated[layer->dataType()], layer);
            if (trace.isEnabled(8))
                trace.info(s_099f8694, this, layer->dataType(), layer->id(), layer->description()->minScale(), layer->description()->maxScale());
        }
        addPendingLayer(pending, layer, m_level, currentCount);
    }
    i = DataTypes;
    while (--i != -1) {
        int k = m_layers[i].count();
        while (--k != -1) {
            if (i == Layer_Route && m_layers[Layer_Route][k]->isInScale(m_level) && updated[Layer_Route].count()) {
                if (trace.isEnabled(8))
                    trace.info(s_099f86c4, this, m_layers[Layer_Route][k]->dataType(), m_layers[Layer_Route][k]->id());
                m_layers[Layer_Route][k]->setObsolete();
                append(updated[Layer_Route], m_layers[Layer_Route][k]);
            } else {
                if (trace.isEnabled(8))
                    trace.info(s_099f86f0, this, m_layers[i][k]->dataType(), m_layers[i][k]->id());
                removeLayer(m_layers[i][k]);
            }
        }
        swapLayers(m_layers[i], updated[i]);
    }
    swapLayers(m_pendingLayers, pending);
    m_currentPendingLayers = currentCount;
    m_processedLayers = 0;
    if (!m_currentLayer.get()) {
        trace.error(s_099f8720);
        processPendingLayers(m_pendingLayers, m_currentPendingLayers, m_processedLayers);
    } else if (!m_currentLayer->isInScale(m_level) || !findLayer(m_currentLayer->id()).get()) {
        if (m_pendingLayers.count())
            trace.error(s_099f8748, m_currentLayer->dataType(), m_currentLayer->id(),
                        m_pendingLayers[m_processedLayers]->dataType(), m_pendingLayers[m_processedLayers]->id(), m_processedLayers);
        else
            trace.error(s_099f8790, m_currentLayer->dataType(), m_currentLayer->id());
        m_currentLayer->cancelUpdate();
        processPendingLayers(m_pendingLayers, m_currentPendingLayers, m_processedLayers);
    } else {
        trace.error(s_099f87c8, m_currentLayer->dataType(), m_currentLayer->id());
    }
    m_centerLevel = -1;
    i = m_layers[Layer_Static].count();
    while (--i != -1) {
        if (m_layers[Layer_Static][i]->description()->m_maximumScale < static_cast<unsigned>(m_centerLevel))
            m_centerLevel = m_layers[Layer_Static][i]->description()->maxScale();
    }
    updateZoomLevels();
    notifyRequest();
}
