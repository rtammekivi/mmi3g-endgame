/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSDARSTmcDevLogDevCtrl.h"

extern const CHBTraceInfo eventTrace __asm__("d_09a75e40");
extern const char noPriority[] __asm__("s_0940a16c");
extern const char priorityText[] __asm__("s_0940a198");
extern const char reasonTrace[] __asm__("s_0940a1bc");
extern const char connectedText[] __asm__("s_0940a1e4");
extern const char disconnectedText[] __asm__("s_0940a210");
extern const char internalError[] __asm__("s_0940a23c");
extern const char functionNotProcessed[] __asm__("s_0940a278");
extern const char eventNotProcessed[] __asm__("s_0940a2b0");
extern const char reasonNotProcessed[] __asm__("s_0940a2f4");

int CSDARSTmcDevLogDevCtrl::hasPriority(unsigned short address)
{
    switch (m_priority) {
    case 1:
        if (m_firstAddress == address)
            return 1;
        break;
    case 2:
        if (m_secondAddress == address)
            return 1;
        break;
    }
    m_broker.m_logger.info(2, noPriority, address);
    return 0;
}

void CSDARSTmcDevLogDevCtrl::setConnected(unsigned short address, int connected)
{
    if (connected) {
        if (m_firstAddress == address)
            m_firstConnected = 1;
        if (m_secondAddress == address)
            m_secondConnected = 1;
    } else {
        if (m_firstAddress == address)
            m_firstConnected = 0;
        if (m_secondAddress == address)
            m_secondConnected = 0;
    }
    int priority = 0;
    if (m_firstConnected) {
        priority = 1;
        m_broker.activate(m_first);
    }
    if (m_secondConnected) {
        priority = 2;
        m_broker.deleteNotifications();
        m_broker.activate(m_second);
    }
    m_priority = priority;
    m_broker.setNotifications();
    m_active = m_firstConnected || m_secondConnected;
    m_broker.m_logger.info(2, priorityText, m_priority, m_active);
}

void CSDARSTmcDevLogDevCtrl::processEvent(const CSdarsEvent &event)
{
    CHBTrace trace(&eventTrace);
    trace.info(reasonTrace, event.m_notification.m_reason);
    switch (event.m_notification.m_reason) {
    case 11:
        m_broker.m_logger.info(2, connectedText, event.m_notification.m_address);
        setConnected(event.m_notification.m_address, 1);
        break;
    case 12:
        m_broker.m_logger.info(2, disconnectedText, event.m_notification.m_address);
        setConnected(event.m_notification.m_address, 0);
        break;
    case 14: {
        const CSdarsNotification &notification = event.m_notification;
        unsigned short functionId = event.m_notification.m_functionId;
        int first = notification.m_8[0];
        int second = notification.m_8[1];
        m_broker.m_logger.info(2, internalError, functionId, first, second);
        break;
    }
    case 0:
    case 1:
    case 2:
    case 4:
        if (hasPriority(event.m_notification.m_address))
            m_broker.processEvent(event);
        else
            m_broker.m_logger.info(2, functionNotProcessed, event.m_notification.m_functionId);
        break;
    case 22:
    case 23:
        if (hasPriority(event.m_notification.m_address))
            m_broker.processMotherDataChannelEvent(event, (CHBEventHandler *)this);
        else
            m_broker.m_logger.info(2, eventNotProcessed, event.m_notification.m_functionId, event.m_notification.m_reason);
        break;
    default:
        m_broker.m_logger.info(2, reasonNotProcessed, event.m_notification.m_reason);
        break;
    case 5:
        break;
    }
}
