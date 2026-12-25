/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ev=0x080a16f6 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN17CHBParameterArrayD1Ev=0x08099528 _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 */
#include "CHBFunctionPropDynamicArrayOfRecord.h"

extern const CHBTraceInfo traceReadSetGet __asm__("d_09a6bb48");
extern const CHBTraceInfo traceReadSet __asm__("d_09a6bb54");
extern const unsigned char opTypeSetGet __asm__("d_093d9729");
extern const unsigned char opTypeSet __asm__("d_093d972a");
extern const char msgSetGetRecordsRead[] __asm__("s_093d97c4");
extern const char msgSetGetRecordsError[] __asm__("s_093d97f8");
extern const char msgSetGetRecordRead[] __asm__("s_093d9824");
extern const char msgSetGetParameterError[] __asm__("s_093d9864");
extern const char msgSetGetParameterRead[] __asm__("s_093d9880");
extern const char msgSetRecordsRead[] __asm__("s_093d98d4");
extern const char msgSetRecordsError[] __asm__("s_093d9904");
extern const char msgSetRecordRead[] __asm__("s_093d992c");
extern const char msgSetParameterError[] __asm__("s_093d996c");
extern const char msgSetParameterRead[] __asm__("s_093d9988");

void resizeParameters(CHBParameterArray *parameters, int count, CHBParameter *const &value) __asm__("FUN_080a26e0");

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

static inline void writeTag(CHBMessageStream &stream, const unsigned short &tag)
{
    unsigned char byte = tag >> 8;
    stream.writeByte(byte);
    byte = tag;
    stream.writeByte(byte);
}

static inline void clearParameters(CHBParameterArray &parameters)
{
    resizeParameters(&parameters, 0, 0);
}

