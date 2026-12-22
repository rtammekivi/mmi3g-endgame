/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN18CHBLogFuncPropertyC2EP16CHBLogFuncConfig=0x08c5cc74 _ZTV27CHBLogFuncPropArrayOfRecord=0x09802d5c _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecord19canCreateSETMessageEv=0x08c60530 _ZN27CHBLogFuncPropArrayOfRecord22canCreateSETGETMessageEv=0x08c60824 _ZN27CHBLogFuncPropArrayOfRecord11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x08c60f80 _ZN27CHBLogFuncPropArrayOfRecord17readSTATUSMessageEP16CHBMessageStream=0x08c61264 __sdivsi3_i4=0x08048e3c */
#include "CHBLogFuncPropArrayOfRecord.h"
#include "CHBValueParameter.h"

extern const CHBTraceInfo traceCanSet __asm__("d_09d0a954");
extern const CHBTraceInfo traceCanSetGet __asm__("d_09d0a948");
extern const CHBTraceInfo traceWriteParams __asm__("d_09d0a924");
extern const CHBTraceInfo traceReadStatus __asm__("d_09d0a930");
extern const CHBTraceInfo traceSend __asm__("d_09d0a960");
extern const char msgEmpty[] __asm__("s_09802dd0");
extern const char msgSetElement[] __asm__("s_09802de8");
extern const char msgSetRecord[] __asm__("s_09802e14");
extern const char msgSetColumn[] __asm__("s_09802e30");
extern const char msgSetArray[] __asm__("s_09802e48");
extern const char msgSetGetElement[] __asm__("s_09802e70");
extern const char msgSetGetRecord[] __asm__("s_09802e9c");
extern const char msgSetGetColumn[] __asm__("s_09802ebc");
extern const char msgSetGetArray[] __asm__("s_09802ed8");
extern const char msgWriteError[] __asm__("s_09802f84");
extern const char msgWriteParamError[] __asm__("s_09802f98");
extern const char msgReadArray[] __asm__("s_09802fb0");
extern const char msgReadError[] __asm__("s_09802fd4");
extern const char msgValidateError[] __asm__("s_09802fec");
extern const char msgReadColumn[] __asm__("s_09803008");
extern const char msgReadColumnError[] __asm__("s_09803028");
extern const char msgReadRecord[] __asm__("s_09803040");
extern const char msgReadElement[] __asm__("s_0980305c");
extern const char msgSet[] __asm__("s_0980308c");
extern const char msgSetGet[] __asm__("s_098030a4");
extern const char msgGet[] __asm__("s_098030c0");

CHBLogFuncPropArrayOfRecord::CHBLogFuncPropArrayOfRecord(CHBLogFuncConfig *config)
    : CHBLogFuncProperty(config), m_maxRecords(0), m_recordWidth(0), m_recordCount(0), m_dynamic(0), m_posX(0), m_posY(0),
      m_size(0), m_emptySelected(0)
{
}

unsigned char CHBLogFuncPropArrayOfRecord::posXOf(int index)
{
    unsigned char posX = 0;
    int record = m_maxRecords;
    while (index < record * m_recordWidth)
        record--;
    if (record > 0 && record < 255)
        posX = record;
    return posX + 1;
}

unsigned char CHBLogFuncPropArrayOfRecord::posYOf(int index)
{
    int next = 0;
    while (next <= index)
        next += m_recordWidth;
    return index - (next - m_recordWidth);
}

int CHBLogFuncPropArrayOfRecord::recordStart(int index)
{
    int next = 0;
    while (next <= index)
        next += m_recordWidth;
    return next - m_recordWidth;
}

int CHBLogFuncPropArrayOfRecord::isRecordSet(CHBParameterMask *mask, CHBParameterList *parameters, int start)
{
    int result = 0;
    for (int i = start; i < m_recordWidth + start; i++)
        if (mask->isSet(i))
            result = 1;
        else
            result = 0;
    return result;
}

