/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN28CHBFunctionPropArrayOfRecord22canCreateSTATUSMessageEv=0x080a82e4 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN28CHBFunctionPropArrayOfRecord16sendAutoStatusAtEiihh=0x080ab2b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN28CHBFunctionPropArrayOfRecord11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x080a8618 _ZN28CHBFunctionPropArrayOfRecordC1Ev=0x080a8040 _ZTV28CHBFunctionPropArrayOfRecord=0x093da2cc _ZN19CHBFunctionPropertyC2Ev=0x080a0594 _ZN16CHBParameterListC1Ev=0x0809e100 */
#include "CHBFunctionPropArrayOfRecord.h"

extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09a6bbd8");
extern const char msgSizeZero[] __asm__("s_093da350");
extern const char msgOneElement[] __asm__("s_093da384");
extern const char msgOnlyRecord[] __asm__("s_093da3b4");
extern const char msgOneRecord[] __asm__("s_093da3f4");
extern const char msgOneColumn[] __asm__("s_093da418");
extern const char msgCompleteArray[] __asm__("s_093da43c");
extern const CHBTraceInfo traceWriteParams __asm__("d_09a6bb84");
extern const char msgWriteError[] __asm__("s_093da464");
extern const CHBTraceInfo traceSend __asm__("d_09a6bbe4");
extern const CHBTraceInfo traceSendAutoStatus __asm__("d_09a6bb90");
extern const char msgStatusAvailable[] __asm__("s_093da7c8");
extern const char msgInitialErrorSent[] __asm__("s_093da7ec");
extern const char msgAutoStatusSent[] __asm__("s_093da814");
extern const CHBTraceInfo traceReadDec __asm__("d_09a6bb9c");
extern const CHBTraceInfo traceReadInc __asm__("d_09a6bba8");
extern const CHBTraceInfo traceReadGet __asm__("d_09a6bbb4");
extern const unsigned char opTypeGet __asm__("d_093da34c");
extern const char msgInvalidLength[] __asm__("s_093da480");
extern const char msgAutoStatusForGetNotSent[] __asm__("s_093da49c");
extern const char msgAutoStatusForGetSent[] __asm__("s_093da4c0");
extern const char msgTooShort[] __asm__("s_093da4dc");
extern const char msgIncRead[] __asm__("s_093da4f0");
extern const char msgDecRead[] __asm__("s_093da520");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

CHBFunctionPropArrayOfRecord::CHBFunctionPropArrayOfRecord() : m_maxSize(0), m_recordSize(1), m_234(0), m_posX(0), m_posY(0), m_size(0), m_sizeSet(0)
{
}

unsigned char CHBFunctionPropArrayOfRecord::positionX(int index)
{
    unsigned char position = 0;
    int record = m_maxSize;
    while (index < record * m_recordSize)
        record--;
    if (record > 0 && record < 255)
        position = record;
    return position + 1;
}

unsigned char CHBFunctionPropArrayOfRecord::positionY(int index)
{
    int next = 0;
    while (next <= index)
        next += m_recordSize;
    return index - (next - m_recordSize);
}

int CHBFunctionPropArrayOfRecord::firstOfRecord(int index)
{
    int next = 0;
    while (next <= index)
        next += m_recordSize;
    return next - m_recordSize;
}

int CHBFunctionPropArrayOfRecord::isSelected(CHBParameterMask *mask, CHBParameterList *parameters, int first)
{
    int selected = 0;
    for (int i = first; i < first + m_recordSize; i++) {
        if (mask->isSet(i))
            selected = 1;
        else
            selected = 0;
    }
    return selected;
}

void CHBFunctionPropArrayOfRecord::setSize(int size)
{
    if ((size <= m_maxSize) & (size >= 0)) {
        resize(size);
        if (m_size != size)
            m_228 = 1;
        m_size = size;
        m_sizeSet = 1;
    }
}

int CHBFunctionPropArrayOfRecord::areRequested(int count, CHBParameterList *parameters)
{
    int result = 1;
    if (count <= parameters->count()) {
        for (int i = 0; i < count; i++) {
            if (!parameters->at(i)->isRequested())
                result = 0;
        }
    }
    return result;
}

