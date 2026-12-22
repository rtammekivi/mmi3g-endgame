/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN28CHBFunctionPropArrayOfRecordC1Ev=0x080a8040 _ZTV28CHBFunctionPropArrayOfRecord=0x093da2cc _ZN19CHBFunctionPropertyC2Ev=0x080a0594 _ZN16CHBParameterListC1Ev=0x0809e100 */
#include "CHBFunctionPropArrayOfRecord.h"

CHBFunctionPropArrayOfRecord::CHBFunctionPropArrayOfRecord() : m_maxSize(0), m_recordSize(1), m_234(0), m_336(0), m_337(0), m_size(0), m_sizeSet(0)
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
