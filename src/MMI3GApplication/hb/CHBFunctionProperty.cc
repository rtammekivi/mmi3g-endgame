/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN19CHBFunctionProperty4vf30Ev=0x080a0cf4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CHBFunctionProperty22canCreateSTATUSMessageEv=0x0809ed08 */
#include "CHBFunctionPropSingle.h"


extern const CHBTraceInfo traceSend __asm__("d_09a6bae8");
extern const char fileFunctionProperty[] __asm__("s_093d92d4");
extern const char msgStatusCanBeSent[] __asm__("s_093d9348");
extern const char msgNothingToSend[] __asm__("s_093d935c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned short hbFunctionId(const CHBFunctionBase *function) __asm__("FUN_0808e864");

static inline int sizeOf(const CHBParameterMask &mask)
{
    return mask.m_size;
}

extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09a6baac");
extern const CHBTraceInfo traceAddNotificationListener __asm__("d_09a6badc");
extern const char msgAllParametersSet[] __asm__("s_093d8e0c");
extern const char msgListenerAdded[] __asm__("s_093d92ec");
extern const char msgAutoStatusFailed[] __asm__("s_093d932c");

int areValidParameters(void *, CHBParameterList *parameters) __asm__("FUN_0809eb30");
int areValidParameters(void *, CHBParameterList *parameters)
{
    int result = 1;
    for (int i = 0; i < parameters->count(); i++) {
        if (!parameters->at(i)->isValidValue())
            result = 0;
    }
    return result;
}

int CHBFunctionProperty::canCreateSTATUSMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateStatus);
    int set = 0;
    if (supports(SUPPORTS_STATUS) && m_statusParams.count() > 0) {
        for (int i = 0; i < m_statusParams.count(); i++) {
            CHBParameterList *parameters = &m_statusParams;
            if (m_statusMask.contains(parameters->at(i), parameters))
                set++;
        }
        if (set == m_statusParams.count()) {
            trace.info(msgAllParametersSet);
            m_196 = 1;
            result = 1;
        }
    }
    return result;
}

int CHBFunctionProperty::checkStatusValid()
{
    int result = 1;
    for (int i = 0; i < m_statusParams.count(); i++) {
        if (!m_statusParams.at(i)->isValid()) {
            result = 0;
            goto done;
        }
    }
    m_196 = 1;
done:
    return result;
}

void CHBFunctionProperty::statusSent()
{
    for (int i = 0; i < sizeOf(m_statusMask); i++) {
        if (m_statusMask.isSet(i))
            m_statusParams.at(i)->setChanged(0);
    }
    m_228 = 0;
}

void CHBFunctionProperty::beforeStatus()
{
    for (int i = 0; i < sizeOf(m_statusMask); i++) {
        if (m_statusMask.isSet(i) && m_statusParams.at(i)->isChanged()) {
            m_228 = 1;
            break;
        }
    }
}

int CHBFunctionProperty::hasNotificationListener(unsigned short address)
{
    int result = 0;
    for (int i = 0; i < m_listeners.count(); i++) {
        if (address == static_cast<unsigned short>(m_listeners.first(i))) {
            result = 1;
            break;
        }
    }
    return result;
}

void CHBFunctionProperty::removeNotificationListeners()
{
    for (int i = m_listeners.count() - 1; i >= 0; i--) {
        int listener = m_listeners.at(i);
        if (static_cast<unsigned short>(listener))
            m_listeners.remove(listener);
    }
}

void CHBFunctionProperty::addNotificationListener(int listener)
{
    CHBTrace trace(&traceAddNotificationListener);
    if (m_listeners.indexOf(listener) == -1)
        m_listeners.append(listener);
    trace.info(msgListenerAdded);
    if (!sendAutoStatus(listener, 0))
        trace.info(msgAutoStatusFailed);
}

extern const CHBTraceInfo traceSendAutoStatus __asm__("d_09a6bac4");
extern const CHBTraceInfo traceReadNotification __asm__("d_09a6bad0");
extern const char msgInitialErrorSent[] __asm__("s_093d939c");
extern const char msgAutoStatusSent[] __asm__("s_093d93c4");
extern const char msgWriteError[] __asm__("s_093d93d8");
extern const char msgReadingAutoStatus[] __asm__("s_093d93f0");
extern const char msgNoAutoStatus[] __asm__("s_093d9450");
extern const char msgReadingNotification[] __asm__("s_093d947c");
extern const char msgNotificationCleared[] __asm__("s_093d94f8");
extern const char msgNotNotifiable[] __asm__("s_093d9514");

