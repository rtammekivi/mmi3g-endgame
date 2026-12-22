/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CTMCTunerDevLogDevCtrl.h"

extern const CHBTraceInfo eventTrace __asm__("d_09a75da8");
extern const char noPriority[] __asm__("s_09409290");
extern const char priorityText[] __asm__("s_094092a4");
extern const char connectedText[] __asm__("s_094092cc");
extern const char disconnectedText[] __asm__("s_094092f8");
extern const char internalError[] __asm__("s_09409324");
extern const char errorReason[] __asm__("s_09409360");
extern const char notProcessed[] __asm__("s_09409394");

int CTMCTunerDevLogDevCtrl::hasPriority(unsigned short address)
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
    m_broker.m_logger.warning(2, noPriority, address);
    return 0;
}

void CTMCTunerDevLogDevCtrl::setConnected(unsigned short address, int connected)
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
        m_broker.deleteNotifications(m_first);
        m_broker.activate(m_second);
    }
    m_priority = priority;
    m_broker.setNotifications();
    m_active = m_firstConnected || m_secondConnected;
    m_broker.m_logger.info(2, priorityText, m_priority, m_active);
}

void CTMCTunerDevLogDevCtrl::processEvent(const CSdarsEvent &event)
{
    CHBTrace trace(&eventTrace);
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
        m_broker.m_logger.warning(2, internalError, functionId, first, second);
        break;
    }
    case 1:
    case 2:
    case 7:
        if (hasPriority(event.m_notification.m_address))
            m_broker.processEvent(event);
        break;
    case 4:
        m_broker.m_logger.warning(2, errorReason, event.m_notification.m_functionId);
        break;
    default:
        m_broker.m_logger.warning(2, notProcessed);
        break;
    }
}