int CHBLogFuncPropArrayOfRecord::canCreateSETMessage()
{
    CHBTrace trace(&traceCanSet);
    int result = 0;
    unsigned char count;
    int incomplete;
    if (supports(SUPPORTS_SET)) {
        if (m_setMask.count() == 0) {
            if (m_size == 0 && m_emptySelected) {
                result = 1;
                m_posX = 0;
                m_posY = 0;
                trace.info(msgEmpty);
            }
        } else if (m_setMask.count() == 1) {
            result = 1;
            m_posX = posXOf(m_setParams.indexOf(m_setMask.first(&m_setParams)));
            m_posY = posYOf(m_setParams.indexOf(m_setMask.first(&m_setParams))) + 1;
            trace.info(msgSetElement, m_posX, m_posY);
        } else {
            if (m_setMask.count() == m_recordWidth) {
                int start = recordStart(m_setParams.indexOf(m_setMask.first(&m_setParams)));
                result = isRecordSet(&m_setMask, &m_setParams, start);
                if (m_size == 1 && m_emptySelected) {
                    m_posX = 0;
                    m_posY = 0;
                } else {
                    m_posX = posXOf(start);
                    m_posY = 0;
                }
                trace.info(msgSetRecord, m_posX);
            }
            if (!result) {
                count = 0;
                incomplete = 0;
                int posY = posYOf(m_setParams.indexOf(m_setMask.first(&m_setParams)));
                for (int i = posY; i < m_recordCount * m_recordWidth; i += m_recordWidth) {
                    if (m_setMask.isSet(i)) {
                        result = 0;
                        if (!incomplete) {
                            result = 1;
                            count++;
                        }
                    } else {
                        incomplete = 1;
                    }
                }
                if (result) {
                    m_size = count;
                    m_posX = 0;
                    m_posY = posY + 1;
                    if (count == m_setMask.count())
                        trace.info(msgSetColumn, m_posY);
                    else
                        result = 0;
                }
            }
            if (!result) {
                count = 0;
                incomplete = 0;
                for (int i = 0; i < m_recordCount * m_recordWidth; i += m_recordWidth) {
                    if (isRecordSet(&m_setMask, &m_setParams, i)) {
                        result = 0;
                        if (!incomplete) {
                            result = 1;
                            count++;
                        }
                    } else {
                        incomplete = 1;
                    }
                }
                if (result) {
                    m_size = count;
                    m_emptySelected = 0;
                    m_posX = 0;
                    m_posY = 0;
                    trace.info(msgSetArray, count);
                }
            }
        }
    }
    return result;
}

int CHBLogFuncPropArrayOfRecord::canCreateSETGETMessage()
{
    CHBTrace trace(&traceCanSetGet);
    int result = 0;
    if (supports(SUPPORTS_SETGET)) {
        if (m_setMask.count() == 0 && m_getMask.count() == 0) {
            if (m_size == 0 && m_emptySelected) {
                result = 1;
                m_posX = 0;
                m_posY = 0;
                trace.info(msgEmpty);
            }
        } else if (m_setMask.count() == 1 && m_getMask.count() == 1
            && m_setMask.first(&m_setGetParams) == m_getMask.first(&m_setGetParams)) {
            result = 1;
            m_posX = posXOf(m_setGetParams.indexOf(m_setMask.first(&m_setGetParams)));
            m_posY = posYOf(m_setGetParams.indexOf(m_setMask.first(&m_setGetParams))) + 1;
            trace.info(msgSetGetElement, m_posX, m_posY);
        } else {
            if (m_setMask.count() == m_recordWidth) {
                int start = recordStart(m_setGetParams.indexOf(m_setMask.first(&m_setGetParams)));
                result = isRecordSet(&m_setMask, &m_setGetParams, start);
                if (result && m_getMask.count() == m_recordWidth) {
                    start = recordStart(m_setGetParams.indexOf(m_getMask.first(&m_setGetParams)));
                    result = isRecordSet(&m_getMask, &m_setGetParams, start);
                    if (m_size == 1 && m_emptySelected) {
                        m_posX = 0;
                        m_posY = 0;
                    } else {
                        m_posX = posXOf(start);
                        m_posY = 0;
                    }
                    trace.info(msgSetGetRecord, m_posX);
                } else {
                    result = 0;
                }
            }
            if (!result && m_setMask.count() != 0) {
            if (!result) {
                unsigned char count = 0;
                int incomplete = 0;
                int posY = posYOf(m_setGetParams.indexOf(m_setMask.first(&m_setGetParams)));
                for (int i = posY; i < m_recordCount * m_recordWidth; i += m_recordWidth) {
                    if (m_setMask.isSet(i) && m_getMask.isSet(i)) {
                        result = 0;
                        if (!incomplete) {
                            result = 1;
                            count++;
                        }
                    } else {
                        incomplete = 1;
                    }
                }
                if (result) {
                    m_size = count;
                    m_posX = 0;
                    m_posY = posY + 1;
                    if (count == m_setMask.count())
                        trace.info(msgSetGetColumn, m_posX);
                    else
                        result = 0;
                }
            }
            if (!result) {
                unsigned char count = 0;
                int incomplete = 0;
                for (int i = 0; i < m_recordCount * m_recordWidth; i += m_recordWidth) {
                    if (isRecordSet(&m_setMask, &m_setGetParams, i) && isRecordSet(&m_getMask, &m_setGetParams, i)) {
                        result = 0;
                        if (!incomplete) {
                            result = 1;
                            count++;
                        }
                    } else {
                        incomplete = 1;
                    }
                }
                if (result) {
                    m_size = count;
                    m_emptySelected = 0;
                    m_posX = 0;
                    m_posY = 0;
                    trace.info(msgSetGetArray, count);
                }
            }
            }
        }
    }
    return result;
}

