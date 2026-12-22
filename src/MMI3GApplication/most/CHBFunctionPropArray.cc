/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN20CHBFunctionPropArray22canCreateSTATUSMessageEv=0x08c724c4 _ZN20CHBFunctionPropArray11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x08c72660 _ZN20CHBFunctionPropArray14readSETMessageEP16CHBMessageStreami=0x08c72778 _ZN20CHBFunctionPropArray17readSETGETMessageEP16CHBMessageStreami=0x08c72c0c _ZN20CHBFunctionPropArray14readGETMessageEP16CHBMessageStreami=0x08c73094 _ZN20CHBFunctionPropArray14readINCMessageEP16CHBMessageStreami=0x08c733c4 _ZN20CHBFunctionPropArray14readDECMessageEP16CHBMessageStreami=0x08c73540 _ZN20CHBFunctionPropArray7setSizeEi=0x08c736dc _ZN20CHBFunctionPropArray14selectElementsEP16CHBParameterListP16CHBParameterMaski=0x08c73754 _ZN20CHBFunctionPropArray4sendEii=0x08c73800 _ZN20CHBFunctionPropArray16sendAutoStatusAtEiihh=0x08c739a4 */
#include "CHBFunctionPropArray.h"

extern const CHBTraceInfo traceWriteParams __asm__("d_09d0ac54");
extern const CHBTraceInfo traceSetSize __asm__("d_09d0ac60");
extern const CHBTraceInfo traceSendAutoStatus __asm__("d_09d0ac6c");
extern const CHBTraceInfo traceReadDec __asm__("d_09d0ac78");
extern const CHBTraceInfo traceReadInc __asm__("d_09d0ac84");
extern const CHBTraceInfo traceReadGet __asm__("d_09d0ac90");
extern const CHBTraceInfo traceReadSetGet __asm__("d_09d0ac9c");
extern const CHBTraceInfo traceReadSet __asm__("d_09d0aca8");
extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09d0acb4");
extern const CHBTraceInfo traceSend __asm__("d_09d0acc0");
extern const unsigned char opTypeGet __asm__("d_098058ec");
extern const char msgElementSet[] __asm__("s_098058f0");
extern const char msgEmptyStatus[] __asm__("s_09805918");
extern const char msgElementsSet[] __asm__("s_09805928");
extern const char msgGap[] __asm__("s_09805940");
extern const char msgWriteElementError[] __asm__("s_0980596c");
extern const char msgWriteError[] __asm__("s_09805984");
extern const char msgTooShort[] __asm__("s_098059a0");
extern const char msgReadArray[] __asm__("s_098059b4");
extern const char msgSetReadError[] __asm__("s_098059e4");
extern const char msgValidateError[] __asm__("s_09805a00");
extern const char msgReadElement[] __asm__("s_09805a1c");
extern const char msgSetGetReadError[] __asm__("s_09805a3c");
extern const char msgTooLong[] __asm__("s_09805a58");
extern const char msgAutoStatusForGetNotSent[] __asm__("s_09805a6c");
extern const char msgAutoStatusForGetSent[] __asm__("s_09805a88");
extern const char msgIncDecTooShort[] __asm__("s_09805aa4");
extern const char msgIncRead[] __asm__("s_09805ab8");
extern const char msgDecRead[] __asm__("s_09805ae8");
extern const char msgSizeSet[] __asm__("s_09805b18");
extern const char msgSendMessage[] __asm__("s_09805b34");
extern const char msgSendToNotified[] __asm__("s_09805b44");
extern const char msgInitialErrorSent[] __asm__("s_09805b60");
extern const char msgAutoStatusSent[] __asm__("s_09805b88");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

