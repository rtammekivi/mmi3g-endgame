/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN14CHBLogFuncBase9sendErrorEih16CHBMessageStream=0x08c6df84 _ZN18CHBLogFuncPropertyC2Ev=0x08c5cc74 _ZN18CHBLogFuncPropertyD2Ev=0x08c5cd20 _ZN17CHBParameterArrayC1Ev=0x080a16f6 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 _ZN18CHBParameterRecordC1Ev=0x080a17bc _ZN18CHBParameterRecordC1ERKS_=0x08c5ddc0 _ZN18CHBParameterRecordC1ERKtRK17CHBParameterArray=0x080a18d0 _ZN18CHBParameterRecordD1Ev=0x080a17d8 _ZN19CHBParameterRecordsC1Ev=0x080a17f0 _ZN19CHBParameterRecordsD1Ev=0x080a1810 _ZN21CHBSelectedParametersC1Ev=0x080a4f7c _ZN21CHBSelectedParametersC1ERKS_=0x080a5574 _ZN21CHBSelectedParametersD1Ev=0x080a4c70 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZTV34CHBLogFuncPropDynamicArrayOfRecord=0x0980267c _ZN34CHBLogFuncPropDynamicArrayOfRecordD1Ev=0x08c5f324 _ZN34CHBLogFuncPropDynamicArrayOfRecordD0Ev=0x08c5f24c _ZN34CHBLogFuncPropDynamicArrayOfRecordD2Ev=0x08c5f3f4 _ZN34CHBLogFuncPropDynamicArrayOfRecordC2Ev=0x08c5f4c4 _ZN34CHBLogFuncPropDynamicArrayOfRecord13sendErrorByteEihh=0x08c5da9c _ZN34CHBLogFuncPropDynamicArrayOfRecord9sendErrorEih16CHBMessageStream=0x08c5db9c _ZN34CHBLogFuncPropDynamicArrayOfRecord16readERRORMessageEP16CHBMessageStream=0x08c5dbf8 _ZN34CHBLogFuncPropDynamicArrayOfRecord11beginInsertEit=0x08c5e168 _ZN34CHBLogFuncPropDynamicArrayOfRecord12readInsertedEtP16CHBMessageStream=0x08c5e288 _ZN34CHBLogFuncPropDynamicArrayOfRecord5clearEv=0x08c5e534 _ZN34CHBLogFuncPropDynamicArrayOfRecord12removeRecordEt=0x08c5e5d8 _ZN34CHBLogFuncPropDynamicArrayOfRecord12insertRecordE17CHBParameterArrayi=0x08c5f1c0 _ZN34CHBLogFuncPropDynamicArrayOfRecord19canCreateGETMessageEv=0x08c5f600 _ZN34CHBLogFuncPropDynamicArrayOfRecord22canCreateSETGETMessageEv=0x08c5f798 _ZN34CHBLogFuncPropDynamicArrayOfRecord19canCreateSETMessageEv=0x08c5fa68 _ZN34CHBLogFuncPropDynamicArrayOfRecord17readSTATUSMessageEP16CHBMessageStream=0x08c5e6d8 _ZN34CHBLogFuncPropDynamicArrayOfRecord20sendAvailableMessageEv=0x08c5fc64 */
#include "CHBLogFuncPropDynamicArrayOfRecord.h"
#include "CHBLogFuncDynArray.h"

class CHBParaTag : public CHBParameter {
public:
    CHBParaTag(int value, const void *range);
    virtual ~CHBParaTag();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual unsigned short value();

    int read(CHBMessageStream *stream, int statusOnly) __asm__("FUN_0809daf0");
    unsigned short currentValue() __asm__("FUN_0809d2a8");

    int m_12[3];
};