void CHBLogFuncPropArrayOfRecord::writeParams(CHBMessageStream *stream, CHBParameterList *parameters)
{
    CHBTrace trace(&traceWriteParams);
    stream->write(&m_posX, 1);
    stream->write(&m_posY, 1);
    if (parameters->count() > 0) {
        if (parameters == &m_incParams || parameters == &m_decParams) {
            if (!parameters->at(0)->writeToStream(stream))
                trace.error(msgWriteError);
        } else if (m_posX == 0) {
            if (m_posY == 0) {
                for (int i = 0; i < parameters->count(); i++) {
                    if (i < m_size) {
                        for (int j = 0; j < m_recordWidth; j++) {
                            if (!parameters->at(m_recordWidth * i + j)->writeToStream(stream))
                                trace.error(msgWriteParamError, m_recordWidth * i + j);
                        }
                    }
                }
            } else {
                for (int i = 0; i < parameters->count(); i++) {
                    if (i < m_size) {
                        if (!parameters->at(m_recordWidth * i + m_posY - 1)->writeToStream(stream))
                            trace.error(msgWriteParamError, m_recordWidth * i + m_posY - 1);
                    }
                }
            }
        } else if (m_posY == 0) {
            for (int i = 0; i < m_recordWidth; i++) {
                if (!parameters->at(m_recordWidth * (m_posX - 1) + i)->writeToStream(stream))
                    trace.error(msgWriteParamError, m_recordWidth * (m_posX - 1) + i);
            }
        } else if (parameters->count() > m_recordWidth * (m_posX - 1) + m_posY - 1) {
            if (!parameters->at(m_recordWidth * (m_posX - 1) + m_posY - 1)->writeToStream(stream))
                trace.error(msgWriteParamError, m_recordWidth * (m_posX - 1) + m_posY - 1);
        }
    }
}

