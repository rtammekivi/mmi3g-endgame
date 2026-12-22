/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __udivsi3_i4=0x0804a33c _ZdlPv=0x0807e414 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN7CHBListIP8CGClientEixEi=0x08c84da8 _ZNK7CHBListI7SGPointEixEi=0x08c84ebc */
#include "CGClient.h"

extern const CGnTraceContext traceRegister __asm__("d_09809d1c");
extern const CGnTraceContext traceGetSingleContainer __asm__("d_09809d28");
extern const CGnTraceContext traceFreeContainer __asm__("d_09809d34");
extern const CGnTraceContext traceSetPreferredScale __asm__("d_09809d40");
extern const CGnTraceContext traceGetExtended __asm__("d_09809d4c");
extern const CGnTraceContext traceSetUpdateFrequency __asm__("d_09809d70");
extern const CGnTraceContext traceGetContainersInArea __asm__("d_09809d7c");
extern const char textFactoryCondition[] __asm__("s_09808ea4");
extern const char textReplacingFactory[] __asm__("s_09808f28");
extern const char textGetSingleContainer[] __asm__("s_09808f60");
extern const char textFreeContainer[] __asm__("s_09808fc4");
extern const char textAccessorCondition[] __asm__("s_09808ff8");
extern const char textEmpty[] __asm__("d_0980901c");
extern const char textGetExtended[] __asm__("s_09809160");
extern const char textLayerHandleNull[] __asm__("s_098091c0");
extern const char textLayerHandle[] __asm__("s_098091fc");
extern const char textInterval[] __asm__("s_09809680");
extern const char textGetContainersInArea[] __asm__("s_098096d8");
extern const char textAreaCondition[] __asm__("s_09809728");
extern const char textEmptyPointList[] __asm__("s_0980973c");
extern unsigned positionUpdateInterval __asm__("d_09a5a054");
extern unsigned short extendedTraceInterval __asm__("d_09a5a058");
extern unsigned short freeTraceInterval __asm__("d_09a5a05a");
extern unsigned short singleTraceInterval __asm__("d_09a5a05c");
extern unsigned short areaTraceInterval __asm__("d_09a5a05e");
extern CMutex clientsMutex __asm__("d_09d0aeec");
extern CHBList<CGClient *> clients __asm__("d_09d0af0c");

template <> CGClient *&CHBList<CGClient *>::operator[](int i);
template <> const SGPoint &CHBList<SGPoint>::operator[](int i) const;

#define IS_TRACED(count, interval) (interval <= 1 || count % interval == 1)

inline const SGPoint &first(const CHBList<SGPoint> &points)
{
    return points[0];
}

inline const SGPoint &last(const CHBList<SGPoint> &points)
{
    return points[points.count() - 1];
}

void CGClient::registerAccessorFactory(unsigned type, CGClientAccessorFactory *factory)
{
    CGnTraceScope trace(&traceRegister);
    if (factory && m_accessorFactorys[type] && factory != m_accessorFactorys[type])
        GN_ASSERT(&traceRegister, GnError, 356, textFactoryCondition, (textReplacingFactory));
    m_accessorFactorys[type] = factory;
}

void CGClient::requestGetSingleContainer(CGClientConsumer *consumer, unsigned layer, unsigned long long container)
{
    CGnTraceScope trace(&traceGetSingleContainer);
    m_singleCount++;
    if (IS_TRACED(m_singleCount, singleTraceInterval))
        GN_TRACE(&traceGetSingleContainer, GnInfo,
                 (textGetSingleContainer, m_singleCount, this, layer, (unsigned)(container >> 32), (unsigned)container));
    Request &request = addRequest(consumer);
    request.m_id = m_interfaceProxy->requestGetSingleContainer(this, (int)consumer, (const int &)layer,
                                                               (const SGContainerHandle &)container);
}

void CGClient::requestFreeContainer(CGClientAccessor *accessor)
{
    CGnTraceScope trace(&traceFreeContainer);
    if (accessor && accessor->getUserData()) {
        m_freeCount++;
        if (IS_TRACED(m_freeCount, freeTraceInterval))
            GN_TRACE(&traceFreeContainer, GnInfo,
                     (textFreeContainer, m_freeCount, this, accessor, accessor->getUserData()->m_type));
        m_interfaceProxy->requestFreeContainer(*accessor->getUserData());
        delete accessor->getUserData();
        accessor->destroy();
    } else {
        GN_ASSERT(&traceFreeContainer, GnError, 497, textAccessorCondition, (textEmpty));
    }
}

void CGClient::requestSetPreferredScale(CGClientConsumer *, const int &scale)
{
    CGnTraceScope trace(&traceSetPreferredScale);
    m_interfaceProxy->requestSetPreferredScale(scale);
}

void CGClient::requestGetExtendedElementInformation(CGClientConsumer *consumer, const int &layer,
                                                    const unsigned long long &container, const int &element,
                                                    const CHBList<unsigned short> &types)
{
    CGnTraceScope trace(&traceGetExtended);
    m_extendedCount++;
    if (IS_TRACED(m_extendedCount, extendedTraceInterval))
        GN_TRACE(&traceGetExtended, GnInfo,
                 (textGetExtended, m_extendedCount, this, layer, (unsigned)(container >> 32), (unsigned)container, element,
                  types.count()));
    if (!layer)
        GN_ASSERT(&traceGetExtended, GnError, 669, textLayerHandle, (textLayerHandleNull));
    Request &request = addRequest(consumer);
    request.m_id = m_interfaceProxy->requestGetExtendedElementInformation(
        this, (int)consumer, layer, (const SGContainerHandle &)container, element, types);
}

void CGClient::requestSetPositionUpdateFrequency(CGClientConsumer *, const unsigned &interval)
{
    CGnTraceScope trace(&traceSetUpdateFrequency);
    GN_TRACE(&traceSetUpdateFrequency, GnInfo, (textInterval, interval));
    CHeapLock lock(clientsMutex);
    unsigned minimum = interval;
    m_updateInterval = minimum;
    m_lastUpdate = 0;
    for (int i = 0; i < clients.count(); i++) {
        if (clients[i] && minimum > clients[i]->m_updateInterval)
            minimum = clients[i]->m_updateInterval;
    }
    positionUpdateInterval = minimum;
    m_interfaceProxy->requestSetPositionUpdateFrequency(minimum);
}

void CGClient::requestGetContainersInArea(CGClientConsumer *consumer, unsigned layer, const CHBList<SGPoint> &area)
{
    CGnTraceScope trace(&traceGetContainersInArea);
    m_areaCount++;
    if (IS_TRACED(m_areaCount, areaTraceInterval)) {
        if (area.count() >= 1)
            GN_TRACE(&traceGetContainersInArea, GnInfo,
                     (textGetContainersInArea, m_areaCount, this, layer, area.count(), first(area).m_x, first(area).m_y,
                      last(area).m_x, last(area).m_y));
        else
            GN_ASSERT(&traceGetContainersInArea, GnError, 383, textAreaCondition, (textEmptyPointList));
    }
    Request &request = addRequest(consumer);
    request.m_id = m_interfaceProxy->requestGetContainersInArea(this, (int)consumer, (const int &)layer,
                                                                (const CHBList<SGContainerHandle> &)area);
}