void CHBFunctionPropArrayOfRecord::selectRecord(CHBParameterList *parameters, CHBParameterMask *mask, int record, int column)
{
    if (column < 0) {
        for (int i = record * m_recordSize; i < record * m_recordSize + m_recordSize; i++) {
            if (parameters->at(i)->isValidValue())
                mask->set(i);
        }
    } else if (column < m_recordSize) {
        if (parameters->at(column + m_recordSize * record)->isValidValue())
            mask->set(column + m_recordSize * record);
    }
}

void CHBFunctionPropArrayOfRecord::selectRecords(CHBParameterList *parameters, CHBParameterMask *mask, int record, int column)
{
    if (record < 0) {
        int count = m_size;
        mask->clear();
        for (int i = 0; i < count; i++)
            selectRecord(parameters, mask, i, column);
    } else if (record < m_234) {
        mask->clear();
        selectRecord(parameters, mask, record, column);
    }
}

void CHBFunctionPropArrayOfRecord::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    stream->write(&m_posX, 1);
    stream->write(&m_posY, 1);
    if (parameters->count() > 0) {
        if (m_posX == 0) {
            if (m_posY == 0) {
                for (int i = 0; i < parameters->count(); i++) {
                    if (i < m_size) {
                        for (int j = 0; j < m_recordSize; j++) {
                            if (!parameters->at(m_recordSize * i + j)->writeToStream(stream))
                                trace.error(msgWriteError, m_recordSize * i + j);
                        }
                    }
                }
            } else {
                for (int i = 0; i < parameters->count(); i++) {
                    if (i < m_size) {
                        if (!parameters->at(m_recordSize * i + m_posY - 1)->writeToStream(stream))
                            trace.error(msgWriteError, m_recordSize * i + m_posY - 1);
                    }
                }
            }
        } else if (m_posY == 0) {
            for (int i = 0; i < m_recordSize; i++) {
                if (!parameters->at(m_recordSize * (m_posX - 1) + i)->writeToStream(stream))
                    trace.error(msgWriteError, m_recordSize * (m_posX - 1) + i);
            }
        } else {
            if (parameters->count() > m_recordSize * (m_posX - 1) + m_posY - 1) {
                if (!parameters->at(m_recordSize * (m_posX - 1) + m_posY - 1)->writeToStream(stream))
                    trace.error(msgWriteError, m_recordSize * (m_posX - 1) + m_posY - 1);
            }
        }
    }
}

int CHBFunctionPropArrayOfRecord::send(int opType, int record, int column)
{
    int result = 0;
    CHBTrace trace(&traceSend);
    switch (opType) {
    case OPTYPE_STATUS:
        if (supports(SUPPORTS_STATUS)) {
            selectRecords(&m_statusParams, &m_statusMask, record, column);
            if (canCreateSTATUSMessage()) {
                beforeStatus();
                trace.info(msgStatusAvailable);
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

int CHBFunctionPropArrayOfRecord::sendAutoStatusAt(int receiver, int single, unsigned char posX, unsigned char posY)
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
        } else if (posY > m_recordSize) {
            unsigned char info = ERROR_WRONG_PARAMETER;
            stream.write(&info, 1);
            info = 2;
            stream.write(&info, 1);
            stream.write(&posY, 1);
            opType = OPTYPE_ERROR;
        } else {
            m_posX = posX;
            m_posY = posY;
            trace.info(msgAutoStatusSent, posX, posY);
            writeParams(&stream, &m_statusParams);
        }
        unsigned short length = stream.m_size;
        MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, m_functionId, opType, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, m_priority, m_retries));
        event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
        result = 1;
    } else if (single) {
        sendStoredError(16, receiver);
    }
    return result;
}

void CHBFunctionPropArrayOfRecord::readGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadGet);
    unsigned char posX = 0;
    unsigned char posY = 0;
    if (supports(SUPPORTS_GET)) {
        if (stream->m_size != 2) {
            trace.error(msgInvalidLength);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
            return;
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
        } else if (posY > m_recordSize) {
            if (m_repliesToSender) {
                CHBMessageStream info;
                unsigned char position = 2;
                info.writeByte(position);
                info.writeByte(posY);
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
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
            event.m_12 = posY - 1;
            event.m_receiver = receiver;
            notify(&event);
        }
    } else if (m_repliesToSender) {
        CHBMessageStream info;
        info.writeByte(opTypeGet);
        sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
    } else {
        storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
        sendStoredError(OPTYPE_ERROR, receiver);
    }
}