extern const CHBTraceInfo traceReadInserted __asm__("d_09d0a8dc");
extern const CHBTraceInfo traceCanGet __asm__("d_09d0a8f4");
extern const CHBTraceInfo traceCanSetGet __asm__("d_09d0a900");
extern const CHBTraceInfo traceCanSet __asm__("d_09d0a90c");
extern const int tagRange __asm__("d_09a6b9f8");
extern const unsigned short endTag __asm__("d_0980270c");
extern const CHBTraceInfo traceReadStatus __asm__("d_09d0a8e8");
extern const CHBTraceInfo traceSend __asm__("d_09d0a918");
extern const char msgIncError[] __asm__("s_09802750");
extern const char msgTagError[] __asm__("s_09802780");
extern const char msgReadError[] __asm__("s_09802794");
extern const char msgValidateRecord[] __asm__("s_098027ac");
extern const char msgReadComplete[] __asm__("s_098027d8");
extern const char msgReadBlock[] __asm__("s_09802800");
extern const char msgReadRecord[] __asm__("s_09802828");
extern const char msgValidateParameter[] __asm__("s_09802844");
extern const char msgReadElement[] __asm__("s_09802860");
extern const char msgValidateElement[] __asm__("s_0980288c");
extern const char msgGetElement[] __asm__("s_098028b0");
extern const char msgGetRecord[] __asm__("s_098028d8");
extern const char msgGetArray[] __asm__("s_098028f0");
extern const char msgSetGetEmpty[] __asm__("s_0980290c");
extern const char msgSetGetElement[] __asm__("s_09802920");
extern const char msgSetGetRecord[] __asm__("s_0980294c");
extern const char msgSetGetArray[] __asm__("s_09802968");
extern const char msgSetEmpty[] __asm__("s_09802988");
extern const char msgSetElement[] __asm__("s_09802998");
extern const char msgSetRecord[] __asm__("s_098029c0");
extern const char msgSetArray[] __asm__("s_098029d8");
extern const char msgSendInsert[] __asm__("s_098029f4");
extern const char msgSendDelete[] __asm__("s_09802a2c");
extern const char msgSendSetGet[] __asm__("s_09802a4c");
extern const char msgSendGet[] __asm__("s_09802a60");
extern const char msgSendSet[] __asm__("s_09802a70");
extern const char msgDecError[] __asm__("s_09802a80");

int CHBLogFuncPropDynamicArrayOfRecord::readTag(CHBMessageStream *stream, unsigned short &tag)
{
    unsigned char bytes[2];
    int count = stream->read(bytes, 2);
    unsigned char *next = bytes;
    unsigned short value = *next++ << 8;
    value |= *next;
    tag = value;
    return count;
}

void CHBLogFuncPropDynamicArrayOfRecord::sendTaggedErrorByte(int opType, unsigned short functionId, unsigned char code,
    unsigned char info)
{
    CHBMessageStream stream;
    unsigned char high = functionId >> 8;
    unsigned char low = functionId;
    stream.write(&high, 1);
    stream.write(&low, 1);
    stream.writeByte(info);
    CHBLogFuncBase::sendError(opType, code, stream);
}

void CHBLogFuncPropDynamicArrayOfRecord::sendTaggedError(int opType, unsigned short functionId, unsigned char code,
    CHBMessageStream info)
{
    CHBMessageStream stream;
    unsigned char high = functionId >> 8;
    unsigned char low = functionId;
    stream.write(&high, 1);
    stream.write(&low, 1);
    int size = info.m_size;
    if (size > 0) {
        char *data = new char[size];
        if (data) {
            int count = info.read(data, size);
            if (count)
                stream.write(data, count);
            delete[] data;
        }
    }
    CHBLogFuncBase::sendError(opType, code, stream);
}

void CHBLogFuncPropDynamicArrayOfRecord::sendErrorByte(int opType, unsigned char code, unsigned char info)
{
    sendTaggedErrorByte(opType, m_functionId, code, info);
}

void CHBLogFuncPropDynamicArrayOfRecord::sendError(int opType, unsigned char code, CHBMessageStream info)
{
    sendTaggedError(opType, m_functionId, code, info);
}