void CHBLogFuncPropArrayOfRecord::readSTATUSMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadStatus);
    if (supports(SUPPORTS_STATUS)) {
        int i = 0;
        unsigned char posX = 0;
        unsigned char posY = 0;
        unsigned short position;
        int valid = 1;
        if (stream->m_size < 2u) {
            sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
            return;
        }
        stream->read(&posX, 1);
        stream->read(&posY, 1);
        if (posX == 0) {
            if (posY == 0) {
                int total = m_maxRecords * m_recordWidth;
                while (i < total) {
                    createRecords(i / m_recordWidth + 1);
                    valid = m_statusParams.at(i++)->validateStream(stream);
                    if (!valid)
                        break;
                }
                if (valid || (m_statusParams.at(i - 1)->m_error == PARAMETER_BAD_STREAM && posYOf(i - 1) == 0)) {
                    if (i == m_statusParams.count()) {
                        if (m_recordWidth)
                            m_size = i / m_recordWidth;
                        m_emptySelected = 0;
                    } else {
                        if (m_recordWidth)
                            m_size = (i - 1) / m_recordWidth;
                        m_emptySelected = 0;
                    }
                    trace.info(msgReadArray, m_size);
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = 0; i < m_size * m_recordWidth; i++) {
                        if (!m_statusParams.at(i)->readFromStream(stream, 0))
                            trace.error(msgReadError, i);
                    }
                    CHBLogFuncEvent event(1);
                    unsigned short device = this->device()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    switch (m_statusParams.at(i - 1)->m_error) {
                    case PARAMETER_BAD_LENGTH:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                        break;
                    case PARAMETER_OUT_OF_RANGE:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                        break;
                    case PARAMETER_BAD_STREAM:
                        sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
                        break;
                    default:
                        sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                        break;
                    }
                }
            } else {
                int total = m_maxRecords * m_recordWidth;
                i = posY - 1;
                while (i < total) {
                    createRecords(i / m_recordWidth + 1);
                    valid = m_statusParams.at(i)->validateStream(stream);
                    i += m_recordWidth;
                    if (!valid)
                        break;
                }
                if (valid || m_statusParams.at(i - m_recordWidth)->m_error == PARAMETER_BAD_STREAM) {
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    trace.info(msgReadColumn, posY - 1);
                    for (i = posY - 1; i < m_statusParams.count(); i += m_recordWidth) {
                        if (!m_statusParams.at(i)->readFromStream(stream, 0))
                            trace.error(msgReadColumnError, i);
                    }
                    CHBLogFuncEvent event(1);
                    unsigned short device = this->device()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = posY - 1;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    switch (m_statusParams.at(i - m_recordWidth)->m_error) {
                    case PARAMETER_BAD_LENGTH:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                        break;
                    case PARAMETER_OUT_OF_RANGE:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                        break;
                    case PARAMETER_BAD_STREAM:
                        sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
                        break;
                    default:
                        sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                        break;
                    }
                }
            }
        } else if (posX <= m_maxRecords) {
            createRecords(posX);
            if (posY == 0) {
                i = (posX - 1) * m_recordWidth;
                while (valid && i < (posX - 1) * m_recordWidth + m_recordWidth)
                    valid = m_statusParams.at(i++)->validateStream(stream);
                if (areRequested(posX - 1, &m_statusParams)) {
                    if (m_size < posX) {
                        m_size = posX;
                        m_emptySelected = 0;
                    } else if (m_dynamic) {
                        m_size = posX;
                        m_emptySelected = 0;
                    }
                }
                if (valid) {
                    trace.info(msgReadRecord, posX - 1);
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    for (i = (posX - 1) * m_recordWidth; i < (posX - 1) * m_recordWidth + m_recordWidth; i++) {
                        if (!m_statusParams.at(i)->readFromStream(stream, 0))
                            trace.error(msgReadError, i);
                    }
                    CHBLogFuncEvent event(1);
                    unsigned short device = this->device()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = -1;
                    notify(&event);
                } else {
                    trace.warning(msgValidateError, i);
                    switch (m_statusParams.at(i - 1)->m_error) {
                    case PARAMETER_BAD_LENGTH:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                        break;
                    case PARAMETER_OUT_OF_RANGE:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i);
                        break;
                    case PARAMETER_BAD_STREAM:
                        sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
                        break;
                    default:
                        sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                        break;
                    }
                }
            } else {
                if (m_statusParams.at((posX - 1) * m_recordWidth + posY - 1)->validateStream(stream)) {
                    trace.info(msgReadElement, posX - 1, posY - 1);
                    stream->m_position = 0;
                    stream->read(&position, 2);
                    if (!m_statusParams.at((posX - 1) * m_recordWidth + posY - 1)->readFromStream(stream, 0))
                        trace.error(msgReadError, (posX - 1) * m_recordWidth + posY - 1);
                    CHBLogFuncEvent event(1);
                    unsigned short device = this->device()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = posX - 1;
                    event.m_12 = posY - 1;
                    notify(&event);
                } else {
                    switch (m_statusParams.at((posX - 1) * m_recordWidth + posY - 1)->m_error) {
                    case PARAMETER_BAD_LENGTH:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, (posX - 1) * m_recordWidth + posY - 1);
                        break;
                    case PARAMETER_OUT_OF_RANGE:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, (posX - 1) * m_recordWidth + posY - 1);
                        break;
                    case PARAMETER_BAD_STREAM:
                        sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
                        break;
                    default:
                        sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
                        break;
                    }
                }
            }
        } else {
            sendError(OPTYPE_ERRORACK, ERROR_FUNCTION_SPECIFIC, *stream);
        }
    } else {
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, OPTYPE_STATUS);
    }
}

int CHBLogFuncPropArrayOfRecord::areRequested(int count, CHBParameterList *parameters)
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

void CHBLogFuncPropArrayOfRecord::selectRecord(CHBParameterList *parameters, CHBParameterMask *mask, int record,
    int column)
{
    if (column < 0) {
        for (int i = record * m_recordWidth; i < m_recordWidth + record * m_recordWidth; i++) {
            if (parameters->at(i)->isValidValue())
                mask->set(i);
        }
    } else if (column < m_recordWidth) {
        if (parameters->at(column + m_recordWidth * record)->isValidValue())
            mask->set(column + m_recordWidth * record);
    }
}

void CHBLogFuncPropArrayOfRecord::selectRecords(CHBParameterList *parameters, CHBParameterMask *mask, int record,
    int column)
{
    if (record < 0) {
        int size = m_size;
        mask->clear();
        for (int i = 0; i < size; i++)
            selectRecord(parameters, mask, i, column);
    } else if (record < m_recordCount) {
        mask->clear();
        selectRecord(parameters, mask, record, column);
    }
}