int CHBFunctionPropArray::canCreateSTATUSMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateStatus);
    if (supports(SUPPORTS_STATUS) && m_statusParams.count() > 0) {
        if (m_statusMask.count() == 1) {
            unsigned position = m_statusParams.indexOf(m_statusMask.first(&m_statusParams)) + 1;
            if (position <= 255) {
                if (m_size == 1 && m_emptySelected) {
                    m_posX = 0;
                    m_196 = 1;
                } else {
                    m_posX = position;
                }
                trace.info(msgElementSet, m_posX);
                result = 1;
            }
        } else if (m_statusMask.count() == 0) {
            if (m_size == 0) {
                result = 1;
                m_posX = 0;
                m_196 = 1;
                trace.info(msgEmptyStatus);
            }
        } else {
            int incomplete = 0;
            unsigned char count = 0;
            for (int i = 0; i < m_statusParams.count(); i++) {
                if (m_statusMask.isSet(i)) {
                    result = 0;
                    if (!incomplete) {
                        count++;
                        result = 1;
                    }
                } else {
                    incomplete = 1;
                }
            }
            if (result) {
                m_size = count;
                m_emptySelected = 0;
                m_posX = 0;
                m_196 = 1;
                trace.info(msgElementsSet);
            } else {
                trace.warning(msgGap);
            }
        }
    }
    return result;
}

void CHBFunctionPropArray::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    if (m_posX != 0) {
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        if (parameters->count() > 0) {
            if (!parameters->at(m_posX - 1)->writeToStream(stream))
                trace.error(msgWriteElementError);
        }
    } else {
        int i = 0;
        stream->write(&m_posX, 1);
        stream->write(&m_posY, 1);
        for (; i < parameters->count(); i++) {
            if (i < m_size) {
                if (!parameters->at(i)->writeToStream(stream))
                    trace.error(msgWriteError, i);
            }
        }
    }
}

void CHBFunctionPropArray::readSETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSet);
    if (supports(SUPPORTS_SET)) {
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        unsigned start = 0;
        unsigned end = 0;
        int valid = 1;
        if (stream->m_size < 2u) {
            trace.error(msgTooShort);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            for (i = 0; valid && i < m_setParams.count(); i++) {
                start = stream->m_size - bytesLeft(stream);
                valid = m_setParams.at(i)->validateStream(stream);
                end = stream->m_size - bytesLeft(stream);
            }
            if (valid) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
            }
            if (valid || m_setParams.at(i - 1)->m_error == PARAMETER_BAD_STREAM) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (i == m_setParams.count())
                    m_size = i;
                else
                    m_size = i - 1;
                trace.info(msgReadArray, m_size);
                for (i = 0; i < m_size; i++) {
                    if (!m_setParams.at(i)->readFromStream(stream, 0))
                        trace.error(msgSetReadError, i);
                }
                CHBFunctionEvent event(OPTYPE_SET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            } else {
                trace.warning(msgValidateError, i);
                CHBParameter *parameter = m_setGetParams.at(i - 1);
                sendParameterError(parameter->m_error, i + 2, OPTYPE_SET, receiver, stream, start, end);
            }
        } else if (posX <= m_maxSize) {
            trace.info(msgReadElement, posX);
            start = stream->m_size - bytesLeft(stream);
            if (m_setParams.at(posX - 1)->validateStream(stream)) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = 0;
                stream->read(&position, 2);
                if (m_setParams.at(posX - 1)->readFromStream(stream, 0)) {
                    CHBFunctionEvent event(OPTYPE_SET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                trace.warning(msgValidateError, posX - 1);
                end = stream->m_size - bytesLeft(stream);
                CHBParameter *parameter = m_setGetParams.at(posX - 1);
                sendParameterError(parameter->m_error, 3, OPTYPE_SET, receiver, stream, start, end);
            }
        } else {
            sendOpTypeError(ERROR_FUNCTION_SPECIFIC, OPTYPE_SET, receiver, stream);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SET, receiver, stream);
    }
}

