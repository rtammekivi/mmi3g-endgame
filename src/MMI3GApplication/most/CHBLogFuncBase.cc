/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN14CHBLogFuncBase7onTimerEP13CHBTimerEvent=0x08c6d54c _ZN14CHBLogFuncBase13stopBusyTimerEv=0x08c6d7b4 _ZN14CHBLogFuncBase19stopProcessingTimerEv=0x08c6d980 _ZN14CHBLogFuncBase13sendErrorByteEihh=0x08c6dedc _ZN14CHBLogFuncBase9sendErrorEih16CHBMessageStream=0x08c6df84 _ZN14CHBLogFuncBase16readERRORMessageEP16CHBMessageStream=0x08c6e040 _ZN14CHBLogFuncBase11sendMessageEP16CHBMessageStreami=0x08c6e1b0 _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CHBLogFuncBase.h"

extern const CHBTraceInfo traceTimer __asm__("d_09d0ab64");
extern const CHBTraceInfo traceSend __asm__("d_09d0ab70");
extern const char msgRetryFailed[] __asm__("s_09804ba0");
extern const char fileName[] __asm__("s_09804b8c");
extern const char msgNotConnected[] __asm__("s_09804bb8");
extern const char msgTooLong[] __asm__("s_09804bfc");

enum {
    EVENT_STATUS = 1,
    EVENT_RESULT = 2,
    EVENT_ERROR = 4,
    EVENT_PROCESSING = 7,
    EVENT_RESPONSE_TIMEOUT = 10,
    EVENT_RESULT_TIMEOUT = 8,
    EVENT_NOTIFICATION_TIMEOUT = 9,
    EVENT_SEND_FAILED = 20,
    EVENT_RETRY_TIMEOUT = 24,
    EVENT_PROCESSING_TIMEOUT = 25
};

class CHBLogDevList {
public:
    CHBEventHandler *&at(int index) __asm__("FUN_0805f3e4");

    int m_count;
};

CHBLogDevList *eventHandlers(CHBMOSTConfiguration *configuration) __asm__("FUN_0808d77e");
void forwardEvent(CHBEventHandler *handler, CHBLogFuncEvent *event, int status) __asm__("FUN_0808d530");

static inline int isEither(MessageStatus status, int first, int second)
{
    return status == first || status == second;
}

void CHBLogFuncBase::stopRetryTimer()
{
    if (!m_timesNotification)
        m_retryTimer.stop();
}

void CHBLogFuncBase::startRetryTimer()
{
    if (!(m_retryTimer.isActive() && !m_timesNotification) && m_config->m_retryTimeout && m_config->m_maxRetries) {
        if (m_retryTimer.isActive()) {
            m_retries = 0;
            m_retryTimer.stop();
        }
        m_timesNotification = 0;
        m_retryTimer.start(m_config->m_retryTimeout, 1);
    }
}

void CHBLogFuncBase::onTimer(CHBTimerEvent *event)
{
    CHBTrace trace(&traceTimer);
    if (CHBFuncTimer::matches(event->m_timerId, &m_retryTimer)) {
        if (m_timesNotification) {
            if (m_retries < m_config->m_maxNotifications) {
                retryNotification();
                m_retries++;
            } else {
                m_retries = 0;
                sendError(EVENT_NOTIFICATION_TIMEOUT, 0, CHBMessageStream());
            }
        } else if (m_retries < m_config->m_maxRetries) {
            if (!sendMessage(&m_lastMessage, m_lastOpType))
                trace.info(msgRetryFailed);
            m_retries++;
            startRetryTimer();
        } else {
            m_retries = 0;
            abortRetries();
            sendError(EVENT_RETRY_TIMEOUT, 0, CHBMessageStream());
        }
    } else if (CHBFuncTimer::matches(event->m_timerId, &m_busyTimer)) {
        if (m_busyRetries < m_busyRetryLimit) {
            if (!sendMessage(&m_lastMessage, m_lastOpType))
                trace.info(msgRetryFailed);
            m_busyRetries++;
        }
    } else if (CHBFuncTimer::matches(event->m_timerId, &m_responseTimer)) {
        if (!m_timesNotification)
            m_retries = 0;
        stopRetryTimer();
        stopBusyTimer();
        sendError(EVENT_RESPONSE_TIMEOUT, 0, CHBMessageStream());
    } else if (CHBFuncTimer::matches(event->m_timerId, &m_resultTimer)) {
        stopBusyTimer();
        sendError(EVENT_RESULT_TIMEOUT, 0, CHBMessageStream());
    } else if (CHBFuncTimer::matches(event->m_timerId, &m_processingTimer)) {
        sendError(EVENT_PROCESSING_TIMEOUT, 0, CHBMessageStream());
    } else {
        hbAssertFailed(524, fileName);
    }
}

void CHBLogFuncBase::stopBusyTimer()
{
    if (m_busyTimer.isActive() && m_config->m_timeout40)
        m_busyTimer.stop();
}

void CHBLogFuncBase::startNotificationTimer()
{
    if (notificationsEnabled() && !(m_retryTimer.isActive() && m_timesNotification)
        && m_config->m_notificationTimeout) {
        if (m_retryTimer.isActive()) {
            m_retries = 0;
            m_retryTimer.stop();
        }
        m_timesNotification = 1;
        m_retryTimer.start(m_config->m_notificationTimeout, 1);
    }
}

void CHBLogFuncBase::stopNotificationTimer()
{
    if (m_timesNotification)
        m_retryTimer.stop();
}

int CHBLogFuncBase::setFunctionId(unsigned short functionId)
{
    int result = 0;
    unsigned short oldId = m_functionId;
    if (m_device) {
        m_functionId = functionId;
        result = m_device->renameFunction(oldId, this);
    }
    return result;
}

