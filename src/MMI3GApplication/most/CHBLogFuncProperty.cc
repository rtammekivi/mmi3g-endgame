/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN18CHBLogFuncProperty20sendAvailableMessageEv=0x08c5cf24 _ZN18CHBLogFuncProperty12processEventEP17CHBLogFuncMessage=0x08c5d284 */
#include "CHBLogFuncBase.h"

extern const CHBTraceInfo traceSend __asm__("d_09d0a8b8");
extern const char msgSetGet[] __asm__("s_09802574");
extern const char msgGet[] __asm__("s_09802590");
extern const char msgSet[] __asm__("s_098025a8");
extern const char msgDec[] __asm__("s_098025c0");
extern const char msgInc[] __asm__("s_098025d8");
extern const char msgNothingToSend[] __asm__("s_098025f0");

enum {
    NOTIFICATION_CLEAR = 3,
    NOTIFICATION_SET = 1
};

static inline int isEither(MessageStatus status, int first, int second)
{
    return status == first || status == second;
}

static inline int isNeither(MessageStatus status, int first, int second)
{
    return status != first && status != second;
}

int CHBLogFuncProperty::sendAvailableMessage()
{
    int result = 0;
    CHBTrace trace(&traceSend);
    if (canCreateSETGETMessage()) {
        trace.info(msgSetGet);
        CHBMessageStream stream;
        writeParams(&stream, &m_setGetParams);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_SETGET;
        result = sendMessage(&stream, OPTYPE_SETGET);
        startResponseTimer();
        m_setMask.clear();
        m_getMask.clear();
        startRetryTimer();
    } else if (canCreateGETMessage()) {
        trace.info(msgGet);
        CHBMessageStream stream;
        writeParams(&stream, &m_getParams);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_GET;
        result = sendMessage(&stream, OPTYPE_GET);
        startResponseTimer();
        startRetryTimer();
        m_getMask.clear();
    } else if (canCreateSETMessage()) {
        trace.info(msgSet);
        CHBMessageStream stream;
        writeParams(&stream, &m_setParams);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_SET;
        result = sendMessage(&stream, OPTYPE_SET);
        m_setMask.clear();
    } else if (canCreateDECMessage()) {
        trace.info(msgDec);
        CHBMessageStream stream;
        writeParams(&stream, &m_decParams);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_DEC;
        result = sendMessage(&stream, OPTYPE_DEC);
        startResponseTimer();
        m_decMask.clear();
    } else if (canCreateINCMessage()) {
        trace.info(msgInc);
        CHBMessageStream stream;
        writeParams(&stream, &m_incParams);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_INC;
        result = sendMessage(&stream, OPTYPE_INC);
        startResponseTimer();
        m_incMask.clear();
    }
    if (!result)
        trace.warning(msgNothingToSend, functionId());
    return result;
}

int CHBLogFuncProperty::processEvent(CHBLogFuncMessage *message)
{
    int result = 0;
    MessageStatus status = message->m_status;
    m_180 = message->m_36;
    m_lastStatus = status;
    if (isEither(status, 1, 18) || isEither(status, 19, 2) || isEither(status, 4, 3) || isEither(status, 17, 16)
        || isEither(status, 33, 34) || isEither(status, 35, 36) || isEither(status, 39, 40) || status == 41) {
        if (isEither(status, 2, 4) && m_config->m_busyTimeout && m_config->m_maxBusyRetries
            && m_busyRetries < m_config->m_maxBusyRetries) {
            m_busyRetryLimit = m_config->m_maxBusyRetries;
            m_busyTimer.start(m_config->m_busyTimeout, 1);
            return 1;
        }
        CHBLogFuncEvent event(20);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_16 = 0;
        notify(&event);
        if (isNeither(status, 18, 1) && isNeither(status, 16, 33) && isNeither(status, 36, 35) && isNeither(status, 40, 41))
            sendError(OPTYPE_ERRORACK, 240, CHBMessageStream());
        return 1;
    }
    unsigned char opType = message->m_opType;
    switch (opType) {
    case OPTYPE_STATUS:
        readSTATUSMessage(&message->m_stream);
        result = 1;
        break;
    case OPTYPE_ERROR:
        readERRORMessage(&message->m_stream);
        result = 1;
        break;
    default:
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, opType);
        break;
    }
    return result;
}

int CHBLogFuncProperty::clearNotification()
{
    int result = 0;
    if (m_notifiable && m_device && m_device->isConnected()) {
        CHBMessageStream stream;
        unsigned char control = NOTIFICATION_CLEAR;
        unsigned char value = 0;
        stream.write(&control, 1);
        value = 0;
        stream.write(&value, 1);
        value = 0;
        stream.write(&value, 1);
        value = m_functionId >> 8;
        stream.write(&value, 1);
        value = m_functionId;
        stream.write(&value, 1);
        unsigned char fblock = m_device->m_fblockId;
        unsigned char instance = m_device->m_instanceId;
        unsigned short length = stream.m_size;
        if (stream.m_size <= 0x7fffu) {
            MOSTHeader header(0, fblock, instance, 1, 0, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
            event->post(currentThread(), queueAddress(m_device->m_queueId));
            m_confirmed = 0;
            stopNotificationTimer();
            result = 1;
        }
    }
    return result;
}

int CHBLogFuncProperty::setNotification()
{
    int result = 0;
    if (m_notifiable && m_device && m_device->isConnected()) {
        CHBMessageStream stream;
        unsigned char control = NOTIFICATION_SET;
        unsigned char value = 0;
        stream.write(&control, 1);
        value = 0;
        stream.write(&value, 1);
        value = 0;
        stream.write(&value, 1);
        value = m_functionId >> 8;
        stream.write(&value, 1);
        value = m_functionId;
        stream.write(&value, 1);
        unsigned char fblock = m_device->m_fblockId;
        unsigned char instance = m_device->m_instanceId;
        unsigned short length = stream.m_size;
        if (stream.m_size <= 0x7fffu) {
            MOSTHeader header(0, fblock, instance, 1, 0, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
            event->post(currentThread(), queueAddress(m_device->m_queueId));
        }
        startNotificationTimer();
        result = 1;
    }
    return result;
}