int CHBLogFuncPropArrayOfRecord::send(unsigned opType, int record, int column)
{
    CHBTrace trace(&traceSend);
    int result = 0;
    switch (opType) {
    case OPTYPE_SET:
        if (supports(SUPPORTS_SET)) {
            selectRecords(&m_setParams, &m_setMask, record, column);
            if (canCreateSETMessage()) {
                trace.info(msgSet);
                CHBMessageStream stream;
                writeParams(&stream, &m_setParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_SET;
                result = sendMessage(&stream, OPTYPE_SET);
                m_setMask.clear();
            }
        }
        break;
    case OPTYPE_SETGET:
        if (supports(SUPPORTS_SETGET)) {
            selectRecords(&m_setGetParams, &m_setMask, record, column);
            selectRecords(&m_setGetParams, &m_getMask, record, column);
            if (canCreateSETGETMessage()) {
                trace.info(msgSetGet);
                CHBMessageStream stream;
                writeParams(&stream, &m_setGetParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_SETGET;
                result = sendMessage(&stream, OPTYPE_SETGET);
                m_setMask.clear();
                m_getMask.clear();
                startResponseTimer();
                startRetryTimer();
            }
        }
        break;
    case OPTYPE_GET:
        if (supports(SUPPORTS_GET)) {
            if (m_size != 0) {
                selectRecords(&m_statusParams, &m_getMask, record, column);
                if (canCreateGETMessage()) {
                    trace.info(msgGet);
                    CHBMessageStream stream;
                    writeParams(&stream, &m_getParams);
                    m_lastMessage = stream;
                    m_lastOpType = OPTYPE_GET;
                    result = sendMessage(&stream, OPTYPE_GET);
                    m_getMask.clear();
                    startResponseTimer();
                    startRetryTimer();
                }
            } else {
                m_posX = record + 1;
                m_posY = column + 1;
                CHBMessageStream stream;
                writeParams(&stream, &m_getParams);
                m_lastMessage = stream;
                m_lastOpType = OPTYPE_GET;
                result = sendMessage(&stream, OPTYPE_GET);
                m_getMask.clear();
            }
        }
        break;
    case OPTYPE_INC:
        if (canCreateINCMessage()) {
            m_posX = record + 1;
            m_posY = column + 1;
            CHBMessageStream stream;
            writeParams(&stream, &m_incParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_INC;
            result = sendMessage(&stream, OPTYPE_INC);
            m_incMask.clear();
        }
        break;
    case OPTYPE_DEC:
        if (canCreateDECMessage()) {
            m_posX = record + 1;
            m_posY = column + 1;
            CHBMessageStream stream;
            writeParams(&stream, &m_decParams);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_DEC;
            result = sendMessage(&stream, OPTYPE_DEC);
            m_decMask.clear();
        }
        break;
    default:
        sendErrorByte(OPTYPE_ERRORACK, ERROR_OPTYPE_NOT_AVAILABLE, 0);
        break;
    }
    return result;
}

int CHBLogFuncPropArrayOfRecord::setRecord2c(CHBValueParameterList *parameters, int record, int value)
{
    int result = 0;
    if (record < m_maxRecords) {
        createRecords(record + 1);
        if (parameters->at(record)->vf2c(value))
            result = setChanged(parameters->at(record));
    }
    return result;
}

int CHBLogFuncPropArrayOfRecord::setRecord3c(CHBValueParameterList *parameters, int record, int value)
{
    int result = 0;
    if (record < m_maxRecords) {
        createRecords(record + 1);
        if (parameters->at(record)->vf3c(value))
            result = setChanged(parameters->at(record));
    }
    return result;
}

int CHBLogFuncPropArrayOfRecord::setRecord44(CHBValueParameterList *parameters, int record, int value)
{
    int result = 0;
    if (record < m_maxRecords) {
        createRecords(record + 1);
        if (parameters->at(record)->vf44(value))
            result = setChanged(parameters->at(record));
    }
    return result;
}

int CHBLogFuncPropArrayOfRecord::setRecord40(CHBValueParameterList *parameters, int record, int value)
{
    int result = 0;
    if (record < m_maxRecords) {
        createRecords(record + 1);
        if (parameters->at(record)->vf40(value))
            result = setChanged(parameters->at(record));
    }
    return result;
}

int CHBLogFuncPropArrayOfRecord::setRecord64(CHBValueParameterList *parameters, int record, int value)
{
    int result = 0;
    if (record < m_maxRecords) {
        createRecords(record + 1);
        result = parameters->at(record)->vf64(value);
    }
    return result;
}