void CHBLogFuncBase::stopProcessingTimer()
{
    if (m_processingTimer.isActive())
        m_processingTimer.stop();
}

void CHBLogFuncBase::addHandler(CHBEventHandler *handler)
{
    CHBEventHandler *wanted = handler;
    if (m_handlers.indexOf(wanted) < 0) {
        CHBEventHandler *added = handler;
        m_handlers.append(added);
    }
}

void CHBLogFuncBase::removeHandler(CHBEventHandler *handler)
{
    CHBEventHandler *wanted = handler;
    if (m_handlers.indexOf(wanted) >= 0) {
        CHBEventHandler *removed = handler;
        m_handlers.remove(removed);
    }
}

void CHBLogFuncBase::notify(CHBLogFuncEvent *event)
{
    switch (event->m_type) {
    case EVENT_STATUS:
        resetRetries();
        resetBusyRetries();
        stopResponseTimer();
        break;
    case EVENT_ERROR:
        resetRetries();
        stopResponseTimer();
        onError();
        resetBusyRetries();
        stopProcessingTimer();
        break;
    case EVENT_PROCESSING:
        resetBusyRetries();
        onError();
        stopProcessingTimer();
        break;
    case EVENT_RESULT:
        resetBusyRetries();
        onHandleEvent(event->m_16);
        onHandleRemoved(event->m_16);
        break;
    case EVENT_SEND_FAILED:
        if (isEither(m_lastStatus, 2, 4) || m_lastStatus == 3 || m_lastStatus == 17) {
            if ((m_config->m_maxNotifications && m_timesNotification)
                || (m_config->m_maxRetries && !m_timesNotification)) {
                m_retryTimer.stop();
                m_retries = 0;
            }
            resetBusyRetries();
            onError();
            stopProcessingTimer();
        }
        break;
    }
    int i = m_handlers.m_count;
    while (--i != -1) {
        CHBLogFuncIndication *indication = CHBLogFuncIndication::create(*event);
        indication->m_receiver = m_handlers.at(i);
        indication->send();
    }
    CHBLogDevList *handlers = eventHandlers(mostConfiguration());
    for (int j = 0; j < handlers->m_count; j++) {
        CHBEventHandler *handler = handlers->at(j);
        if (handler)
            forwardEvent(handler, event, m_lastStatus);
    }
}

void CHBLogFuncBase::sendErrorByte(int opType, unsigned char code, unsigned char info)
{
    if (!isErrorPending()) {
        m_errorCode = code;
        m_errorInfo.clear();
        m_errorInfo.writeByte(info);
        m_errorReceived = 1;
        CHBLogFuncEvent event(opType);
        unsigned short address = device()->address();
        event.m_device = address;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        notify(&event);
    }
}

void CHBLogFuncBase::sendError(int opType, unsigned char code, CHBMessageStream info)
{
    if (!m_timesNotification)
        m_retries = 0;
    stopRetryTimer();
    if (!isErrorPending()) {
        m_errorCode = code;
        m_errorInfo = info;
        m_errorReceived = 1;
        CHBLogFuncEvent event(opType);
        unsigned short address = device()->address();
        event.m_device = address;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        notify(&event);
    }
}

void CHBLogFuncBase::readERRORMessage(CHBMessageStream *stream)
{
    stream->readByte(m_errorCode);
    m_errorInfo.clear();
    int size = stream->m_size - 1;
    if (size > 0) {
        char *data = new char[size];
        if (data) {
            int count = stream->read(data, size);
            if (count)
                m_errorInfo.write(data, count);
            delete[] data;
        }
    }
    stopProcessingTimer();
    unsigned timeout = 0;
    if (m_errorCode == 0x40) {
        m_busyRetryLimit = m_config->m_retries40;
        timeout = m_config->m_timeout40;
    } else if (m_errorCode == 0x41) {
        m_busyRetryLimit = m_config->m_retries41;
        timeout = m_config->m_timeout41;
    } else if (m_errorCode == 0x42) {
        m_busyRetryLimit = m_config->m_retries42;
        timeout = m_config->m_timeout42;
    } else if (m_errorCode == 7) {
        m_busyRetryLimit = m_config->m_retries7;
        timeout = m_config->m_timeout7;
    } else if (m_errorCode == 6) {
        m_busyRetryLimit = m_config->m_retries6;
        timeout = m_config->m_timeout6;
    }
    if (timeout && m_busyRetryLimit && m_busyRetries < m_busyRetryLimit) {
        m_busyTimer.start(timeout, 1);
    } else {
        m_errorReceived = 1;
        CHBLogFuncEvent event(EVENT_ERROR);
        unsigned short address = device()->address();
        event.m_device = address;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        notify(&event);
    }
}

int CHBLogFuncBase::sendMessage(CHBMessageStream *stream, int opType)
{
    int result = 0;
    CHBTrace trace(&traceSend);
    if (!m_device)
        return 0;
    unsigned char fblock = m_device->m_fblockId;
    unsigned char instance = m_device->m_instanceId;
    if (m_device->isConnected() && (stream->m_size <= 0x7fffu || m_messageRetries)) {
        unsigned short length = stream->m_size;
        MOSTHeader header(0, fblock, instance, m_functionId, opType, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, *stream, m_messageRetries, m_priority));
        event->post(currentThread(), queueAddress(m_device->m_queueId));
        result = 1;
    } else if (!m_device->isConnected()) {
        trace.warning(msgNotConnected, functionId());
    } else {
        trace.warning(msgTooLong, functionId());
    }
    return result;
}