void CHBLogFuncPropDynamicArrayOfRecord::readERRORMessage(CHBMessageStream *stream)
{
    m_errorCode = 0;
    stream->readByte(m_errorCode);
    m_errorInfo.m_position = 0;
    m_errorInfo.m_size = 0;
    unsigned char high = m_functionId >> 8;
    unsigned char low = m_functionId;
    m_errorInfo.write(&high, 1);
    m_errorInfo.write(&low, 1);
    m_errorReceived = 1;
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
        CHBLogFuncEvent event(4);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        notify(&event);
    }
}

unsigned short CHBLogFuncPropDynamicArrayOfRecord::tagAt(int index)
{
    unsigned short tag = 0;
    if (index >= 0 && index < m_records.count())
        tag = m_records.at(index).m_tag;
    return tag;
}

CHBParameter *CHBLogFuncPropDynamicArrayOfRecord::parameterAt(int index, int position)
{
    CHBParameter *result = 0;
    if (index >= 0 && index < m_records.count()) {
        CHBParameterRecord record(m_records.at(index));
        result = record.parameters()[position];
    }
    return result;
}

int CHBLogFuncPropDynamicArrayOfRecord::indexOfTag(unsigned short tag)
{
    CHBParameterRecord record(tag, CHBParameterArray(0));
    return m_records.indexOf(record);
}

unsigned char CHBLogFuncPropDynamicArrayOfRecord::positionOf(unsigned short tag, CHBParameter *parameter)
{
    unsigned char position = 0;
    int index = indexOfTag(tag);
    if (index > -1) {
        CHBParameterArray parameters = m_records[index].parameters();
        if (parameters.indexOf(parameter) > -1)
            position = parameters.indexOf(parameter) + 1;
    }
    return position;
}

int CHBLogFuncPropDynamicArrayOfRecord::beginInsert(int index, unsigned short tag)
{
    int result = 0;
    if (!m_inserting && indexOfTag(tag) == -1 && m_records.count() > index) {
        insertRecord(createParameters(tag), index);
        m_insertedTag = tag;
        m_insertedIndex = index;
        m_inserting = result = 1;
    }
    return result;
}

CHBParameter *CHBLogFuncPropDynamicArrayOfRecord::parameter(unsigned short tag, int position)
{
    CHBParameter *result = 0;
    CHBParameterRecord record;
    int index = indexOfTag(tag);
    if (index != -1) {
        record = m_records.at(index);
        result = record.parameters()[position];
    }
    return result;
}

void CHBLogFuncPropDynamicArrayOfRecord::readInserted(unsigned short previousTag, CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadInserted);
    CHBParameterArray parameters;
    CHBParaTag tagParameter(0, &tagRange);
    if (!tagParameter.read(stream, 0))
        trace.error(msgTagError);
    unsigned short tag = tagParameter.currentValue();
    parameters = createParameters(tag);
    if (indexOf(previousTag) != -1)
        insertRecord(parameters, indexOf(previousTag) + 1);
    else if (tag == 0)
        insertRecord(parameters, 0);
    else
        insertRecord(parameters, -1);
    for (int i = 1; i < m_recordWidth; i++) {
        if (!parameters[i]->readFromStream(stream, 0))
            trace.error(msgReadError, i);
    }
    CHBLogFuncEvent event(15);
    unsigned short device = this->device()->address();
    event.m_device = device;
    event.m_functionId = m_functionId;
    event.m_8 = indexOf(tag);
    event.m_12 = -1;
    notify(&event);
}

void CHBLogFuncPropDynamicArrayOfRecord::deleteParameters(CHBParameterArray parameters)
{
    for (int i = parameters.count() - 1; i >= 0; i--) {
        CHBParameter *parameter = parameters[i];
        parameters.remove(i, i);
        delete parameter;
    }
}

void CHBLogFuncPropDynamicArrayOfRecord::clear()
{
    for (int i = m_records.count() - 2; i >= 0; i--) {
        CHBParameterArray parameters = m_records[i].parameters();
        releaseParameters(parameters);
        deleteParameters(parameters);
    }
    m_records.clear();
}

