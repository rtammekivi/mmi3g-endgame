/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra -DCHBSTRING_INLINE_COMPARE_ASSIGN */
/* asmtree-syms: _Znwj=0x0807e738 memcpy=0x08049910 __udivsi3_i4=0x0804a33c _ZN9CHBStringD1Ev=0x08077774 _ZN15CHBSharedMemoryC1EPKcj=0x08c7b480 _ZNK7CHBListI18SGContainerElementEixEi=0x08c84368 */
#include "CGClient.h"

enum { GnDetail = 64 };

extern const CGnTraceContext traceRequest __asm__("d_09809d58");
extern const CGnTraceContext traceResponse __asm__("d_09809d64");
extern const char textFalse[] __asm__("s_09809304");
extern const char textResponseReceived[] __asm__("s_0980930c");
extern const char textBadType[] __asm__("s_09809328");
extern const char textNoRequest[] __asm__("s_09809340");
extern const char textRequestCondition[] __asm__("s_09809368");
extern const char textAttributeReceived[] __asm__("s_09809388");
extern const char textUnknownType[] __asm__("s_098093a4");
extern const char textCreate[] __asm__("s_098093d8");
extern const char textSharedMemory[] __asm__("s_098093f0");
extern const char textMappingFailed[] __asm__("s_0980941c");
extern const char textMappingCondition[] __asm__("s_0980943c");
extern const char textAddress[] __asm__("s_09809444");
extern const char textContainersInArea[] __asm__("s_09809460");
extern const char textContainer[] __asm__("s_0980949c");
extern const char textSingleContainer[] __asm__("s_098094dc");
extern const char textTestOpen[] __asm__("s_09809510");
extern const char textLayersForClass[] __asm__("s_0980952c");
extern const char textClassesOfLayer[] __asm__("s_0980955c");
extern const char textExtended[] __asm__("s_0980958c");
extern const char textMatchedPosition[] __asm__("s_098095c8");
extern const char textNavigable[] __asm__("s_09809600");
extern const char textUnknownResponse[] __asm__("s_0980963c");
extern unsigned short extendedTraceInterval __asm__("d_09a5a058");
extern unsigned short singleTraceInterval __asm__("d_09a5a05c");
extern unsigned short areaTraceInterval __asm__("d_09a5a05e");
extern unsigned short layerTraceInterval __asm__("d_09a5a060");

template <> const SGContainerElement &CHBList<SGContainerElement>::operator[](int i) const;

#define IS_TRACED(count, interval) (interval <= 1 || count % interval == 1)

void CGClient::processRequestEvent(const CGHydraEvent &event)
{
    CGnTraceScope trace(&traceRequest);
    const CGHydraEventHeader &header = event.m_header;
    switch (event.m_header.m_type) {
    case EventResponse:
        GN_ASSERT(&traceRequest, GnError, 1141, textFalse, (textResponseReceived));
        break;
    case EventRequestFailed:
    case EventServerLost:
    case EventServerUnknown: {
        CGClientEvent clientEvent;
        GN_ASSERT(&traceRequest, GnWarning, 1154, textFalse, (textBadType, header.m_type, header.m_id));
        unsigned i;
        int requestId = header.m_requestId;
        for (i = 0; i < RequestAmount; i++) {
            if (m_requests[i].getId() == requestId) {
                clientEvent.m_type = header.m_type;
                clientEvent.m_id = header.m_id;
                clientEvent.m_requestId = requestId;
                m_requests[i].getConsumer()->processEvent(clientEvent);
                break;
            }
        }
        if (i >= RequestAmount)
            GN_ASSERT(&traceRequest, GnError, 1176, textRequestCondition, (textNoRequest));
        break;
    }
    case EventAttribute:
    case EventAttributeInvalid:
        GN_ASSERT(&traceRequest, GnError, 1184, textFalse, (textAttributeReceived));
        break;
    default:
        GN_ASSERT(&traceRequest, GnError, 1192, textFalse, (textUnknownType, header.m_type));
        break;
    }
}