void CHBFunctionPropArray::readSETGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSetGet);
    if (supports(SUPPORTS_SETGET)) {
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        unsigned start = 0;
        unsigned end = 0;
        int valid = 1;
        if (stream->m_size < 2u) {
            trace.error(msgTooShort);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            for (i = 0; valid && i < m_setGetParams.count(); i++) {
                start = stream->m_size - bytesLeft(stream);
                valid = m_setGetParams.at(i)->validateStream(stream);
                end = stream->m_size - bytesLeft(stream);
            }
            if (valid) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
            }
            if (valid || m_setGetParams.at(i - 1)->m_error == PARAMETER_BAD_STREAM) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (i == m_setGetParams.count())
                    m_size = i;
                else
                    m_size = i - 1;
                trace.info(msgReadArray, m_size);
                for (i = 0; i < m_size; i++) {
                    if (!m_setGetParams.at(i)->readFromStream(stream, 0))
                        trace.info(msgSetGetReadError, i);
                }
                CHBFunctionEvent event(OPTYPE_SETGET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = -1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            } else {
                trace.warning(msgValidateError, i);
                CHBParameter *parameter = m_setGetParams.at(i - 1);
                sendParameterError(parameter->m_error, i + 2, OPTYPE_SETGET, receiver, stream, start, end);
            }
        } else if (posX <= m_maxSize) {
            trace.info(msgReadElement, posX);
            start = stream->m_size - bytesLeft(stream);
            if (m_setGetParams.at(posX - 1)->validateStream(stream)) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = 0;
                stream->read(&position, 2);
                if (m_setGetParams.at(posX - 1)->readFromStream(stream, 0)) {
                    CHBFunctionEvent event(OPTYPE_SETGET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                trace.warning(msgValidateError, posX - 1);
                end = stream->m_size - bytesLeft(stream);
                CHBParameter *parameter = m_setGetParams.at(posX - 1);
                sendParameterError(parameter->m_error, 3, OPTYPE_SETGET, receiver, stream, start, end);
            }
        } else {
            sendOpTypeError(ERROR_FUNCTION_SPECIFIC, OPTYPE_SETGET, receiver, stream);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SETGET, receiver, stream);
    }
}

void CHBFunctionPropArray::readGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadGet);
    unsigned char posX = 0;
    unsigned char posY = 0;
    if (supports(SUPPORTS_GET)) {
        if (stream->m_size != 2) {
            trace.error(msgTooLong);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        stream->readBytes(&posX, 1);
        stream->readBytes(&posY, 1);
        if (m_autoStatus) {
            if (!sendAutoStatusAt(receiver, 1, posX, posY))
                trace.info(msgAutoStatusForGetNotSent);
            else
                trace.info(msgAutoStatusForGetSent);
        } else if (posX > m_maxSize) {
            if (m_repliesToSender) {
                CHBMessageStream info;
                unsigned char position = 1;
                info.writeByte(position);
                info.writeByte(posX);
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        } else if (posX > m_size) {
            if (m_repliesToSender) {
                CHBMessageStream info;
                unsigned char position = 1;
                info.writeByte(position);
                info.writeByte(posX);
                sendError(ERROR_PARAMETER_NOT_AVAILABLE, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        } else {
            CHBFunctionEvent event(OPTYPE_GET);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = posX - 1;
            event.m_12 = -1;
            event.m_receiver = receiver;
            notify(&event);
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_GET, receiver, stream);
    }
}

void CHBFunctionPropArray::readINCMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadInc);
    unsigned char posX = 0;
    unsigned char posY = 0;
    unsigned short position;
    if (supports(SUPPORTS_INC)) {
        if (stream->m_size < 2u) {
            trace.error(msgIncDecTooShort);
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_INC, receiver);
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_incParams.at(0);
        if (parameter && parameter->validateStream(stream)) {
            stream->m_position = 0;
            stream->read(&position, 2);
            if (parameter->readFromStream(stream, 0)) {
                trace.info(msgIncRead);
                CHBFunctionEvent event(OPTYPE_INC);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = posX - 1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            }
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_INC, receiver, stream);
    }
}

void CHBFunctionPropArray::readDECMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadDec);
    unsigned char posX = 0;
    unsigned char posY = 0;
    unsigned short position;
    if (supports(SUPPORTS_DEC)) {
        if (stream->m_size < 2u) {
            trace.error(msgIncDecTooShort);
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_DEC, receiver);
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_decParams.at(0);
        if (parameter && parameter->validateStream(stream)) {
            stream->m_position = 0;
            stream->read(&position, 2);
            if (parameter->readFromStream(stream, 0)) {
                trace.info(msgDecRead);
                CHBFunctionEvent event(OPTYPE_DEC);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = posX - 1;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            }
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_DEC, receiver, stream);
    }
}