static inline int isEither(MessageStatus status, int first, int second)
{
    return status == first || status == second;
}

static inline int isNeither(MessageStatus status, int first, int second)
{
    return status != first && status != second;
}

void CHBFunctionProperty::notifyReceivers(CHBMessageStream *stream, int opType)
{
    if (!m_block) {
        hbAssertFailed(511, fileFunctionProperty);
        return;
    }
    int fblock = m_block->m_fblockId;
    int instance = m_block->m_instanceId;
    if (static_cast<unsigned>(stream->m_size) <= 0x7fff || m_priority) {
        unsigned short length = stream->m_size;
        for (int i = 0; i < m_listeners.count(); i++) {
            MOSTHeader header(static_cast<unsigned short>(m_listeners.at(i)), fblock, instance, m_functionId, opType, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, *stream, m_priority, m_retries));
            event->post(currentThread(), CHBQueueAddress(static_cast<unsigned>(m_listeners.at(i)) >> 16, 0));
        }
    }
}

int CHBFunctionProperty::vf30()
{
    int result = 0;
    CHBTrace trace(&traceSend);
    if (canCreateSTATUSMessage()) {
        trace.info(msgStatusCanBeSent);
        beforeStatus();
        CHBMessageStream stream;
        writeParams(&stream, &m_statusParams);
        int replyOnly = m_132;
        if (isReplyPending() || replyOnly) {
            sendMessage(&stream, OPTYPE_STATUS);
            m_replyPending = 0;
        }
        if (m_notifiable && (m_228 || !m_224) && !replyOnly)
            notifyReceivers(&stream, OPTYPE_STATUS);
        result = 1;
        statusSent();
        m_statusMask.clear();
    } else if (m_errorPending) {
        if (m_replyPending) {
            sendError(m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            m_replyPending = 0;
        }
        result = 1;
    } else {
        trace.warning(msgNothingToSend, hbFunctionId(this));
    }
    return result;
}

int CHBFunctionProperty::sendAutoStatus(int receiver, int single)
{
    int result = 0;
    CHBTrace trace(&traceSendAutoStatus);
    if (!m_block) {
        hbAssertFailed(454, fileFunctionProperty);
    } else if (isErrorPending() && !single) {
        trace.info(msgInitialErrorSent);
        sendError(m_pendingErrorCode, m_pendingErrorInfo, receiver);
        m_errorPending = 1;
        result = 1;
    } else if (m_196) {
        trace.info(msgAutoStatusSent);
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        CHBMessageStream stream;
        for (int i = 0; i < m_statusParams.count(); i++) {
            if (!m_statusParams.at(i)->writeToStream(&stream))
                trace.error(msgWriteError, i);
        }
        unsigned short length = stream.m_size;
        MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, m_functionId, OPTYPE_STATUS, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, m_priority, m_retries));
        event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
        result = 1;
    } else if (single) {
        sendStoredError(16, receiver);
    }
    return result;
}

void CHBFunctionProperty::sendMethodError(unsigned char opType, CHBMessageStream *stream, int receiver)
{
    if (!m_block) {
        hbAssertFailed(642, fileFunctionProperty);
        return;
    }
    int fblock = m_block->m_fblockId;
    int instance = m_block->m_instanceId;
    CHBMessageStream info;
    unsigned char value = 0;
    stream->readByte(value);
    info.writeByte(value);
    stream->readByte(value);
    info.writeByte(value);
    value = ERROR_OPTYPE_NOT_AVAILABLE;
    info.writeByte(value);
    info.writeByte(opType);
    unsigned short length = info.m_size;
    MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, m_functionId, 9, length);
    CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, info, 0, 255));
    event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
}

int CHBFunctionProperty::sendNotificationReply(int receiver)
{
    int result = 0;
    if (m_notifiable)
        result = 1;
    CHBMessageStream stream;
    unsigned char high = m_functionId >> 8;
    unsigned char low = m_functionId;
    stream.write(&high, 1);
    stream.write(&low, 1);
    for (int i = 0; i < m_listeners.count(); i++) {
        unsigned short device = m_listeners.at(i);
        if (device) {
            unsigned char deviceHigh = device >> 8;
            unsigned char deviceLow = device;
            stream.write(&deviceHigh, 1);
            stream.write(&deviceLow, 1);
        }
    }
    if (!m_block) {
        hbAssertFailed(394, fileFunctionProperty);
    } else {
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        unsigned short length = stream.m_size;
        MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, 1, OPTYPE_STATUS, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
        event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
    }
    return result;
}

