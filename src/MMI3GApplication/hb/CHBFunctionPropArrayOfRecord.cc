/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN28CHBFunctionPropArrayOfRecord11writeParamsEP16CHBMessageStreamP16CHBParameterList=0x080a8618 _ZN28CHBFunctionPropArrayOfRecordC1Ev=0x080a8040 _ZTV28CHBFunctionPropArrayOfRecord=0x093da2cc _ZN19CHBFunctionPropertyC2Ev=0x080a0594 _ZN16CHBParameterListC1Ev=0x0809e100 */
#include "CHBFunctionPropArrayOfRecord.h"

extern const CHBTraceInfo traceWriteParams __asm__("d_09a6bb84");
extern const char msgWriteError[] __asm__("s_093da464");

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