void CHBLogFuncPropDynamicArrayOfRecord::removeRecord(unsigned short tag)
{
    CHBParameterArray parameters;
    int index = indexOfTag(tag);
    if (index != -1) {
        parameters = m_records[index].m_parameters;
        releaseParameters(parameters);
        deleteParameters(parameters);
        CHBLogFuncEvent event(16);
        unsigned short device = this->device()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = index;
        event.m_12 = -1;
        notify(&event);
    }
}

void CHBLogFuncPropDynamicArrayOfRecord::readSTATUSMessage(CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadStatus);
    if (supports(SUPPORTS_STATUS)) {
        int valid = 1;
        int allValid = 1;
        int record = 0;
        int i = 0;
        int index;
        unsigned short tag = 0;
        unsigned char posY = 0;
        unsigned short recordTag = 0;
        CHBParameterArray parameters(0);
        if (stream->m_size < 3u) {
            sendError(OPTYPE_ERRORACK, ERROR_INVALID_LENGTH, CHBMessageStream());
            return;
        }
        readTag(stream, tag);
        stream->read(&posY, 1);
        if (tag == 0) {
            if (posY == 0) {
                int complete = 0;
                do {
                    if (!readTag(stream, recordTag))
                        break;
                    if (recordTag == 0xffff)
                        complete = 1;
                    index = indexOfTag(recordTag);
                    if (index == -1) {
                        parameters = createParameters(recordTag);
                        i = 1;
                        while (valid && i < parameters.count())
                            valid = parameters[i++]->validateStream(stream);
                        deleteParameters(parameters);
                    } else {
                        parameters = m_records[index].m_parameters;
                        i = 1;
                        while (valid && i < parameters.count())
                            valid = parameters[i++]->validateStream(stream);
                    }
                    if (!valid) {
                        allValid = 0;
                        trace.warning(msgValidateRecord, i, record);
                    }
                    record++;
                    if (!allValid)
                        break;
                } while (record < 0xffff);
                if (allValid) {
                    if (complete)
                        clear();
                    int size = record;
                    if (complete)
                        trace.info(msgReadComplete, record);
                    else
                        trace.info(msgReadBlock, record);
                    stream->m_position = 0;
                    readTag(stream, tag);
                    stream->read(&posY, 1);
                    for (record = 0; record < size; record++) {
                        if (readTag(stream, recordTag) != 2)
                            trace.error(msgTagError);
                        index = indexOfTag(recordTag);
                        if (index == -1) {
                            insertRecord(createParameters(recordTag), -1);
                            index = indexOfTag(recordTag);
                        }
                        const CHBParameterArray &stored = m_records[index].m_parameters;
                        parameters = stored;
                        for (i = 1; i < parameters.count(); i++) {
                            if (!parameters[i]->readFromStream(stream, 0))
                                trace.error(msgReadError, i);
                        }
                    }
                    CHBLogFuncEvent event(1);
                    unsigned short device = this->device()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = -1;
                    event.m_12 = -1;
                    notify(&event);
                } else {
                    switch (parameters[i - 1]->m_error) {
                    case PARAMETER_BAD_LENGTH:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, record);
                        break;
                    case PARAMETER_OUT_OF_RANGE:
                        sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, record);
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
        } else if (posY == 0) {
            if (!readTag(stream, recordTag))
                trace.error(msgTagError);
            index = indexOfTag(recordTag);
            if (index == -1) {
                parameters = createParameters(recordTag);
                i = 1;
                while (valid && i < parameters.count())
                    valid = parameters[i++]->validateStream(stream);
                deleteParameters(parameters);
            } else {
                parameters = m_records[index].m_parameters;
                i = 1;
                while (valid && i < parameters.count())
                    valid = parameters[i++]->validateStream(stream);
            }
            if (valid) {
                stream->m_position = 0;
                readTag(stream, tag);
                stream->read(&posY, 1);
                if (readTag(stream, recordTag) != 2)
                    trace.error(msgTagError);
                index = indexOfTag(recordTag);
                if (index == -1) {
                    insertRecord(createParameters(recordTag), -1);
                    index = indexOfTag(recordTag);
                }
                trace.info(msgReadRecord, recordTag);
                const CHBParameterArray &stored = m_records[index].m_parameters;
                parameters = stored;
                for (i = 1; i < parameters.count(); i++) {
                    if (!parameters[i]->readFromStream(stream, 0))
                        trace.error(msgReadError, i);
                }
                CHBLogFuncEvent event(1);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = index;
                event.m_12 = -1;
                notify(&event);
            } else {
                trace.warning(msgValidateParameter, i);
                switch (parameters[i - 1]->m_error) {
                case PARAMETER_BAD_LENGTH:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, 0);
                    break;
                case PARAMETER_OUT_OF_RANGE:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, 0);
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
            index = indexOfTag(tag);
            if (index == -1) {
                parameters = createParameters(recordTag);
                if (posY <= parameters.count() && posY != 0)
                    valid = parameters[posY - 1]->validateStream(stream);
                else
                    valid = 0;
                deleteParameters(parameters);
            } else {
                parameters = m_records[index].m_parameters;
                if (posY <= parameters.count() && posY != 0)
                    valid = parameters[posY - 1]->validateStream(stream);
                else
                    valid = 0;
            }
            if (valid) {
                stream->m_position = 0;
                readTag(stream, recordTag);
                stream->read(&posY, 1);
                index = indexOfTag(recordTag);
                if (index == -1) {
                    insertRecord(createParameters(recordTag), -1);
                    index = indexOfTag(recordTag);
                }
                const CHBParameterArray &stored = m_records[index].m_parameters;
                parameters = stored;
                trace.info(msgReadElement, recordTag, posY - 1);
                if (!parameters[posY - 1]->readFromStream(stream, 0))
                    trace.error(msgReadError, posY - 1);
                CHBLogFuncEvent event(1);
                unsigned short device = this->device()->address();
                event.m_device = device;
                event.m_functionId = m_functionId;
                event.m_8 = index;
                event.m_12 = posY - 1;
                notify(&event);
            } else {
                trace.warning(msgValidateElement, posY - 1);
                int error = PARAMETER_NOT_READ;
                if (posY != 0 && posY <= parameters.count())
                    error = parameters[posY - 1]->m_error;
                switch (error) {
                case PARAMETER_BAD_LENGTH:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, 0);
                    break;
                case PARAMETER_OUT_OF_RANGE:
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, 0);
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
    }
}

void CHBLogFuncPropDynamicArrayOfRecord::createEndRecord()
{
    CHBParameterArray parameters = createParameters(0xffff);
    CHBParameterRecord record(endTag, parameters);
    m_records.insert(0, 1, record);
}

void CHBLogFuncPropDynamicArrayOfRecord::insertRecord(CHBParameterArray parameters, int index)
{
    unsigned short tag = static_cast<CHBParaTag *>(parameters[0])->value();
    CHBParameterRecord record(tag, parameters);
    if (index == -1)
        m_records.insert(m_records.count() - 1, 1, record);
    else
        m_records.insert(index, 1, record);
}

CHBLogFuncPropDynamicArrayOfRecord::~CHBLogFuncPropDynamicArrayOfRecord()
{
    for (int i = m_records.count() - 1; i >= 0; i--) {
        CHBParameterArray parameters = m_records[i].parameters();
        releaseParameters(parameters);
        deleteParameters(parameters);
    }
}

CHBLogFuncPropDynamicArrayOfRecord::CHBLogFuncPropDynamicArrayOfRecord()
    : m_424(0), m_recordWidth(0), m_insertedTag(0), m_insertedIndex(0), m_inserting(0), m_deletedTag(0), m_526(0),
      m_deleting(0), m_532(0), m_tag(0), m_posY(0), m_537(0), m_emptySelected(0), m_544(0)
{
}

int CHBLogFuncPropDynamicArrayOfRecord::isComplete(unsigned short tag, CHBSelectedParameters selected)
{
    int result = 0;
    if (indexOfTag(tag) >= 0) {
        CHBParameterArray parameters = m_records[indexOfTag(tag)].parameters();
        int found = 0;
        for (int i = 1; i < parameters.count(); i++) {
            if (selected.indexOf(parameters[i]) >= 0)
                found++;
        }
        if (parameters.count() == found + 1)
            result = 1;
    }
    return result;
}

int CHBLogFuncPropDynamicArrayOfRecord::canCreateGETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanGet);
    if (supports(SUPPORTS_GET)) {
        if (m_getSelection.count() == 1) {
            result = 1;
            m_tag = m_getSelection.at(0).m_tag;
            m_posY = positionOf(m_tag, m_getSelection.parameter(0));
            trace.info(msgGetElement, m_tag, m_posY);
        } else {
            if (m_getSelection.count() == m_recordWidth - 1) {
                m_tag = m_getSelection.at(0).m_tag;
                m_posY = 0;
                trace.info(msgGetRecord, m_tag);
                result = isComplete(m_tag, m_getSelection);
            }
            if (!result) {
                int incomplete = 0;
                for (int i = 0; i < recordCount(); i++) {
                    if (isComplete(m_records[i].m_tag, m_getSelection))
                        result = incomplete ^ 1;
                    else
                        incomplete = 1;
                }
                if (result) {
                    m_emptySelected = 0;
                    m_tag = 0;
                    m_posY = 0;
                    trace.info(msgGetArray);
                }
            }
        }
    }
    return result;
}