int CHBFunctionProperty::readNotification(unsigned char control, int receiver)
{
    CHBTrace trace(&traceReadNotification);
    int result = 0;
    if (m_notifiable) {
        result = 1;
        if (control == 0 || control == 1) {
            if (m_autoStatus) {
                trace.info(msgReadingAutoStatus, m_functionId);
                if (m_listeners.indexOf(receiver) == -1)
                    m_listeners.append(receiver);
                if (!sendAutoStatus(receiver, 0))
                    trace.info(msgNoAutoStatus, m_functionId);
                if (m_204) {
                    CHBFunctionEvent event(17);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                trace.info(msgReadingNotification, m_functionId);
                CHBFunctionEvent event(17);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            }
        } else if (control == 2 || control == 3) {
            if (m_autoStatus) {
                trace.info(msgNotificationCleared);
                int index = m_listeners.indexOf(receiver);
                if (index != -1)
                    m_listeners.remove(index, index);
                if (m_204) {
                    CHBFunctionEvent event(18);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                CHBFunctionEvent event(18);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            }
        }
    } else {
        trace.warning(msgNotNotifiable, m_functionId);
        if (!m_block) {
            hbAssertFailed(329, fileFunctionProperty);
        } else {
            int fblock = m_block->m_fblockId;
            int instance = m_block->m_instanceId;
            unsigned char code = ERROR_WRONG_PARAMETER;
            unsigned char position = 0;
            CHBMessageStream stream;
            stream.write(&code, 1);
            stream.write(&position, 1);
            int target = receiver;
            unsigned short length = stream.m_size;
            MOSTHeader header(static_cast<unsigned short>(target), fblock, instance, 1, OPTYPE_ERROR, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
            event->post(currentThread(), queueAddress(static_cast<unsigned>(target) >> 16));
        }
    }
    return result;
}

inline void CHBFunctionProperty::reportStatus(MessageStatus status, const int &receiver)
{
    CHBFunctionEvent event(23);
    unsigned short device = block()->address();
    int target = receiver;
    event.m_device = device;
    event.m_functionId = m_functionId;
    event.m_8 = -1;
    event.m_12 = -1;
    event.m_receiver = target;
    event.m_requestId = 0;
    notifyClients(&event);
    if (isNeither(status, 18, 1) && isNeither(status, 16, 33) && isNeither(status, 35, 36)
        && isNeither(status, 40, 41)) {
        m_errorCode = 0xf0;
        sendStoredError(OPTYPE_ERROR, target);
    }
}

int CHBFunctionProperty::vf0c(CHBLogFuncMessage *message, int receiver)
{
    int result = 0;
    m_136 = block()->m_state;
    MessageStatus status = message->m_status;
    m_100[1] = message->m_36;
    m_100[0] = status;
    if (isEither(status, 1, 18) || isEither(status, 19, 2) || isEither(status, 4, 3) || isEither(status, 17, 16)
        || isEither(status, 33, 34) || isEither(status, 35, 36) || isEither(status, 39, 40) || status == 41) {
        if (status == MESSAGE_STATUS_3)
            m_listeners.remove(receiver);
        reportStatus(status, receiver);
        return 1;
    }
    unsigned char opType = message->m_opType;
    switch (opType) {
    case OPTYPE_SET:
        readSETMessage(&message->m_stream, receiver);
        result = 1;
        break;
    case OPTYPE_GET:
        readGETMessage(&message->m_stream, receiver);
        result = 1;
        break;
    case OPTYPE_SETGET:
        readSETGETMessage(&message->m_stream, receiver);
        result = 1;
        break;
    case OPTYPE_INC:
        readINCMessage(&message->m_stream, receiver);
        result = 1;
        break;
    case OPTYPE_DEC:
        readDECMessage(&message->m_stream, receiver);
        result = 1;
        break;
    case 6:
    case 7:
    case 8:
        sendMethodError(opType, &message->m_stream, receiver);
        break;
    default:
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, opType, receiver);
        break;
    }
    return result;
}
