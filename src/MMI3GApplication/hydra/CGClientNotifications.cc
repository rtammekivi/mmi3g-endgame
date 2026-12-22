/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: */
#include "CGClient.h"

extern const CGnTraceContext traceSetNotification __asm__("d_09809dac");
extern const CGnTraceContext traceClearAll __asm__("d_09809db8");
extern const CGnTraceContext traceClearNotification __asm__("d_09809dc4");
extern const char textFalse[] __asm__("s_09809304");
extern const char textSetLayers[] __asm__("s_09809ac8");
extern const char textSetPosition[] __asm__("s_09809af0");
extern const char textSetRange[] __asm__("s_09809b38");
extern const char textSetError[] __asm__("s_09809b84");
extern const char textSetUnknown[] __asm__("s_09809bc0");
extern const char textClearLayers[] __asm__("s_09809c24");
extern const char textClearPosition[] __asm__("s_09809c4c");
extern const char textClearRange[] __asm__("s_09809c80");
extern const char textClearError[] __asm__("s_09809cb0");
extern const char textClearUnknown[] __asm__("s_09809ce0");

void CGClient::setNotification(unsigned attribute, CGClientConsumer *consumer)
{
    CGnTraceScope trace(&traceSetNotification);
    switch (attribute) {
    case AttributeLayers:
        GN_TRACE(&traceSetNotification, GnInfo, (textSetLayers, consumer));
        m_layerConsumers.add(consumer);
        break;
    case AttributePosition: {
        CGClientEvent event;
        int state = m_interfaceProxy->getPositionState();
        const SGMatchedPosition &position = m_interfaceProxy->getPosition();
        GN_TRACE(&traceSetNotification, GnInfo,
                 (textSetPosition, consumer, state, position.m_8.m_x, position.m_8.m_y));
        m_positionConsumers.add(consumer);
        if (state == CGHydraInterfaceProxy::Valid) {
            event.m_requestId = 0;
            event.m_type = EventAttribute;
            event.m_id = AttributePosition;
            if (m_updateInterval == 0xffffffff)
                m_updateInterval = 0;
            consumer->processEvent(event);
        }
        break;
    }
    case AttributeContainer:
        m_containerConsumers.add(consumer);
        break;
    case AttributeNavigableRange: {
        int state = m_interfaceProxy->getNavigableRangeState();
        const SGArea &range = m_interfaceProxy->getNavigableRange();
        GN_TRACE(&traceSetNotification, GnInfo,
                 (textSetRange, state, consumer, range.m_from.m_x, range.m_from.m_y, range.m_to.m_x, range.m_to.m_y));
        m_navigableRangeConsumers.add(consumer);
        if (state == CGHydraInterfaceProxy::Valid) {
            CGClientEvent event;
            event.m_type = EventAttribute;
            event.m_id = AttributeNavigableRange;
            event.m_requestId = 0;
            consumer->processEvent(event);
        }
        break;
    }
    case AttributeErrorPending: {
        int state = m_interfaceProxy->getErrorState();
        const unsigned &error = m_interfaceProxy->getErrorPending();
        GN_TRACE(&traceSetNotification, GnInfo, (textSetError, consumer, state, error));
        m_errorConsumers.add(consumer);
        if (state == CGHydraInterfaceProxy::Valid) {
            CGClientEvent event;
            event.m_type = EventAttribute;
            event.m_id = AttributeErrorPending;
            event.m_requestId = 0;
            consumer->processEvent(event);
        }
        break;
    }
    default:
        GN_ASSERT(&traceSetNotification, GnError, 868, textFalse, (textSetUnknown, consumer));
        break;
    }
}

void CGClient::clearAllNotifications(CGClientConsumer *consumer)
{
    CGnTraceScope trace(&traceClearAll);
    for (;;) {
        int index = m_layerConsumers.indexOf(consumer);
        if (index < 0)
            break;
        m_layerConsumers.remove(index, index);
    }
    for (;;) {
        int index = m_positionConsumers.indexOf(consumer);
        if (index < 0)
            break;
        m_positionConsumers.remove(index, index);
    }
    for (;;) {
        int index = m_containerConsumers.indexOf(consumer);
        if (index < 0)
            break;
        m_containerConsumers.remove(index, index);
    }
    for (;;) {
        int index = m_navigableRangeConsumers.indexOf(consumer);
        if (index < 0)
            break;
        m_navigableRangeConsumers.remove(index, index);
    }
    for (;;) {
        int index = m_errorConsumers.indexOf(consumer);
        if (index < 0)
            break;
        m_errorConsumers.remove(index, index);
    }
}

void CGClient::clearNotification(unsigned attribute, CGClientConsumer *consumer)
{
    CGnTraceScope trace(&traceClearNotification);
    switch (attribute) {
    case AttributeLayers:
        GN_TRACE(&traceClearNotification, GnInfo, (textClearLayers, consumer));
        m_layerConsumers.remove(consumer);
        break;
    case AttributePosition:
        GN_TRACE(&traceClearNotification, GnInfo, (textClearPosition, consumer));
        m_positionConsumers.remove(consumer);
        break;
    case AttributeContainer:
        m_containerConsumers.remove(consumer);
        break;
    case AttributeNavigableRange:
        GN_TRACE(&traceClearNotification, GnInfo, (textClearRange, consumer));
        m_navigableRangeConsumers.remove(consumer);
        break;
    case AttributeErrorPending:
        GN_TRACE(&traceClearNotification, GnInfo, (textClearError, consumer));
        m_errorConsumers.remove(consumer);
        break;
    default:
        GN_ASSERT(&traceClearNotification, GnError, 931, textFalse, (textClearUnknown));
        break;
    }
}