void CGClient::processResponseEvent(const CGHydraEvent &event)
{
    CGnTraceScope trace(&traceResponse);
    const CGHydraEventHeader &header = event.m_header;
    switch (event.m_header.m_type) {
    case EventResponse:
        switch (event.m_header.m_id) {
        case ResponseCreate: {
            CGClientEvent clientEvent;
            CHBString name;
            GN_TRACE(&traceResponse, GnInfo, (textCreate));
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            name = m_interfaceProxy->getSharedMemoryName();
            unsigned size = m_interfaceProxy->getSharedMemorySize();
            GN_TRACE(&traceResponse, GnInfo, (textSharedMemory, name.c_str(), size));
            m_sharedMemory = new CHBSharedMemory(name.c_str(), size);
            int failed = m_sharedMemory->map(0, 1, 0);
            if (failed)
                GN_ASSERT(&traceResponse, GnFatal, 1241, textMappingCondition, (textMappingFailed));
            m_sharedMemoryAddress = m_sharedMemory->address();
            GN_TRACE(&traceResponse, GnInfo, (textAddress, m_sharedMemoryAddress));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseCreate;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            GN_DEBUG();
            break;
        }
        case ResponseGetContainersInArea: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_containers = &m_interfaceProxy->getResponseContainers(m_containersLayer);
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseGetContainersInArea;
            clientEvent.m_requestId = header.m_requestId;
            if (IS_TRACED(m_areaCount, areaTraceInterval)) {
                GN_TRACE(&traceResponse, GnInfo, (textContainersInArea, m_areaCount, this, m_containers->count()));
                for (int i = 0; i < m_containers->count(); i++) {
                    if (i <= 3 || i + 4 >= m_containers->count()) {
                        const SGContainerElement &element = (*m_containers)[i];
                        GN_TRACE(&traceResponse, GnInfo,
                                 (textContainer, i, element.m_area.m_from.m_x, element.m_area.m_from.m_y,
                                  element.m_area.m_to.m_x, element.m_area.m_to.m_y, (unsigned)(element.m_container >> 32), (unsigned)element.m_container, (unsigned)element.m_container, element.m_28));
                    }
                }
            }
            consumer->processEvent(clientEvent);
            m_containers = 0;
            m_containersLayer = 1;
            break;
        }
        case ResponseGetSingleContainer: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            const SGSingleContainer &container = m_interfaceProxy->getResponseContainer();
            if (IS_TRACED(m_singleCount, singleTraceInterval))
                GN_TRACE(&traceResponse, GnInfo, (textSingleContainer, m_singleCount, this, container.m_type));
            if ((unsigned)container.m_type < AccessorFactoryAmount && m_accessorFactorys[container.m_type])
                m_accessor = m_accessorFactorys[container.m_type]->create(container, m_sharedMemoryAddress);
            else
                m_accessor = 0;
            if (m_accessor) {
                m_accessor->m_userData = new SGSingleContainer(container);
                m_accessorState = 2;
            }
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseGetSingleContainer;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            if (m_accessor) {
                m_accessor->destroy();
                m_accessor = 0;
                m_accessorState = 1;
                m_interfaceProxy->requestFreeContainer(container);
            }
            break;
        }
        case ResponseTestOpenFromFile: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_success = m_interfaceProxy->getResponseSuccess(m_layer);
            GN_TRACE(&traceResponse, GnDetail, (textTestOpen));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseTestOpenFromFile;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            m_success = 0;
            m_layer = 1;
            break;
        }
        case ResponseGetLayersForClass: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_success = m_interfaceProxy->getResponseSuccess(m_layer);
            if (IS_TRACED(m_layersForClassCount, layerTraceInterval))
                GN_TRACE(&traceResponse, GnInfo, (textLayersForClass, this, m_layersForClassCount, m_success));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseGetLayersForClass;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            m_success = 0;
            m_layer = 1;
            break;
        }
        case ResponseGetClassesOfLayer: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_success = m_interfaceProxy->getResponseSuccess(m_layer);
            if (IS_TRACED(m_classesOfLayerCount, layerTraceInterval))
                GN_TRACE(&traceResponse, GnInfo, (textClassesOfLayer, this, m_classesOfLayerCount, m_success));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseGetClassesOfLayer;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            m_success = 0;
            m_layer = 1;
            break;
        }
        case ResponseGetExtendedElementInformation: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_success = m_interfaceProxy->getResponseSuccess(m_layer);
            if (IS_TRACED(m_extendedCount, extendedTraceInterval))
                GN_TRACE(&traceResponse, GnInfo, (textExtended, this, m_extendedCount, m_success));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseGetExtendedElementInformation;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            m_success = 0;
            m_layer = 1;
            break;
        }
        case ResponseGetMatchedPositionOnRoute: {
            CGClientEvent clientEvent;
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_success = m_interfaceProxy->getResponseSuccess(m_layer);
            if (IS_TRACED(m_matchedPositionCount, layerTraceInterval))
                GN_TRACE(&traceResponse, GnInfo, (textMatchedPosition, this, m_matchedPositionCount, m_success));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseGetMatchedPositionOnRoute;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            m_success = 0;
            m_layer = 1;
            break;
        }
        case ResponseIsNavigablePosition: {
            CGClientEvent clientEvent;
            int position = m_interfaceProxy->getResponseElement();
            CGClientConsumer *consumer = m_interfaceProxy->getResponseConsumer();
            m_success = m_interfaceProxy->getResponseSuccess(m_layer);
            int isNavigable = getNavigablePosition(position);
            GN_TRACE(&traceResponse, GnInfo, (textNavigable, this, m_success, isNavigable));
            clientEvent.m_type = EventResponse;
            clientEvent.m_id = ResponseIsNavigablePosition;
            clientEvent.m_requestId = header.m_requestId;
            consumer->processEvent(clientEvent);
            m_success = 0;
            m_layer = 1;
            break;
        }
        default:
            GN_ASSERT(&traceResponse, GnError, 1513, textFalse, (textUnknownResponse, header.m_id));
            break;
        }
        break;
    case EventRequestFailed:
    case EventServerLost:
    case EventServerUnknown: {
        CGClientEvent clientEvent;
        GN_ASSERT(&traceResponse, GnWarning, 1530, textFalse, (textBadType, header.m_type, header.m_id));
        unsigned i;
        int requestId = header.m_requestId;
        for (i = 0; i < RequestAmount; i++) {
            if (m_requests[i].getId() == requestId) {
                clientEvent.m_type = header.m_type;
                clientEvent.m_id = header.m_id;
                clientEvent.m_requestId = requestId;
                m_requests[i].getConsumer()->processEvent(clientEvent);
                break;
            }
        }
        if (i >= RequestAmount)
            GN_ASSERT(&traceResponse, GnError, 1552, textRequestCondition, (textNoRequest));
        break;
    }
    case EventAttribute:
    case EventAttributeInvalid:
        GN_ASSERT(&traceResponse, GnError, 1560, textFalse, (textAttributeReceived));
        break;
    default:
        GN_ASSERT(&traceResponse, GnError, 1568, textFalse, (textUnknownType, header.m_type));
        break;
    }
}