void CHBFunctionPropDynamicArrayOfRecord::readSETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSet);
    if (supports(SUPPORTS_SET)) {
        int status = 1;
        int isValid = 1;
        int count = 0;
        unsigned short firstTag = 0;
        unsigned char position = 0;
        unsigned short tag = 0;
        CHBParameterArray parameters;
        int isHidden = 0;
        unsigned start = 0;
        unsigned end = 0;
        int column = 0;
        int index;
        readTag(stream, firstTag);
        stream->read(&position, 1);
        if (firstTag == 0) {
            if (position == 0) {
                while (count < 0xffff) {
                    if (!readTag(stream, tag))
                        break;
                    index = indexOfTag(tag);
                    if (index == -1) {
                        clearParameters(parameters);
                        isValid = 0;
                        isHidden = 1;
                    } else {
                        column = 1;
                        parameters = m_records[index].m_parameters;
                        while (status && column < parameters.count()) {
                            start = bytesRead(stream);
                            status = parameters[column]->validateStream(stream);
                            end = bytesRead(stream);
                            column++;
                        }
                    }
                    if (!status)
                        isValid = 0;
                    count++;
                    if (!isValid)
                        break;
                }
                if (isValid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                    int total = count;
                    stream->m_position = !isValid;
                    readTag(stream, firstTag);
                    stream->read(&position, 1);
                    for (count = 0; count < total; count++) {
                        readTag(stream, tag);
                        parameters = m_records[indexOfTag(tag)].m_parameters;
                        for (column = 1; column < parameters.count(); column++)
                            parameters[column]->readFromStream(stream, 0);
                    }
                    trace.info(msgSetRecordsRead);
                    CHBFunctionEvent event(OPTYPE_SET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else if (isHidden) {
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        int offset = (count - 1) * m_232 + 3;
                        unsigned char field = offset > 255 ? 0 : offset;
                        info.writeByte(field);
                        writeTag(info, tag);
                        sendError(7, info, receiver);
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                } else {
                    trace.warning(msgSetRecordsError, column, count);
                    int error = parameters.count() > 0 ? parameters[column - 1]->m_error : PARAMETER_NO_STREAM;
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        int offset = (count - 1) * m_232 + column + 2;
                        unsigned char field = offset > 255 ? 0 : offset;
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
        } else if (position == 0) {
            readTag(stream, tag);
            index = indexOfTag(tag);
            if (index == -1) {
                clearParameters(parameters);
                isValid = 0;
                isHidden = 1;
            } else {
                column = 1;
                parameters = m_records[index].m_parameters;
                while (status && column < parameters.count()) {
                    start = bytesRead(stream);
                    status = parameters[column]->validateStream(stream);
                    end = bytesRead(stream);
                    column++;
                }
            }
            if (!status)
                isValid = 0;
            if (isValid) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = !isValid;
                readTag(stream, firstTag);
                stream->read(&position, 1);
                readTag(stream, tag);
                index = indexOfTag(tag);
                parameters = m_records[index].m_parameters;
                for (column = 1; column < parameters.count(); column++)
                    parameters[column]->readFromStream(stream, 0);
                trace.info(msgSetRecordRead, tag, index);
                CHBFunctionEvent event(OPTYPE_SET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = index;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            } else if (isHidden) {
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 3;
                    info.writeByte(field);
                    writeTag(info, tag);
                    sendError(7, info, receiver);
                } else {
                    storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                    sendStoredError(OPTYPE_ERROR, receiver);
                }
            } else {
                trace.warning(msgSetParameterError, column);
                int error = parameters.count() > 0 ? parameters[column - 1]->m_error : PARAMETER_NO_STREAM;
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    int offset = column + 2;
                    unsigned char field = offset >= 255 ? 0 : offset;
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
            if (position > m_232) {
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 2;
                    info.writeByte(field);
                    sendError(ERROR_WRONG_PARAMETER, info, receiver);
                } else {
                    storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                    sendStoredError(OPTYPE_ERROR, receiver);
                }
                return;
            }
            index = indexOfTag(firstTag);
            if (index == -1) {
                clearParameters(parameters);
                status = 0;
                isValid = 0;
                isHidden = 1;
            } else {
                parameters = m_records[index].m_parameters;
                start = bytesRead(stream);
                status = parameters[position - 1]->validateStream(stream);
                end = bytesRead(stream);
            }
            if (status) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = !status;
                readTag(stream, tag);
                stream->read(&position, 1);
                index = indexOfTag(tag);
                parameters = m_records[index].m_parameters;
                parameters[position - 1]->readFromStream(stream, 0);
                trace.info(msgSetParameterRead, tag, index, position - 1);
                CHBFunctionEvent event(OPTYPE_SET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = index;
                event.m_12 = position - 1;
                event.m_receiver = receiver;
                notify(&event);
            } else if (isHidden) {
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 1;
                    info.writeByte(field);
                    writeTag(info, firstTag);
                    sendError(7, info, receiver);
                } else {
                    storeError(ERROR_FUNCTION_SPECIFIC, opTypeSet, stream);
                    sendStoredError(OPTYPE_ERROR, receiver);
                }
            } else {
                int error = parameters.count() > 0 ? parameters[position - 1]->m_error : PARAMETER_NO_STREAM;
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 3;
                    const char *data = 0;
                    switch (error) {
                    case PARAMETER_BAD_LENGTH:
                    case PARAMETER_OUT_OF_RANGE:
                        info.writeByte(field);
                        if (end > start) {
                            data = (const char *)streamData(stream);
                            info.write(data + start, end - start);
                            end = 0;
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
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SET, receiver, stream);
    }
}

void CHBFunctionPropDynamicArrayOfRecord::readSETGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadSetGet);
    if (supports(SUPPORTS_SETGET)) {
        int status = 1;
        int isValid = 1;
        int count = 0;
        unsigned short firstTag = 0;
        unsigned char position = 0;
        int isHidden = 0;
        unsigned start = 0;
        unsigned end = 0;
        unsigned short tag = 0;
        int column = 0;
        CHBParameterArray parameters(0);
        int index;
        readTag(stream, firstTag);
        stream->read(&position, 1);
        if (firstTag == 0) {
            if (position == 0) {
                while (count < 0xffff) {
                    if (!readTag(stream, tag))
                        break;
                    index = indexOfTag(tag);
                    if (index == -1) {
                        clearParameters(parameters);
                        isValid = 0;
                        isHidden = 1;
                    } else {
                        column = 1;
                        parameters = m_records[index].m_parameters;
                        while (status && column < parameters.count()) {
                            start = bytesRead(stream);
                            status = parameters[column]->validateStream(stream);
                            end = bytesRead(stream);
                            column++;
                        }
                    }
                    if (!status)
                        isValid = 0;
                    count++;
                    if (!isValid)
                        break;
                }
                if (isValid) {
                    if (!isCompletelyRead(stream)) {
                        sendLengthError(receiver);
                        return;
                    }
                    int total = count;
                    stream->m_position = !isValid;
                    readTag(stream, firstTag);
                    stream->read(&position, 1);
                    for (count = 0; count < total; count++) {
                        readTag(stream, tag);
                        parameters = m_records[indexOfTag(tag)].m_parameters;
                        for (column = 1; column < parameters.count(); column++)
                            parameters[column]->readFromStream(stream, 0);
                    }
                    trace.info(msgSetGetRecordsRead);
                    CHBFunctionEvent event(OPTYPE_SETGET);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    event.m_receiver = receiver;
                    notify(&event);
                } else if (isHidden) {
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        int offset = (count - 1) * m_232 + 3;
                        unsigned char field = offset > 255 ? 0 : offset;
                        info.writeByte(field);
                        writeTag(info, tag);
                        sendError(7, info, receiver);
                    } else {
                        storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                        sendStoredError(OPTYPE_ERROR, receiver);
                    }
                } else {
                    trace.warning(msgSetGetRecordsError, column, count);
                    int error = parameters.count() > 0 ? parameters[column - 1]->m_error : PARAMETER_NO_STREAM;
                    if (m_repliesToSender) {
                        CHBMessageStream info;
                        int offset = (count - 1) * m_232 + column + 2;
                        unsigned char field = offset > 255 ? 0 : offset;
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
        } else if (position == 0) {
            readTag(stream, tag);
            index = indexOfTag(tag);
            if (index == -1) {
                clearParameters(parameters);
                isValid = 0;
                isHidden = 1;
            } else {
                column = 1;
                parameters = m_records[index].m_parameters;
                while (status && column < parameters.count()) {
                    start = bytesRead(stream);
                    status = parameters[column]->validateStream(stream);
                    end = bytesRead(stream);
                    column++;
                }
            }
            if (!status)
                isValid = 0;
            if (isValid) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = !isValid;
                readTag(stream, firstTag);
                stream->read(&position, 1);
                readTag(stream, tag);
                index = indexOfTag(tag);
                parameters = m_records[index].m_parameters;
                for (column = 1; column < parameters.count(); column++)
                    parameters[column]->readFromStream(stream, 0);
                trace.info(msgSetGetRecordRead, tag, index);
                CHBFunctionEvent event(OPTYPE_SETGET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = index;
                event.m_12 = -1;
                event.m_receiver = receiver;
                notify(&event);
            } else if (isHidden) {
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 3;
                    info.writeByte(field);
                    writeTag(info, tag);
                    sendError(7, info, receiver);
                } else {
                    storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                    sendStoredError(OPTYPE_ERROR, receiver);
                }
            } else {
                trace.warning(msgSetGetParameterError, column);
                int error = parameters.count() > 0 ? parameters[column - 1]->m_error : PARAMETER_NO_STREAM;
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    int offset = column + 2;
                    unsigned char field = offset >= 255 ? 0 : offset;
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
            if (position > m_232) {
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 2;
                    info.writeByte(field);
                    sendError(ERROR_WRONG_PARAMETER, info, receiver);
                } else {
                    storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                    sendStoredError(OPTYPE_ERROR, receiver);
                }
                return;
            }
            index = indexOfTag(firstTag);
            if (index == -1) {
                clearParameters(parameters);
                status = 0;
                isValid = 0;
                isHidden = 1;
            } else {
                parameters = m_records[index].m_parameters;
                start = bytesRead(stream);
                status = parameters[position - 1]->validateStream(stream);
                end = bytesRead(stream);
            }
            if (status) {
                if (!isCompletelyRead(stream)) {
                    sendLengthError(receiver);
                    return;
                }
                stream->m_position = !status;
                readTag(stream, tag);
                stream->read(&position, 1);
                index = indexOfTag(tag);
                parameters = m_records[index].m_parameters;
                parameters[position - 1]->readFromStream(stream, 0);
                trace.info(msgSetGetParameterRead, tag, index, position - 1);
                CHBFunctionEvent event(OPTYPE_SETGET);
                unsigned short device = block()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = index;
                event.m_12 = position - 1;
                notify(&event);
            } else if (isHidden) {
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 1;
                    info.writeByte(field);
                    writeTag(info, firstTag);
                    sendError(7, info, receiver);
                } else {
                    storeError(ERROR_FUNCTION_SPECIFIC, opTypeSetGet, stream);
                    sendStoredError(OPTYPE_ERROR, receiver);
                }
            } else {
                trace.warning(msgSetGetParameterError, position - 1);
                int error = parameters.count() > 0 ? parameters[position - 1]->m_error : PARAMETER_NO_STREAM;
                if (m_repliesToSender) {
                    CHBMessageStream info;
                    unsigned char field = 3;
                    const char *data = 0;
                    switch (error) {
                    case PARAMETER_BAD_LENGTH:
                    case PARAMETER_OUT_OF_RANGE:
                        info.writeByte(field);
                        if (end > start) {
                            data = (const char *)streamData(stream);
                            info.write(data + start, end - start);
                            end = 0;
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
        sendOpTypeError(ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_SETGET, receiver, stream);
    }
}