int CHBLogFuncPropDynamicArrayOfRecord::canCreateSETGETMessage()
{
    CHBTrace trace(&traceCanSetGet);
    int result = 0;
    if (supports(SUPPORTS_SETGET)) {
        if (m_setSelection.count() == 0 && m_getSelection.count() == 0) {
            if (recordCount() == 1 && m_emptySelected) {
                result = 1;
                m_tag = 0;
                m_posY = 0;
                m_emptySelected = 0;
                trace.info(msgSetGetEmpty);
            }
        } else if (m_setSelection.count() == 1 && m_getSelection.count() == 1
            && m_setSelection.at(0).m_parameter == m_getSelection.at(0).m_parameter) {
            m_tag = m_setSelection.at(0).m_tag;
            m_posY = positionOf(m_tag, m_setSelection.parameter(0));
            trace.info(msgSetGetElement, m_tag, m_posY);
            result = 1;
        } else {
            if (m_setSelection.count() == m_recordWidth - 1) {
                m_tag = m_setSelection.at(0).m_tag;
                result = isComplete(m_tag, m_setSelection);
                if (result && m_getSelection.count() == m_recordWidth - 1) {
                    if (recordCount() == 2 && m_emptySelected) {
                        m_tag = 0;
                        m_posY = 0;
                        m_emptySelected = 0;
                    } else {
                        m_posY = 0;
                    }
                    trace.info(msgSetGetRecord, m_tag);
                } else {
                    result = 0;
                }
            }
            if (!result) {
                if (m_setSelection.count()) {
                    int incomplete = 0;
                    for (int i = 0; i < recordCount(); i++) {
                        unsigned short tag = m_records[i].m_tag;
                        int complete = isComplete(tag, m_setSelection) && isComplete(tag, m_getSelection);
                        if (complete)
                            result = incomplete ^ 1;
                        else
                            incomplete = 1;
                    }
                    if (result) {
                        m_emptySelected = 0;
                        m_tag = 0;
                        m_posY = 0;
                        trace.info(msgSetGetArray);
                    }
                }
            }
        }
    }
    return result;
}

