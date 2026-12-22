/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN35CHBFunctionPropDynamicArrayOfRecordD0Ev=0x080a4c88 _ZN35CHBFunctionPropDynamicArrayOfRecordD1Ev=0x080a4d74 _ZN35CHBFunctionPropDynamicArrayOfRecordD2Ev=0x080a4e58 _ZN27CHBFunctionPropDynamicArrayD2Ev=0x080a7f14 _ZN10CHBTagListD1Ev=0x080624a4 _ZN19CHBParameterRecordsD1Ev=0x080a1810 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBFunctionEventC1Ei=0x0809a864 _ZN16CHBFunctionEventD1Ev=0x0809a928 _ZN18CHBParameterRecordC1Ev=0x080a17bc _ZN21CHBSelectedParametersC1ERKS_=0x080a5574 _ZN21CHBSelectedParametersD1Ev=0x080a4c70 _Znwj=0x0807e738 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 _ZN18CHBParameterRecordC1ERKtRK17CHBParameterArray=0x080a18d0 _ZN18CHBParameterRecordD1Ev=0x080a17d8 _ZN19CHBParameterRecordsC1Ev=0x080a17f0 _ZN21CHBSelectedParametersC1Ev=0x080a4f7c _ZN20CHBSelectedParameterC1ERKS_=0x080a4790 _ZN18CHBRecordInsertionC1Ev=0x080a7634 _ZN17CHBRecordDeletionC1Ev=0x080a746c _ZTV17CHBRecordDeletion=0x093da204 _ZN19CHBRecordInsertionsC1Ev=0x080a7834 _ZN18CHBRecordDeletionsC1Ev=0x080a78ac _ZN16CHBParameterListC1Ev=0x0809e100 _ZN10CHBTagListC1Ev=0x0806244c _ZN19CHBFunctionPropertyC2Ev=0x080a0594 _ZN27CHBFunctionPropDynamicArrayC2Ev=0x080a78c4 _ZTV27CHBFunctionPropDynamicArray=0x093da164 _ZN35CHBFunctionPropDynamicArrayOfRecordC2Ev=0x080a4f94 _ZTV35CHBFunctionPropDynamicArrayOfRecord=0x093d9690 */
#include "CHBFunctionPropDynamicArrayOfRecord.h"
#include "CHBParaTag.h"
#include "CHBParaStream.h"
#include "CHBTrace.h"

extern const char sourceFile[] __asm__("s_093d972c");
extern const unsigned char opTypeGet __asm__("d_093d9728");
extern const CHBTraceInfo traceSendAutoStatus __asm__("d_09a6bb30");
extern const CHBTraceInfo traceReadGet __asm__("d_09a6bb3c");
extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09a6bb60");
extern const char msgInvalidLength[] __asm__("s_093d9758");
extern const char msgAutoStatusForGet[] __asm__("s_093d9774");
extern const char msgAutoStatusNotSent[] __asm__("s_093d97a8");
extern const char msgStatusEmpty[] __asm__("s_093d9a04");
extern const char msgStatusElement[] __asm__("s_093d9a24");
extern const char msgStatusOneRecord[] __asm__("s_093d9a5c");
extern const char msgStatusRecord[] __asm__("s_093d9a84");
extern const char msgStatusArray[] __asm__("s_093d9ab0");
extern const char msgInitialErrorSent[] __asm__("s_093d9ae0");
extern const char msgAutoStatusSent[] __asm__("s_093d9b08");
extern const CHBTraceInfo traceFinishInsertion __asm__("d_09a6bb00");
extern const char msgInsertionFinished[] __asm__("s_093d9b34");
extern const char msgInsertionCanceled[] __asm__("s_093d9b58");
extern const CHBTraceInfo traceFinishDeletion __asm__("d_09a6baf4");
extern const CHBTraceInfo traceReadDeletion __asm__("d_09a6bb18");
extern const CHBTraceInfo traceReadInsertion __asm__("d_09a6bb24");
extern const CHBTraceInfo traceReadRecords __asm__("d_09a6bb78");
extern const char msgTagNotRead[] __asm__("s_093da23c");
extern const char msgParameterNotRead[] __asm__("s_093da254");
extern const char msgInsertionRead[] __asm__("s_093d9b74");
extern const char msgDeletionFinished[] __asm__("s_093d9be4");
extern const char msgDeletionCanceled[] __asm__("s_093d9c10");
extern const char msgDeletionRead[] __asm__("s_093d9d18");

