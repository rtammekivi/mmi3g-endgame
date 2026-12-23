/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24CGSurfaceTextureIteratorD1Ev=0x09348b02 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc */
#include "CGSurfaceData.h"
#include "CHBTrace.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memset(void *to, int value, unsigned size);

extern const CHBTraceInfo traceFreeAccessors __asm__("d_09d8abd8");
extern const CHBTraceInfo traceRequestNext __asm__("d_09d8ab84");
extern const CHBTraceInfo traceRequestContainers __asm__("d_09d8ab9c");
extern const CHBTraceInfo traceLayerUpdate __asm__("d_09d8aba8");
extern const CHBTraceInfo traceSetArea __asm__("d_09d8abcc");
extern const CHBTraceInfo traceProcessContainers __asm__("d_09d8abb4");
extern const CHBTraceInfo traceSingleContainer __asm__("d_09d8abc0");
extern const CHBTraceInfo traceHandlerEvent __asm__("d_09d8abe4");
extern const char dataSource[] __asm__("s_09a12b7c");
extern const char handlerSource[] __asm__("s_09a13270");
extern const char textFreeing[] __asm__("s_09a12b90");
extern const char textQueue[] __asm__("s_09a12bb0");
extern const char textQueueEntry[] __asm__("s_09a12bd4");
extern const char textSending[] __asm__("s_09a12bdc");
extern const char textRequestingTile[] __asm__("s_09a12c20");
extern const char textRequestingArea[] __asm__("s_09a12c3c");
extern const char textNoLayer[] __asm__("s_09a12c74");
extern const char textAreaPoint[] __asm__("s_09a12c98");
extern const char textLostLayer[] __asm__("s_09a12cd4");
extern const char textLayerHeader[] __asm__("s_09a12ce4");
extern const char textLayerRow[] __asm__("s_09a12d10");
extern const char textSettingArea[] __asm__("s_09a12d24");
extern const char textAreaTile[] __asm__("s_09a12d40");
extern const char textAreaUnchanged[] __asm__("s_09a12d4c");
extern const char textContainersReceived[] __asm__("s_09a12db8");
extern const char textContainerNeeded[] __asm__("s_09a12dd0");
extern const char textContainerKnown[] __asm__("s_09a12df0");
extern const char textGotAccessor[] __asm__("s_09a12eb0");
extern const char textUnknownAccessor[] __asm__("s_09a12ed4");
extern const char textNullAccessor[] __asm__("s_09a12efc");
extern const char textHandlerUnknownEvent[] __asm__("d_09a13238");
extern const char textHandlerUnknownType[] __asm__("s_09a13294");

void CGSurfaceData::freeObsoleteAccessors()
{
    CHBTrace trace(&traceFreeAccessors);
    if (!m_hydra) {
        hbAssertFailed(528, dataSource);
    } else {
        CGSurfaceTextureIterator textures = m_tiles.textures(WithAccessor);
        while (textures.next()) {
            CGSurfaceTexture *texture = textures.current();
            CGSurfaceAccessor *accessor = texture->m_accessor;
            if (!accessor) {
                hbAssertFailed(540, dataSource);
            } else if (texture->hasTexture() || !texture->m_isVisible) {
                trace.info(textFreeing, accessor->container());
                m_hydra->release(accessor);
                if (!texture->hasTexture())
                    m_tiles.deleteElement(texture);
                else
                    texture->releaseAccessor();
            }
        }
    }
}

void CGSurfaceData::requestNext()
{
    CHBTrace trace(&traceRequestNext);
    if (trace.isEnabled(8)) {
        trace.info(textQueue, m_requests.count());
        for (int i = 0; i < m_requests.count(); i++) {
            const CGSurfaceRequest &request = m_requests.at(i);
            trace.info(textQueueEntry, request.m_layer, m_requests.at(i).container());
        }
    }
    if (m_requests.count() && checkTileLimit() && isConnected()) {
        int queued = m_requests.count();
        int cached = m_tileLimit - m_tiles.count();
        int handlers = m_handlers.count();
        int count = queued;
        if (count > cached)
            count = cached;
        if (count > handlers)
            count = handlers;
        trace.info(textSending, queued, cached, handlers, count);
        for (int i = 0; i < count; i++) {
            CGSurfaceDataResponseHandler *handler = m_handlers.at(m_handlers.count() - 1);
            m_handlers.removeLast();
            const CGSurfaceRequest &request = m_requests.at(m_requests.count() - 1);
            m_requests.removeLast();
            handler->setRequest(request, m_currentFlags);
            trace.info(textRequestingTile, request.m_layer, request.m_container);
            m_hydra->start(handler, request.m_layer, request.m_container);
        }
        m_state = 1;
    } else if (m_handlers.count() == m_tileLimit) {
        m_state = 0;
    }
    if (!m_state && m_requests.count())
        startTimer();
}