void CHBFunctionPropArrayOfRecord::readINCMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadInc);
    unsigned char posX = 0;
    unsigned char posY = 0;
    unsigned short position;
    if (supports(SUPPORTS_INC)) {
        if (stream->m_size < 2u) {
            trace.error(msgTooShort);
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_INC, receiver);
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_296.at(0);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (parameter) {
            if (parameter->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgIncRead);
                    CHBFunctionEvent event(OPTYPE_INC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = posY - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                sendParameterError(parameter->m_error, 3, OPTYPE_INC, receiver, stream, start, stream->m_size - bytesLeft(stream));
            }
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_INC, receiver, stream);
    }
}

void CHBFunctionPropArrayOfRecord::readDECMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadDec);
    unsigned char posX = 0;
    unsigned char posY = 0;
    unsigned short position;
    if (supports(SUPPORTS_DEC)) {
        if (stream->m_size < 2u) {
            trace.error(msgTooShort);
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_DEC, receiver);
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_316.at(0);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (parameter) {
            if (parameter->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&position, 2);
                if (parameter->readFromStream(stream, 0)) {
                    trace.info(msgDecRead);
                    CHBFunctionEvent event(OPTYPE_DEC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = posY - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                }
            } else {
                sendParameterError(parameter->m_error, 3, OPTYPE_DEC, receiver, stream, start, stream->m_size - bytesLeft(stream));
            }
        }
    } else {
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_DEC, receiver, stream);
    }
}

int CHBFunctionPropArrayOfRecord::canCreateSTATUSMessage()
{
    CHBTrace trace(&traceCanCreateStatus);
    int result = 0;
    if (supports(SUPPORTS_STATUS)) {
        if (m_statusMask.count() == 0) {
            if (m_size == 0) {
                result = 1;
                m_posX = 0;
                m_posY = 0;
                m_196 = 1;
                trace.info(msgSizeZero);
            }
        } else if (m_statusMask.count() == 1 && m_recordSize != 1) {
            result = 1;
            m_posX = positionX(m_statusParams.indexOf(m_statusMask.first(&m_statusParams)));
            m_posY = positionY(m_statusParams.indexOf(m_statusMask.first(&m_statusParams))) + 1;
            trace.info(msgOneElement, m_posX, m_posY);
        } else {
            unsigned char count;
            int isInterrupted;
            int i;
            if (m_statusMask.count() == m_recordSize) {
                int first = firstOfRecord(m_statusParams.indexOf(m_statusMask.first(&m_statusParams)));
                result = isSelected(&m_statusMask, &m_statusParams, first);
                if (m_size == 1 && m_sizeSet) {
                    m_posX = 0;
                    m_posY = 0;
                    m_196 = 1;
                    trace.info(msgOnlyRecord);
                } else {
                    m_posX = positionX(first);
                    m_posY = 0;
                    trace.info(msgOneRecord, m_posX);
                }
            }
            if (!result) {
                count = 0;
                isInterrupted = 0;
                unsigned char column = positionY(m_statusParams.indexOf(m_statusMask.first(&m_statusParams)));
                for (i = column; i < m_234 * m_recordSize; i += m_recordSize) {
                    if (m_statusMask.isSet(i)) {
                        if (isInterrupted) {
                            result = 0;
                        } else {
                            result = 1;
                            count++;
                        }
                    } else {
                        isInterrupted = 1;
                    }
                }
                if (result) {
                    if (m_recordSize != 1) {
                        m_size = count;
                        m_posX = 0;
                        m_posY = column + 1;
                        trace.info(msgOneColumn, m_posY);
                        if (count != m_statusMask.count())
                            result = 0;
                    } else {
                        result = 0;
                    }
                }
            }
            if (!result) {
                count = 0;
                isInterrupted = 0;
                for (i = 0; i < m_234 * m_recordSize; i += m_recordSize) {
                    if (isSelected(&m_statusMask, &m_statusParams, i)) {
                        if (isInterrupted) {
                            result = 0;
                        } else {
                            result = 1;
                            count++;
                        }
                    } else {
                        isInterrupted = 1;
                    }
                }
                if (result) {
                    m_size = count;
                    m_sizeSet = 0;
                    m_posX = 0;
                    m_posY = 0;
                    m_196 = 1;
                    trace.info(msgCompleteArray);
                }
            }
        }
    }
    return result;
}