static inline unsigned short tagOf(const CHBSelectedParameter &selected)
{
    return selected.m_tag;
}

static inline unsigned bytesLeft(const CHBMessageStream *stream)
{
    unsigned size = stream->m_size;
    unsigned position = stream->m_position;
    return size > position ? size - position : 0;
}

int hbThreadId() __asm__("FUN_08083014");

unsigned long long CHBFunctionPropDynamicArrayOfRecord::nextRequestId()
{
    unsigned thread = hbThreadId() << 16 | 0xffff;
    m_requestCount++;
    return (unsigned long long)thread << 32 | m_requestCount;
}

unsigned short CHBFunctionPropDynamicArrayOfRecord::tagAt(int index)
{
    unsigned short tag = 0;
    if (index >= 0 && index < m_records.count())
        tag = m_records.at(index).m_tag;
    return tag;
}

int CHBFunctionPropDynamicArrayOfRecord::addInserted(unsigned long long requestId, unsigned short tag)
{
    int added = 0;
    CHBRecordInsertion *insertion = this->insertion(requestId);
    if (insertion) {
        if (tag && insertion->indexOfTag(tag) == -1) {
            CHBParameterArray parameters = createParameters(tag);
            insertion->append(parameters);
            added = 1;
            insertion->m_count++;
        }
    }
    return added;
}

int CHBFunctionPropDynamicArrayOfRecord::indexOfTag(unsigned short tag)
{
    CHBParameterRecord record(tag, CHBParameterArray(0));
    return m_records.indexOf(record);
}

unsigned char CHBFunctionPropDynamicArrayOfRecord::positionOf(unsigned short tag, CHBParameter *parameter)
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

void CHBFunctionPropDynamicArrayOfRecord::beforeStatus()
{
    for (int i = 0; i < m_selected.count(); i++) {
        if (m_selected.at(i).m_parameter && m_selected.at(i).m_parameter->isChanged()) {
            m_228 = 1;
            break;
        }
    }
}

int CHBFunctionPropDynamicArrayOfRecord::hasTag(unsigned short tag, CHBSelectedParameters selected)
{
    int result = 0;
    for (int i = 0; i < selected.count(); i++) {
        if (tag == tagOf(selected.at(i))) {
            result = 1;
            break;
        }
    }
    return result;
}

CHBSelectedParameter::CHBSelectedParameter(const CHBSelectedParameter &other)
    : m_parameter(other.m_parameter), m_tag(other.m_tag)
{
}

void CHBFunctionPropDynamicArrayOfRecord::insertRecord(CHBParameterArray parameters, int index)
{
    unsigned short tag = static_cast<CHBParaTag *>(parameters[0])->value();
    CHBParameterRecord record(tag, parameters);
    if (index == -1)
        m_records.insert(m_records.count() - 1, 1, record);
    else
        m_records.insert(index, 1, record);
}

void CHBFunctionPropDynamicArrayOfRecord::collectTags()
{
    for (int i = 0; i < m_records.count(); i++) {
        unsigned short tag = m_records[i].m_tag;
        m_tags.append(tag);
    }
}

CHBFunctionPropDynamicArrayOfRecord::CHBFunctionPropDynamicArrayOfRecord()
    : m_416(0), m_480(0), m_482(0), m_483(0), m_484(0), m_488(1), m_requestCount(0), m_512(0)
{
}

int CHBFunctionPropDynamicArrayOfRecord::isComplete(unsigned short tag, CHBSelectedParameters selected)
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

unsigned long long CHBFunctionPropDynamicArrayOfRecord::requestInsert(int position)
{
    unsigned long long requestId = 0;
    CHBRecordInsertion *insertion = new CHBRecordInsertion;
    insertion->m_tag = tagAt(position);
    if (insertion->m_tag == 0xffff)
        insertion->m_tag = 0;
    insertion->m_count = 0;
    insertion->m_state = 1;
    requestId = nextRequestId();
    m_insertions.insert(requestId, insertion);
    return requestId;
}

unsigned long long CHBFunctionPropDynamicArrayOfRecord::requestDelete(int first, int count)
{
    unsigned long long requestId = 0;
    CHBRecordDeletion *deletion = new CHBRecordDeletion;
    deletion->m_tag = tagAt(first);
    deletion->m_count = count;
    deletion->m_state = 1;
    if (indexOfTag(tagAt(first)) != -1) {
        requestId = nextRequestId();
        m_deletions.insert(requestId, deletion);
    }
    return requestId;
}

