/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN17CHBParameterArrayC1ERKS_=0x080994dc _ZN17CHBParameterArrayD1Ev=0x08099528 _ZN18CHBParameterRecordC1ERKtRK17CHBParameterArray=0x080a18d0 _ZN18CHBParameterRecordD1Ev=0x080a17d8 _ZN19CHBParameterRecordsC1Ev=0x080a17f0 _ZN21CHBSelectedParametersC1Ev=0x080a4f7c _ZN20CHBSelectedParameterC1ERKS_=0x080a4790 _ZN18CHBRecordInsertionC1Ev=0x080a7634 _ZN17CHBRecordDeletionC1Ev=0x080a746c _ZTV17CHBRecordDeletion=0x093da204 _ZN19CHBRecordInsertionsC1Ev=0x080a7834 _ZN18CHBRecordDeletionsC1Ev=0x080a78ac _ZN16CHBParameterListC1Ev=0x0809e100 _ZN10CHBTagListC1Ev=0x0806244c _ZN19CHBFunctionPropertyC2Ev=0x080a0594 _ZN27CHBFunctionPropDynamicArrayC2Ev=0x080a78c4 _ZTV27CHBFunctionPropDynamicArray=0x093da164 _ZN35CHBFunctionPropDynamicArrayOfRecordC2Ev=0x080a4f94 _ZTV35CHBFunctionPropDynamicArrayOfRecord=0x093d9690 */
#include "CHBFunctionPropDynamicArrayOfRecord.h"
#include "CHBParaTag.h"

static inline unsigned short tagOf(const CHBSelectedParameter &selected)
{
    return selected.m_tag;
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