void CGSurfaceData::requestContainersInArea()
{
    CHBTrace trace(&traceRequestContainers);
    if (m_hydra) {
        if (m_layers[m_level]) {
            trace.info(textRequestingArea, m_layers[m_level], m_level);
            m_requestedFlags = m_flags[m_level];
            m_hydra->requestContainers(this, m_layers[m_level], m_area);
        } else {
            trace.info(textNoLayer, m_level);
        }
        if (trace.isEnabled(8)) {
            for (int i = 0; i < m_area.count(); i++)
                trace.info(textAreaPoint, m_area.item(i).m_x / 100, m_area.item(i).m_y / 100);
        }
    }
}

void CGSurfaceData::processLayerUpdate()
{
    CHBTrace trace(&traceLayerUpdate);
    unsigned oldLayers[32];
    memcpy(oldLayers, m_layers, sizeof(oldLayers));
    memset(m_layers, 0, sizeof(m_layers));
    if (m_hydra) {
        int state = m_hydra->m_layerState;
        CGSurfaceLayerSources &layers = m_hydra->layers();
        if (state == 2) {
            for (int i = 0; i < layers.count(); i++) {
                CGSurfaceLayer *layer = layers.at(i)->surfaceLayer();
                if (layer) {
                    m_layers[layer->level()] = layer->m_id;
                    m_flags[layer->level()] = 42;
                }
            }
        }
    }
    for (unsigned i = 0; i < 32; i++) {
        if (!m_layers[i] && oldLayers[i]) {
            trace.info(textLostLayer, oldLayers[i]);
            cancelRequests(oldLayers[i]);
        }
    }
    if (trace.isEnabled(8)) {
        trace.info(textLayerHeader);
        for (unsigned i = 0; i < 32; i++)
            trace.info(textLayerRow, i, oldLayers[i], m_layers[i], m_layers[i] != oldLayers[i] ? '*' : ' ');
    }
}

void CGSurfaceData::setArea(const CGSurfaceTileList &area, unsigned char level)
{
    CHBTrace trace(&traceSetArea);
    CGMutexLock lock(&m_mutex);
    if (m_level != level || (area == m_area) != 1) {
        if (trace.isEnabled(8)) {
            trace.info(textSettingArea, level);
            for (int i = 0; i < area.count(); i++) {
                const CGSurfaceTile &tile = area.at(i);
                trace.info(textAreaTile, tile.m_x, area.at(i).m_y);
            }
        }
        m_area = area;
        m_level = level;
        requestContainersInArea();
    } else {
        trace.info(textAreaUnchanged);
    }
}

void CGSurfaceData::processContainersInArea()
{
    CHBTrace trace(&traceProcessContainers);
    if (!m_hydra) {
        hbAssertFailed(257, dataSource);
    } else {
        const CGSurfaceContainerList *containers = m_hydra->containers();
        if (m_hydra->hasContainers()) {
            CGSurfaceRequestList &requests = m_requests;
            CGSurfaceRequest request;
            requests.resize(0, request);
            m_currentFlags = m_requestedFlags;
            trace.info(textContainersReceived, containers->count());
            for (int i = 0; i < containers->count(); i++) {
                request.set(containers->at(i).m_request.m_layer, containers->at(i).m_request.m_container);
                if (!m_tiles.contains(request)) {
                    trace.info(textContainerNeeded, request.m_layer, request.m_container);
                    m_requests.append(request);
                } else {
                    trace.info(textContainerKnown, request.m_layer, request.m_container);
                }
            }
            m_tiles.setVisible(containers);
        }
        if (!m_state)
            requestNext();
    }
}

void CGSurfaceData::processContainer(CGSurfaceDataResponseHandler *handler)
{
    CHBTrace trace(&traceSingleContainer);
    if (!handler) {
        hbAssertFailed(319, dataSource);
    } else {
        CGSurfaceRequest request = handler->request();
        m_handlers.append(handler);
        if (!m_hydra) {
            hbAssertFailed(325, dataSource);
        } else {
            if (m_state != 1)
                hbAssertFailed(327, dataSource);
            CGSurfaceAccessor *accessor = m_hydra->result().takeAccessor();
            if (accessor) {
                CGSurfaceAccessor *surface = accessor->surface();
                if (surface) {
                    trace.info(textGotAccessor, surface, request.m_layer, request.m_container);
                    m_tiles.addSurfaceTexture(request, surface, handler->m_flags);
                    CGSurfaceSignal().post();
                } else {
                    trace.error(textUnknownAccessor, accessor->type());
                    m_hydra->release(accessor);
                }
            } else {
                trace.warning(textNullAccessor);
            }
            requestNext();
        }
    }
}

void CGSurfaceDataResponseHandler::processEvent(const CGSurfaceHydraEvent *event)
{
    CHBTrace trace(&traceHandlerEvent);
    if (event->m_event != 0x80000001) {
        trace.error(textHandlerUnknownEvent, event->m_event);
        hbAssertFailed(64, handlerSource);
        return;
    }
    switch (event->m_type) {
    case 0x200:
    case 0x202:
        m_data->processContainer(this);
        break;
    case 0x201:
        m_data->processContainerRequestError(this);
        break;
    default:
        trace.error(textHandlerUnknownType, event->m_type);
        break;
    }
}