int CHBFunctionPropDynamicArrayOfRecord::readTag(CHBMessageStream *stream, unsigned short &tag)
{
    unsigned char bytes[2];
    int count = stream->read(bytes, 2);
    unsigned char *next = bytes;
    unsigned short value = *next++ << 8;
    value |= *next;
    tag = value;
    return count;
}

CHBRecordDeletion::CHBRecordDeletion()
    : m_state(0), m_tag(0), m_count(0), m_complete(1)
{
}

int CHBRecordInsertion::indexOfTag(unsigned short tag)
{
    CHBParameterRecord record(tag, CHBParameterArray(0));
    return m_records.indexOf(record);
}

void CHBFunctionPropDynamicArrayOfRecord::deleteParameters(CHBParameterArray parameters)
{
    for (int i = parameters.count() - 1; i >= 0; i--) {
        CHBParameter *parameter = parameters[i];
        parameters.remove(i, i);
        delete parameter;
    }
}

CHBFunctionPropDynamicArray::CHBFunctionPropDynamicArray()
    : m_232(1), m_300(0), m_304(0), m_308(0)
{
}

void CHBRecordInsertion::deleteRecords()
{
    for (int i = m_records.count() - 1; i >= 0; i--) {
        CHBParameterArray parameters = m_records[i].parameters();
        m_records.remove(m_records[i]);
        for (int j = parameters.count() - 1; j >= 0; j--) {
            CHBParameter *parameter = parameters[j];
            parameters.remove(parameter);
            delete parameter;
        }
    }
}