void CHBFunctionPropArray::setSize(int size)
{
    CHBTrace trace(&traceSetSize);
    int valid = size <= m_maxSize && size >= 0;
    if (valid) {
        if (size != m_size)
            m_228 = 1;
        m_emptySelected = 1;
        m_size = size;
        trace.info(msgSizeSet);
    }
}

void CHBFunctionPropArray::selectElements(CHBParameterList *parameters, CHBParameterMask *mask, int element)
{
    if (element < 0) {
        int size = m_size;
        mask->clear();
        for (int i = 0; i < size; i++) {
            if (parameters->at(i)->isValidValue())
                mask->set(i);
        }
    } else if (element < m_maxSize) {
        mask->clear();
        if (parameters->at(element)->isValidValue())
            mask->set(element);
    }
}

int CHBFunctionPropArray::send(int opType, int element)
{
    int result = 0;
    CHBTrace trace(&traceSend);
    switch (opType) {
    case OPTYPE_STATUS:
        if (supports(SUPPORTS_STATUS)) {
            selectElements(&m_statusParams, &m_statusMask, element);
            if (canCreateSTATUSMessage()) {
                beforeStatus();
                CHBMessageStream stream;
                writeParams(&stream, &m_statusParams);
                int replyOnly = m_132;
                if (isReplyPending() || replyOnly) {
                    trace.info(msgSendMessage);
                    sendMessage(&stream, OPTYPE_STATUS);
                    m_replyPending = 0;
                }
                if (m_notifiable && (m_228 || !m_224) && !replyOnly) {
                    trace.info(msgSendToNotified);
                    notifyReceivers(&stream, OPTYPE_STATUS);
                }
                result = 1;
                statusSent();
                m_statusMask.clear();
            }
        }
        break;
    case OPTYPE_ERROR:
        if (supports(SUPPORTS_ERROR) && m_errorPending && m_replyPending) {
            sendError(m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            m_replyPending = 0;
            result = 1;
        }
        break;
    }
    return result;
}

int CHBFunctionPropArray::sendAutoStatusAt(const int receiver, int single, unsigned char posX, unsigned char posY)
{
    int result = 0;
    CHBTrace trace(&traceSendAutoStatus);
    if (isErrorPending() && !single) {
        trace.info(msgInitialErrorSent);
        sendError(m_pendingErrorCode, m_pendingErrorInfo, receiver);
        m_errorPending = 1;
        result = 1;
    } else if (m_196 && m_block) {
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        CHBMessageStream stream;
        int opType = OPTYPE_STATUS;
        if (posX > m_maxSize) {
            unsigned char info = ERROR_WRONG_PARAMETER;
            stream.write(&info, 1);
            info = 1;
            stream.write(&info, 1);
            stream.write(&posX, 1);
            opType = OPTYPE_ERROR;
        } else if (posX > m_size) {
            unsigned char info = ERROR_PARAMETER_NOT_AVAILABLE;
            stream.write(&info, 1);
            info = 1;
            stream.write(&info, 1);
            stream.write(&posX, 1);
            opType = OPTYPE_ERROR;
        } else {
            m_posX = posX;
            m_posY = posY;
            trace.info(msgAutoStatusSent, posX, posY);
            writeParams(&stream, &m_statusParams);
        }
        unsigned short length = stream.m_size;
        MOSTHeader header((unsigned short)receiver, fblock, instance, m_functionId, opType, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, m_priority, m_retries));
        event->post(currentThread(), queueAddress((unsigned)receiver >> 16));
        result = 1;
    } else if (single) {
        sendStoredError(16, receiver);
    }
    return result;
}