int CHBLogFuncPropDynamicArrayOfRecord::canCreateSETMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanSet);
    if (supports(SUPPORTS_SET)) {
        if (m_setSelection.count() == 0) {
            if (recordCount() == 1 && m_emptySelected) {
                result = 1;
                m_tag = 0;
                m_posY = 0;
                m_emptySelected = 0;
                trace.info(msgSetEmpty);
            }
        } else if (m_setSelection.count() == 1) {
            result = 1;
            m_tag = m_setSelection.at(0).m_tag;
            m_posY = positionOf(m_tag, m_setSelection.parameter(0));
            trace.info(msgSetElement, m_tag, m_posY);
        } else {
            if (m_setSelection.count() == m_recordWidth - 1) {
                m_tag = m_setSelection.at(0).m_tag;
                result = isComplete(m_tag, m_setSelection);
                if (recordCount() == 2 && m_emptySelected) {
                    m_tag = 0;
                    m_posY = 0;
                    m_emptySelected = 0;
                } else {
                    m_posY = 0;
                }
                trace.info(msgSetRecord, m_tag);
            }
            if (!result) {
                int incomplete = 0;
                for (int i = 0; i < recordCount(); i++) {
                    if (isComplete(m_records[i].m_tag, m_setSelection))
                        result = incomplete ^ 1;
                    else
                        incomplete = 1;
                }
                if (result) {
                    m_emptySelected = 0;
                    m_tag = 0;
                    m_posY = 0;
                    trace.info(msgSetArray);
                }
            }
        }
    }
    return result;
}