void CHBFunctionPropDynamicArrayOfRecord::readDECMessage(CHBMessageStream *stream, int receiver)
{
    unsigned short tag = 0;
    unsigned char posY = 0;
    unsigned char skipped;
    if (supports(SUPPORTS_DEC)) {
        if (stream->m_size < 3u) {
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_DEC, receiver);
            return;
        }
        readTag(stream, tag);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_396.at(0);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (parameter) {
            if (parameter->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&skipped, 1);
                stream->read(&skipped, 1);
                stream->read(&skipped, 1);
                if (parameter->readFromStream(stream, 0)) {
                    CHBFunctionEvent event(OPTYPE_DEC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = recordIndex(tag);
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

void CHBFunctionPropDynamicArrayOfRecord::readINCMessage(CHBMessageStream *stream, int receiver)
{
    unsigned short tag = 0;
    unsigned char posY = 0;
    unsigned char skipped;
    if (supports(SUPPORTS_INC)) {
        if (stream->m_size < 3u) {
            sendOpTypeError(ERROR_INVALID_LENGTH, OPTYPE_INC, receiver);
            return;
        }
        readTag(stream, tag);
        stream->read(&posY, 1);
        CHBParameter *parameter = m_376.at(0);
        unsigned start = stream->m_size - bytesLeft(stream);
        if (parameter) {
            if (parameter->validateStream(stream)) {
                stream->m_position = 0;
                stream->read(&skipped, 1);
                stream->read(&skipped, 1);
                stream->read(&skipped, 1);
                if (parameter->readFromStream(stream, 0)) {
                    CHBFunctionEvent event(OPTYPE_INC);
                    unsigned short device = block()->address();
                    event.m_device = device;
                    event.m_functionId = m_functionId;
                    event.m_8 = recordIndex(tag);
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

CHBParameter *CHBFunctionPropDynamicArrayOfRecord::insertedTag(unsigned long long requestId, int index, int position, unsigned short &tag)
{
    CHBParameter *parameter = 0;
    CHBParameterRecord record;
    CHBRecordInsertion *insertion = this->insertion(requestId);
    if (insertion && insertion->m_state) {
        if (index != -1 && index < insertion->m_records.count()) {
            record = insertion->m_records[index];
            CHBParameterArray parameters = record.parameters();
            tag = record.m_tag;
            parameter = parameters[position];
        }
    }
    return parameter;
}

void CHBFunctionPropDynamicArrayOfRecord::collectSelectedTags()
{
    for (int i = 0; i < m_records.count(); i++) {
        unsigned short tag = m_records[i].m_tag;
        if (m_512) {
            if (hasTag(tag, m_selected))
                m_tags.append(tag);
        } else if (tag != 0xffff) {
            m_tags.append(tag);
        }
    }
}

void CHBFunctionPropDynamicArrayOfRecord::readInsertion(unsigned long long requestId, unsigned short tag,
                                                        unsigned short quantity, CHBMessageStream *stream)
{
    CHBTrace trace(&traceReadInsertion);
    CHBRecordInsertion *insertion = new CHBRecordInsertion;
    insertion->m_tag = tag;
    insertion->m_count = quantity;
    if (tag == 0 || indexOfTag(tag) != -1 || m_records.count() == 1) {
        if (readRecords(stream, insertion)) {
            m_insertions.insert(requestId, insertion);
            trace.info(msgInsertionRead, tag, quantity);
            CHBFunctionEvent event(19);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_requestId = requestId;
            event.m_count = quantity;
            event.m_30 = tag;
            notify(&event);
        }
    }
}

int CHBFunctionPropDynamicArrayOfRecord::finishDeletion(unsigned long long requestId, int successful)
{
    int finished = 0;
    CHBTrace trace(&traceFinishDeletion);
    if (!(m_300 || m_304) || m_308 == 0) {
        CHBRecordDeletion *deletion = this->deletion(requestId);
        if (deletion) {
            m_304 = 1;
            if (deletion->m_state)
                m_308 = 0;
            else
                m_308 = requestId;
            if (successful) {
                unsigned short tag = deletion->m_tag;
                int index = 0;
                if (tag)
                    index = indexOfTag(tag);
                if (deletion->m_count) {
                    if (index != -1) {
                        int last;
                        if (deletion->m_count == 0xffff || deletion->m_count + index >= m_records.count() - 1)
                            last = m_records.count() - 2;
                        else
                            last = deletion->m_count + index - 1;
                        for (int i = last; i >= index; i--) {
                            CHBParameterArray parameters = m_records[i].parameters();
                            removeRecord(parameters);
                            deleteParameters(parameters);
                        }
                        finished = 1;
                    }
                } else {
                    finished = 1;
                }
                m_records.clear();
                trace.info(msgDeletionFinished);
                m_196 = 1;
                if (deletion->m_state) {
                    m_deletions.remove(requestId);
                    delete deletion;
                }
            } else {
                trace.info(msgDeletionCanceled);
                if (deletion->m_state)
                    m_304 = 0;
                m_deletions.remove(requestId);
                delete deletion;
                finished = 1;
            }
        }
    }
    return finished;
}

void CHBFunctionPropDynamicArrayOfRecord::readDeletion(unsigned long long requestId, unsigned short tag,
                                                       unsigned short quantity, int complete)
{
    CHBTrace trace(&traceReadDeletion);
    if (indexOfTag(tag) != -1) {
        CHBRecordDeletion *deletion = new CHBRecordDeletion;
        deletion->m_tag = tag;
        deletion->m_count = quantity;
        deletion->m_complete = complete;
        m_deletions.insert(requestId, deletion);
        trace.info(msgDeletionRead);
        CHBFunctionEvent event(20);
        unsigned short device = block()->address();
        event.m_device = device;
        event.m_functionId = m_functionId;
        event.m_8 = -1;
        event.m_12 = -1;
        event.m_count = quantity;
        event.m_30 = tag;
        event.m_requestId = requestId;
        notify(&event);
    } else {
        m_304 = 1;
        m_308 = requestId;
        send();
    }
}

void CHBFunctionPropDynamicArrayOfRecord::createEndRecord()
{
    CHBParameterArray parameters = createParameters(0xffff);
    CHBParameterRecord record(0xffff, parameters);
    for (int i = 0; i < parameters.count(); i++) {
        CHBParameter *parameter = parameters[i];
        if (parameter->type() == 6) {
            CHBMessageStream stream;
            for (unsigned char j = 0; j < static_cast<CHBParaStream *>(parameter)->maxLength(); j++)
                stream.writeByte(0);
            static_cast<CHBParaStream *>(parameter)->setValue(stream);
        }
    }
    m_records.insert(0, 1, record);
}

CHBFunctionPropDynamicArrayOfRecord::~CHBFunctionPropDynamicArrayOfRecord()
{
    for (int i = m_records.count() - 1; i >= 0; i--) {
        CHBParameterArray parameters = m_records[i].parameters();
        removeRecord(parameters);
        deleteParameters(parameters);
    }
    deleteSessions();
}

int CHBFunctionPropDynamicArrayOfRecord::canCreateSTATUSMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateStatus);
    if (supports(4096)) {
        if (m_selected.count() == 0) {
            if (recordCount() == 1 && m_484) {
                result = 1;
                m_480 = 0;
                m_482 = 0;
                m_484 = 0;
                m_196 = 1;
                trace.info(msgStatusEmpty);
            }
        } else if (m_selected.count() == 1) {
            result = 1;
            m_480 = m_selected.at(0).m_tag;
            m_482 = positionOf(m_480, m_selected.parameter(0));
            trace.info(msgStatusElement, m_480, m_482);
        } else {
            if (m_selected.count() == m_232 - 1) {
                m_480 = m_selected.at(0).m_tag;
                result = isComplete(m_480, m_selected);
                if (recordCount() == 2 && m_484) {
                    m_480 = 0;
                    m_482 = 0;
                    m_484 = 0;
                    m_196 = 1;
                    trace.info(msgStatusOneRecord);
                } else {
                    trace.info(msgStatusRecord, m_480);
                    m_482 = 0;
                }
            }
            if (!result) {
                int incomplete = 0;
                for (int i = 0; i < recordCount(); i++) {
                    unsigned short tag = m_records[i].m_tag;
                    if (m_512) {
                        if (hasTag(tag, m_selected)) {
                            m_tags.append(tag);
                            result = 1;
                        }
                    } else if (isComplete(tag, m_selected)) {
                        m_tags.append(tag);
                        result = incomplete ^ 1;
                    } else {
                        incomplete = 1;
                    }
                }
                if (result) {
                    m_484 = 0;
                    m_480 = 0;
                    m_482 = 0;
                    m_196 = 1;
                    trace.info(msgStatusArray, recordCount());
                }
            }
        }
    }
    return result;
}

void CHBFunctionPropDynamicArrayOfRecord::readGETMessage(CHBMessageStream *stream, int receiver)
{
    CHBTrace trace(&traceReadGet);
    unsigned short tag = 0;
    unsigned char posY = 0;
    if (supports(SUPPORTS_GET)) {
        if (stream->m_size != 3) {
            trace.error(msgInvalidLength);
            if (m_repliesToSender) {
                CHBMessageStream info;
                sendError(ERROR_INVALID_LENGTH, info, receiver);
                return;
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
                return;
            }
        }
        readTag(stream, tag);
        stream->read(&posY, 1);
        bool valid = posY < m_232;
        if (valid && m_autoStatus) {
            trace.info(msgAutoStatusForGet, tag, posY);
            if (!sendAutoStatusAt(receiver, 1, tag, posY))
                trace.info(msgAutoStatusNotSent);
        } else if (indexOfTag(tag) != -1 && valid) {
            CHBFunctionEvent event(OPTYPE_GET);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = recordIndex(tag);
            event.m_12 = posY - 1;
            event.m_receiver = receiver;
            notify(&event);
        } else if (tag == 0 && valid) {
            CHBFunctionEvent event(OPTYPE_GET);
            unsigned short device = block()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_receiver = receiver;
            notify(&event);
        } else if (tag != 0 && indexOfTag(tag) == -1) {
            if (m_repliesToSender) {
                CHBMessageStream info;
                unsigned char position = 1;
                info.writeByte(position);
                info.writeByte(tag >> 8);
                info.writeByte(tag);
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        } else {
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
        }
    } else {
        if (m_repliesToSender) {
            CHBMessageStream info;
            info.writeByte(opTypeGet);
            sendError(ERROR_OPTYPE_NOT_AVAILABLE, info, receiver);
        } else {
            storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet);
            sendStoredError(OPTYPE_ERROR, receiver);
        }
    }
}

int CHBFunctionPropDynamicArrayOfRecord::sendAutoStatusAt(int receiver, int single, unsigned short tag, unsigned char posY)
{
    CHBTrace trace(&traceSendAutoStatus);
    int result = 0;
    if (!m_block) {
        hbAssertFailed(1819, sourceFile);
    } else if (isErrorPending() && !single) {
        trace.info(msgInitialErrorSent);
        sendError(m_pendingErrorCode, m_pendingErrorInfo, receiver);
        m_errorPending = 1;
        result = 1;
    } else if (m_196) {
        int fblock = m_block->m_fblockId;
        int instance = m_block->m_instanceId;
        CHBMessageStream stream;
        if (tag == 0 || indexOfTag(tag) != -1) {
            m_480 = tag;
            m_482 = posY;
            trace.info(msgAutoStatusSent, tag, posY);
            if (tag == 0)
                collectTags();
            writeStatus(&stream);
            unsigned short length = stream.m_size;
            MOSTHeader header(static_cast<unsigned short>(receiver), fblock, instance, m_functionId, OPTYPE_STATUS, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, m_priority, m_retries));
            event->post(currentThread(), queueAddress(static_cast<unsigned>(receiver) >> 16));
            result = 1;
        } else {
            if (m_repliesToSender) {
                CHBMessageStream info;
                unsigned char position = 1;
                info.writeByte(position);
                info.writeByte(tag >> 8);
                info.writeByte(tag);
                sendError(ERROR_WRONG_PARAMETER, info, receiver);
            } else {
                storeError(ERROR_FUNCTION_SPECIFIC, opTypeGet, &stream);
                sendStoredError(OPTYPE_ERROR, receiver);
            }
        }
    } else if (single) {
        sendStoredError(16, receiver);
    }
    return result;
}

int CHBFunctionPropDynamicArrayOfRecord::readRecords(CHBMessageStream *stream, CHBRecordInsertion *insertion)
{
    CHBTrace trace(&traceReadRecords);
    int successful = 1;
    int count = 0;
    int valid = 1;
    bool allValid = true;
    unsigned short tag = 0;
    CHBParameterArray parameters(0);
    if (insertion) {
        for (; allValid && count < 0xffff; count++) {
            if (!readTag(stream, tag))
                break;
            parameters = createParameters(tag);
            for (int i = 1; valid && i < parameters.count(); i++)
                valid = parameters[i]->validateStream(stream);
            deleteParameters(parameters);
            if (!valid)
                allValid = false;
        }
        if (allValid) {
            int first = 0;
            stream->m_position = first;
            if (first < count) do {
                if (!readTag(stream, tag))
                    trace.error(msgTagNotRead);
                parameters = createParameters(tag);
                for (int j = 1; j < parameters.count(); j++) {
                    if (!parameters[j]->readFromStream(stream, 1))
                        trace.error(msgParameterNotRead, j);
                }
                insertion->append(parameters);
            } while (--count);
        } else {
            successful = 0;
        }
    }
    return successful;
}

void CHBFunctionPropDynamicArray::deleteSessions()
{
    for (int i = m_insertions.count() - 1; i >= 0; i--) {
        CHBRecordInsertion *insertion = m_insertions.at(i).m_insertion;
        m_insertions.remove(m_insertions.at(i).m_requestId);
        insertion->deleteRecords();
        delete insertion;
    }
    for (int i = m_deletions.count() - 1; i >= 0; i--) {
        CHBRecordDeletion *deletion = m_deletions.at(i).m_deletion;
        m_deletions.remove(m_deletions.at(i).m_requestId);
        delete deletion;
    }
}

int CHBFunctionPropDynamicArrayOfRecord::finishInsertion(unsigned long long requestId, int successful)
{
    int finished = 0;
    CHBTrace trace(&traceFinishInsertion);
    if (!(m_300 || m_304) || m_308 == 0) {
        CHBRecordInsertion *insertion = this->insertion(requestId);
        if (insertion) {
            m_300 = 1;
            if (insertion->m_state)
                m_308 = 0;
            else
                m_308 = requestId;
            if (successful) {
                int index = indexOfTag(insertion->m_tag);
                if (index == -1)
                    index = m_records.count() - 1;
                else
                    index++;
                if (insertion->m_tag == 0)
                    index = 0;
                for (int i = 0; i < insertion->m_records.count(); i++) {
                    CHBParameterArray parameters = insertion->m_records[i].parameters();
                    int existing = indexOfTag(insertion->m_records[i].m_tag);
                    if (existing != -1) {
                        CHBParameterArray replaced = m_records[existing].parameters();
                        removeRecord(replaced);
                        deleteParameters(replaced);
                        if (existing < index)
                            index--;
                    }
                    insertRecord(parameters, index);
                    index++;
                }
                trace.info(msgInsertionFinished);
                m_196 = 1;
                if (insertion->m_state) {
                    m_insertions.remove(requestId);
                    delete insertion;
                }
                finished = 1;
            } else {
                trace.info(msgInsertionCanceled);
                if (insertion->m_state)
                    m_300 = 0;
                m_insertions.remove(requestId);
                insertion->deleteRecords();
                delete insertion;
                finished = 1;
            }
            finished = 1;
        }
    }
    return finished;
}
