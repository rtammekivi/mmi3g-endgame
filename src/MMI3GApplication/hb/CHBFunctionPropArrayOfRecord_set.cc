/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN28CHBFunctionPropArrayOfRecord17readSETGETMessageEP16CHBMessageStreami=0x080a9120 _ZN28CHBFunctionPropArrayOfRecord14readSETMessageEP16CHBMessageStreami=0x080aa05c __sdivsi3_i4=0x08048e3c */
#include "CHBFunctionPropArrayOfRecord.h"

extern const CHBTraceInfo traceReadSetGet __asm__("d_09a6bbc0");
extern const CHBTraceInfo traceReadSet __asm__("d_09a6bbcc");
extern const unsigned char opTypeGet __asm__("d_093da34c");
extern const unsigned char opTypeSetGet __asm__("d_093da34d");
extern const unsigned char opTypeSet __asm__("d_093da34e");
extern const char msgInvalidLength[] __asm__("s_093da480");
extern const char msgReadError[] __asm__("s_093da550");
extern const char msgSetGetArrayRead[] __asm__("s_093da56c");
extern const char msgValidateError[] __asm__("s_093da5bc");
extern const char msgSetGetColumnReadError[] __asm__("s_093da5d8");
extern const char msgSetGetColumnRead[] __asm__("s_093da5f4");
extern const char msgSetGetRecordRead[] __asm__("s_093da634");
extern const char msgElementRead[] __asm__("s_093da66c");
extern const char msgElementError[] __asm__("s_093da6b0");
extern const char msgSetArrayRead[] __asm__("s_093da6d0");
extern const char msgSetColumnReadError[] __asm__("s_093da71c");
extern const char msgSetColumnRead[] __asm__("s_093da738");
extern const char msgSetRecordRead[] __asm__("s_093da778");
extern const char msgSetElementReadError[] __asm__("s_093da7b0");

CHBOutputStream &operator<<(CHBOutputStream &stream, const CHBMessageStream &value) __asm__("FUN_0807d92c");

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

static inline unsigned bytesRead(const CHBMessageStream *stream)
{
    return stream->m_size - bytesLeft(stream);
}