int CHBLogFuncPropDynamicArrayOfRecord::sendAvailableMessage()
{
    CHBTrace trace(&traceSend);
    int result = 0;
    if (m_inserting && m_device && m_device->dynArrayIns()) {
        CHBMessageStream stream;
        writeRecords(&stream, m_insertedTag, 0);
        CHBParameterArray parameters = m_records[m_insertedIndex].parameters();
        releaseParameters(parameters);
        deleteParameters(parameters);
        unsigned short tag = m_insertedIndex != 0 ? tagAt(m_insertedIndex - 1) : 0;
        result = m_device->dynArrayIns()->start(this, m_functionId, tag, 1, &stream);
        trace.info(msgSendInsert, tag, m_insertedTag);
        m_setSelection.clear();
        m_inserting = 0;
    } else if (m_deleting && m_device && m_device->dynArrayDel()) {
        trace.info(msgSendDelete, m_deletedTag);
        result = m_device->dynArrayDel()->start(this, m_functionId, m_deletedTag, 1);
        m_deleting = 0;
    } else if (canCreateSETGETMessage()) {
        trace.info(msgSendSetGet);
        CHBMessageStream stream;
        writeSelection(&stream);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_SETGET;
        result = sendMessage(&stream, OPTYPE_SETGET);
        startResponseTimer();
        m_setSelection.clear();
        m_getSelection.clear();
    } else if (canCreateGETMessage()) {
        trace.info(msgSendGet);
        CHBMessageStream stream;
        stream.writeByte(m_tag >> 8);
        stream.writeByte(m_tag);
        stream.writeByte(m_posY);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_GET;
        result = sendMessage(&stream, OPTYPE_GET);
        startResponseTimer();
        startRetryTimer();
        m_getSelection.clear();
    } else if (canCreateSETMessage()) {
        trace.info(msgSendSet);
        CHBMessageStream stream;
        writeSelection(&stream);
        m_lastMessage = stream;
        m_lastOpType = OPTYPE_SET;
        result = sendMessage(&stream, OPTYPE_SET);
        m_setSelection.clear();
    } else if (canCreateDECMessage()) {
        if (m_decMask.count() > 0) {
            CHBMessageStream stream;
            stream.writeByte(m_tag >> 8);
            stream.writeByte(m_tag);
            stream.writeByte(m_posY);
            if (!m_decParams.at(0)->writeToStream(&stream))
                trace.error(msgDecError);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_DEC;
            result = sendMessage(&stream, OPTYPE_DEC);
            m_decMask.clear();
        }
    } else if (canCreateINCMessage()) {
        if (m_incMask.count() > 0) {
            CHBMessageStream stream;
            stream.writeByte(m_tag >> 8);
            stream.writeByte(m_tag);
            stream.writeByte(m_posY);
            if (!m_incParams.at(0)->writeToStream(&stream))
                trace.error(msgIncError);
            m_lastMessage = stream;
            m_lastOpType = OPTYPE_INC;
            result = sendMessage(&stream, OPTYPE_INC);
            m_incMask.clear();
        }
    }
    return result;
}