void CHBFunctionPropArrayOfRecord::readSETGETMessage(CHBMessageStream *stream, int receiver)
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
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            if (posY == 0) {
                int total = m_maxSize * m_recordSize;
                start = end = i = 0;
                while (i < total) {
                    resize(i / m_recordSize + 1);
                    start = bytesRead(stream);
                    valid = m_256.at(i)->validateStream(stream);
                    end = bytesRead(stream);
                    i++;
                    if (!valid)
                        break;
                }
                if (valid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                }
                if (valid || (m_256.at(i - 1)->m_error == PARAMETER_BAD_STREAM && positionY(i - 1) == 0)) {
                    if (i == m_256.count()) {
                        m_size = i / m_recordSize;
                        m_sizeSet = 0;
                    } else {
                        m_size = (i - 1) / m_recordSize;
                        m_sizeSet = 0;
                    }
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = 0; i < m_size * m_recordSize; i++) {
                        if (!m_256.at(i)->readFromStream(stream, 0))
                            trace.error(msgReadError, i);
                    }
                    trace.info(msgSetGetArrayRead, m_size);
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
                    if (m_repliesToSender) {
                        int error = m_256.at(i - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = i + 2 > 255 ? 0 : i + 2;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            } else {
                int total = m_maxSize * m_recordSize;
                int count = 0;
                for (i = posY - 1; i < total;) {
                    resize(i / m_recordSize + 1);
                    start = bytesRead(stream);
                    valid = m_256.at(i)->validateStream(stream);
                    end = bytesRead(stream);
                    count++;
                    i += m_recordSize;
                    if (!valid)
                        break;
                }
                if (valid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                }
                if (valid || m_256.at(i - m_recordSize)->m_error == PARAMETER_BAD_STREAM) {
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = posY - 1; i < m_256.count(); i += m_recordSize) {
                        if (!m_256.at(i)->readFromStream(stream, 0))
                            trace.error(msgSetGetColumnReadError, i);
                    }
                    trace.info(msgSetGetColumnRead);
                    CHBFunctionEvent event(OPTYPE_SETGET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = posY - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    if (m_repliesToSender) {
                        int error = m_256.at(i - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = count + 2 >= 255 ? 0 : count + 2;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            }
        } else if (posX <= m_maxSize) {
            resize(posX);
            if (posY == 0) {
                int count = 0;
                i = (posX - 1) * m_recordSize;
                while (valid && i < (posX - 1) * m_recordSize + m_recordSize) {
                    start = bytesRead(stream);
                    valid = m_256.at(i)->validateStream(stream);
                    end = bytesRead(stream);
                    i++;
                    count++;
                }
                if (valid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                    if (areRequested(posX - 1, &m_256)) {
                        m_size = posX;
                        m_sizeSet = 0;
                    }
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = (posX - 1) * m_recordSize; i < (posX - 1) * m_recordSize + m_recordSize; i++) {
                        if (!m_256.at(i)->readFromStream(stream, 0))
                            trace.warning(msgReadError, i);
                    }
                    trace.info(msgSetGetRecordRead, posX - 1);
                    CHBFunctionEvent event(OPTYPE_SETGET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    if (m_repliesToSender) {
                        int error = m_256.at(i - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = count + 2 >= 255 ? 0 : count + 2;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            } else {
                start = bytesRead(stream);
                if (m_256.at((posX - 1) * m_recordSize + posY - 1)->validateStream(stream)) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    if (!m_256.at((posX - 1) * m_recordSize + posY - 1)->readFromStream(stream, 0))
                        trace.warning(msgReadError, (posX - 1) * m_recordSize + posY - 1);
                    trace.info(msgElementRead, posX - 1, posY - 1);
                    CHBFunctionEvent event(OPTYPE_SETGET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = posY - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else {
                    trace.warning(msgElementError);
                    if (m_repliesToSender) {
                        int error = m_256.at((posX - 1) * m_recordSize + posY - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = 3;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            end = bytesRead(stream);
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            }
        } else {
            if (m_repliesToSender) {
                CHBMessageStream info;
                info.writeByte(opTypeSetGet);
                info << *stream;
                sendError(ERROR_FUNCTION_SPECIFIC, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        }
    } else {
        if (m_repliesToSender) {
            CHBMessageStream info;
            info.writeByte(opTypeSetGet);
            sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
        } else {
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    }
}

void CHBFunctionPropArrayOfRecord::readSETMessage(CHBMessageStream *stream, int receiver)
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
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            if (posY == 0) {
                int total = m_maxSize * m_recordSize;
                start = end = i = 0;
                while (i < total) {
                    resize(i / m_recordSize + 1);
                    start = bytesRead(stream);
                    valid = m_276.at(i)->validateStream(stream);
                    end = bytesRead(stream);
                    i++;
                    if (!valid)
                        break;
                }
                if (valid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                }
                if (valid || (m_276.at(i - 1)->m_error == PARAMETER_BAD_STREAM && positionY(i - 1) == 0)) {
                    if (i == m_276.count()) {
                        m_size = i / m_recordSize;
                        m_sizeSet = 0;
                    } else {
                        m_size = (i - 1) / m_recordSize;
                        m_sizeSet = 0;
                    }
                    trace.info(msgSetArrayRead, m_size);
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = 0; i < m_size * m_recordSize; i++) {
                        if (!m_276.at(i)->readFromStream(stream, 0))
                            trace.error(msgReadError, i);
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
                    if (m_repliesToSender) {
                        int error = m_276.at(i - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = i + 2 > 255 ? 0 : i + 2;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            } else {
                int count = 0;
                int total = m_maxSize * m_recordSize;
                for (i = posY - 1; i < total;) {
                    resize(i / m_recordSize + 1);
                    start = bytesRead(stream);
                    valid = m_276.at(i)->validateStream(stream);
                    end = bytesRead(stream);
                    count++;
                    i += m_recordSize;
                    if (!valid)
                        break;
                }
                if (valid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                }
                if (valid || m_276.at(i - m_recordSize)->m_error == PARAMETER_BAD_STREAM) {
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = posY - 1; i < m_276.count(); i += m_recordSize) {
                        if (!m_276.at(i)->readFromStream(stream, 0))
                            trace.error(msgSetColumnReadError, i);
                    }
                    trace.info(msgSetColumnRead);
                    CHBFunctionEvent event(OPTYPE_SET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = posY - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    if (m_repliesToSender) {
                        int error = m_276.at(i - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = count + 2 >= 255 ? 0 : count + 2;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            }
        } else if (posX <= m_maxSize) {
            resize(posX);
            if (posY == 0) {
                int count = 0;
                i = (posX - 1) * m_recordSize;
                while (valid && i < (posX - 1) * m_recordSize + m_recordSize) {
                    start = bytesRead(stream);
                    valid = m_276.at(i)->validateStream(stream);
                    end = bytesRead(stream);
                    i++;
                    count++;
                }
                if (valid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                    if (areRequested(posX - 1, &m_276)) {
                        m_size = posX;
                        m_sizeSet = 0;
                    }
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = (posX - 1) * m_recordSize; i < (posX - 1) * m_recordSize + m_recordSize; i++) {
                        if (!m_276.at(i)->readFromStream(stream, 0))
                            trace.error(msgReadError, i);
                    }
                    trace.info(msgSetRecordRead, posX - 1);
                    CHBFunctionEvent event(OPTYPE_SET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    if (m_repliesToSender) {
                        int error = m_276.at(i - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = count + 2 >= 255 ? 0 : count + 2;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            } else {
                start = bytesRead(stream);
                if (m_276.at((posX - 1) * m_recordSize + posY - 1)->validateStream(stream)) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    if (!m_276.at((posX - 1) * m_recordSize + posY - 1)->readFromStream(stream, 0))
                        trace.error(msgSetElementReadError, (posX - 1) * m_recordSize + posY - 1);
                    trace.info(msgElementRead, posX - 1, posY - 1);
                    CHBFunctionEvent event(OPTYPE_SET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = posY - 1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else {
                    trace.warning(msgElementError);
                    if (m_repliesToSender) {
                        int error = m_276.at((posX - 1) * m_recordSize + posY - 1)->m_error;
                        CHBMessageStream info;
                        unsigned char field = 3;
                        const char *data = 0;
                        switch (error) {
                        case PARAMETER_BAD_LENGTH:
                        case PARAMETER_OUT_OF_RANGE:
                            info.writeByte(field);
                            end = bytesRead(stream);
                            if (end > start) {
                                data = (const char *)streamData(stream);
                                info.write(data + start, end - start);
                            }
                            sendError(ERROR_WRONG_PARAMETER, info, receiver);
                            break;
                        case PARAMETER_BAD_STREAM:
                            sendError(ERROR_INVALID_LENGTH, CHBMessageStream(), receiver);
                            break;
                        default:
                            sendError(ERROR_FUNCTION_SPECIFIC, *stream, receiver);
                            break;
                        }
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                }
            }
        } else {
            if (m_repliesToSender) {
                CHBMessageStream info;
                info.writeByte(opTypeSet);
                info << *stream;
                sendError(ERROR_FUNCTION_SPECIFIC, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        }
    } else {
        if (m_repliesToSender) {
            CHBMessageStream info;
            info.writeByte(opTypeSet);
            sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
        } else {
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    }
}
