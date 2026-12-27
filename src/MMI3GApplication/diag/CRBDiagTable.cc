/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagTable9onConnectEiiP15CDiagParameters=0x093ae840 _ZN12CRBDiagTable10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093ae53c _ZN7CHBListIsEixEi=0x0806b67c _ZN7CHBListIsE6appendERKs=0x08064768 _ZN7CHBListIcEixEi=0x08085ef4 _ZN7CHBListIcE6appendERKc=0x08066ae0 _ZN7CHBListIiEixEi=0x0806baf8 _ZN7CHBListIiE6appendERKi=0x0806bec8 */
#include "CRBDiagTable.h"
#include "diagConvert.h"
#include "diagScale.h"

extern const char textIsAvailableNoInput[] __asm__("s_09a2562c");
extern const char textGetBitsNoInput[] __asm__("s_09a25658");
extern const char textMapNoInput[] __asm__("s_09a25688");
extern const char textIfNoInput[] __asm__("s_09a256ac");
extern const char textSetColumnNoParameter[] __asm__("s_09a256d8");
extern const char textSetRowNoParameter[] __asm__("s_09a25700");
extern const char textNoFunction[] __asm__("s_09a25728");

int CRBDiagTable::get(CDiagParameters **result)
{
    unsigned count;
    unsigned value;
    unsigned short page = 0;
    *result = createParameters(0, 0);
    while (getCell(&value, 0, page)) {
        count = 1;
        if (m_columnCount > 1)
            getCell(&count, 1, page);
        for (unsigned short i = 0; i < count; i++)
            diagAppend(value, 0, result);
        page++;
    }
    return ResultOutput;
}

int CRBDiagTable::isAvailable(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    unsigned last = 0;
    unsigned first;
    int page = 0;
    if (!values || !values->valueCount())
        return error(3596, textIsAvailableNoInput);
    unsigned value = values->int32(0);
    while (getCell(&first, 0, page)) {
        if (m_columnCount > 1)
            getCell(&last, 1, page);
        if (!last) {
            if (first == value) {
                *result = values->clone();
                return ResultOutput;
            }
        } else if (first <= value && value <= last) {
            *result = values->clone();
            return ResultOutput;
        }
        page++;
    }
    *result = values->clone();
    sendOutput(FunctionDenial, m_factory, execInfo, *result);
    return ResultNone;
}

int CRBDiagTable::getBits(CDiagParameters *values, CDiagParameters **result)
{
    unsigned size;
    unsigned position;
    unsigned char shift = 0;
    int page = 0;
    unsigned bits = 0;
    if (!values || !values->valueCount())
        return error(3599, textGetBitsNoInput);
    unsigned value = values->int32(0);
    while (getCell(&position, 0, page)) {
        size = 1;
        if (m_columnCount > 1) {
            getCell(&size, 1, page);
            if (!size)
                size = 1;
        }
        unsigned mask = 0;
        for (unsigned short i = 0; i < size; i++)
            mask = (mask << 1) + 1;
        bits |= ((value >> position) & mask) << shift;
        shift += size;
        page++;
    }
    *result = createParameters(0, 0);
    (*result)->append(bits);
    return ResultOutput;
}

int CRBDiagTable::setPosition(CDiagParameters *values, int index, CDiagParameters **result)
{
    int from = 0;
    if (!values)
        return ResultOutput;
    short count = values->valueCount();
    short position;
    short page;
    if (isPositionOpen(index)) {
        if (!count)
            return ResultNone;
        position = values->int32(0);
        page = values->int32(1);
        from = 2;
    } else {
        position = m_positions[index] >> 16;
        page = m_positions[index];
    }
    if (m_cells) {
        int cell = m_rowCount * m_columnCount * page + position;
        if (cell < m_cellCount) {
            int *to = m_cells + cell;
            *to = values->int32(from);
        }
    }
    *result = values->clone();
    return ResultOutput;
}

int CRBDiagTable::setColumn(CDiagParameters *values, int index, CDiagParameters **result)
{
    int column;
    short from = 0;
    if (!values)
        return ResultOutput;
    short count = values->valueCount();
    if (isColumnOpen(index)) {
        if (!count)
            return error(3589, textSetColumnNoParameter);
        column = (short)values->int32(0);
        from = 1;
    } else
        column = (unsigned char)m_columns[index];
    short page = 0;
    for (short i = from; i < count; page++, i++) {
        if (!m_cells)
            break;
        int cell = m_rowCount * m_columnCount * page;
        if (cell >= m_cellCount)
            break;
        int *to = m_cells + (cell + column);
        *to = values->int32(i);
    }
    *result = values->clone();
    return ResultOutput;
}

int CRBDiagTable::setRow(CDiagParameters *values, int index, CDiagParameters **result)
{
    int row;
    short from = 0;
    if (!values)
        return ResultOutput;
    short count = values->valueCount();
    if (isRowOpen(index)) {
        if (!count)
            return error(3586, textSetRowNoParameter);
        row = (short)values->int32(0);
        from = 1;
    } else
        row = m_rows[index];
    short column = 0;
    for (short i = from; i < count; column++, i++) {
        if (!m_cells)
            break;
        int cell = m_rowCount * m_columnCount * row + column;
        if (cell >= m_cellCount)
            break;
        int *to = m_cells + cell;
        *to = values->int32(i);
    }
    *result = values->clone();
    return ResultOutput;
}

int CRBDiagTable::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionMap: {
        CRBDiagExecInfo *execInfo = input->execInfo();
        return map(execInfo, input->values(), result, 0, 0);
    }
    case FunctionMapReverse: {
        CRBDiagExecInfo *execInfo = input->execInfo();
        return map(execInfo, input->values(), result, 0, 1);
    }
    case FunctionMapUnsigned: {
        CRBDiagExecInfo *execInfo = input->execInfo();
        return map(execInfo, input->values(), result, 1, 0);
    }
    case FunctionMapUnsignedReverse: {
        CRBDiagExecInfo *execInfo = input->execInfo();
        return map(execInfo, input->values(), result, 1, 1);
    }
    case FunctionIsAvailable: {
        CDiagParameters *values = input->values();
        return isAvailable(input->execInfo(), values, result);
    }
    case FunctionGet:
        return get(result);
    case FunctionGetFirst:
        return mapFirst(input->execInfo(), result);
    case FunctionGetNext:
        return mapNext(input->execInfo(), result, 0);
    case FunctionIf: {
        CDiagParameters *values = input->values();
        return select(input->execInfo(), values, result);
    }
    case FunctionGetBits:
        return getBits(input->values(), result);
    case FunctionCheckParameters: {
        CDiagParameters *values = input->values();
        return checkParameters(input->execInfo(), values, result);
    }
    case FunctionCheckText: {
        CDiagParameters *values = input->values();
        return checkText(input->execInfo(), values, result);
    }
    case FunctionSetRow: {
        int index = input->channel();
        return setRow(input->values(), index, result);
    }
    case FunctionSetColumn: {
        int index = input->channel();
        return setColumn(input->values(), index, result);
    }
    case FunctionSetPosition: {
        int index = input->channel();
        return setPosition(input->values(), index, result);
    }
    default:
        return error(3585, textNoFunction);
    }
}

void CRBDiagTable::onConnect(int function, int index, CDiagParameters *values)
{
    if (!values)
        return;
    if (function == FunctionSetRow) {
        short row = values->int32(0);
        for (short i = m_rows.count(); i <= index; i++)
            m_rows.append(-1);
        m_rows[index] = row;
    } else if (function == FunctionSetColumn) {
        short column = values->int32(0);
        for (short i = m_columns.count(); i <= index; i++)
            m_columns.append(-1);
        m_columns[index] = column;
    } else if (function == FunctionSetPosition) {
        short position = values->int32(0);
        for (short i = m_positions.count(); i <= index; i++)
            m_positions.append(0xffff);
        m_positions[index] = position;
    }
}

int CRBDiagTable::checkParameters(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    unsigned first;
    unsigned last;
    unsigned short index = 0;
    int failed = 0;
    if (!getCell(&first, 0, 1))
        return ResultOutput;
    if (!values || !values->valueCount()) {
        sendOutput(FunctionDenial, m_factory, execInfo, *result);
        return ResultNone;
    }
    while (getCell(&first, 0, index)) {
        last = 0;
        if (m_columnCount > 1)
            getCell(&last, 1, index);
        unsigned value = values->int32(index);
        if (!last) {
            if (value != first)
                failed = 1;
        } else if (first > value || value > last) {
            failed = 1;
        }
        if (failed == 1) {
            sendOutput(FunctionDenial, m_factory, execInfo, 0);
            return ResultNone;
        }
        index++;
    }
    *result = values->clone();
    return ResultOutput;
}

int CRBDiagTable::mapNext(CRBDiagExecInfo *execInfo, CDiagParameters **result, int isFirst)
{
    unsigned range[2] = { 0, 0 };
    if (!getCell(&range[0], 0, m_page)) {
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    if (m_columnCount > 1)
        getCell(&range[1], 1, m_page);
    if (isFirst == 1)
        m_position = range[0];
    else {
        m_position++;
        if (m_position > range[1]) {
            m_page++;
            if (!getCell(&m_position, 0, m_page)) {
                sendOutput(FunctionDenial, m_factory, execInfo, 0);
                return ResultNone;
            }
        }
    }
    *result = createParameters(0, 0);
    (*result)->append(m_position);
    unsigned value;
    if (getCell(&value, 1, 0, m_page))
        (*result)->append(value);
    return ResultOutput;
}

int CRBDiagTable::map(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result, int isUnsigned,
                      int isReverse)
{
    unsigned fromLow = 0;
    unsigned fromHigh = 0;
    unsigned toLow = 0;
    unsigned toHigh = 0;
    unsigned mapped = 0;
    int page = 0;
    int found = 0;
    if (!values || !values->valueCount())
        return error(3597, textMapNoInput);
    unsigned value = values->int32(0);
    if (m_rowCount == 1) {
        *result = values->clone();
        return ResultOutput;
    }
    *result = createParameters(0, 0);
    while (getCell(&fromLow, 0, page)) {
        if (m_columnCount > 1)
            getCell(&fromHigh, 1, page);
        if (m_rowCount > 1) {
            if (m_columnCount > 1) {
                getCell(&toLow, 2, page);
                getCell(&toHigh, 3, page);
            } else {
                getCell(&toLow, 1, page);
                toHigh = toLow;
                fromHigh = fromLow;
            }
        }
        if (fromHigh >= fromLow) {
            if (fromLow <= value && value <= fromHigh)
                found = 1;
        } else if (fromHigh <= value && value <= fromLow) {
            found = 1;
        }
        if (found == 1) {
            if (isUnsigned == 1 && !isReverse)
                mapped = diagScale(value, fromLow, fromHigh, toLow, toHigh);
            else if (!isUnsigned && !isReverse)
                mapped = diagScale((int)value, (int)fromLow, (int)fromHigh, (int)toLow, (int)toHigh);
            else if (isUnsigned == 1 && isReverse == 1)
                mapped = diagScale(value, toLow, toHigh, fromLow, fromHigh);
            else {
                int isSigned = !isUnsigned;
                if (isSigned && isReverse == 1)
                    mapped = diagScale((int)value, (int)toLow, (int)toHigh, (int)fromLow, (int)fromHigh);
            }
            (*result)->append(mapped);
            return ResultOutput;
        }
        page++;
    }
    sendOutput(FunctionDenial, m_factory, execInfo, 0);
    return ResultNone;
}

int CRBDiagTable::select(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    unsigned last;
    unsigned first;
    int page;
    int found = 0;
    if (!values || !values->valueCount())
        return error(3598, textIfNoInput);
    unsigned value = values->int32(0);
    *result = values->clone();
    page = 0;
    while (getCell(&first, 0, page)) {
        last = 0;
        if (m_columnCount > 1)
            getCell(&last, 1, page);
        if (value == first || (first <= value && value <= last))
            found = 1;
        if (found == 1) {
            if ((*result)->valueCount() == 1) {
                delete *result;
                *result = 0;
            } else {
                (*result)->clip(1, -1);
            }
            switch (page) {
            case 0:
                return ResultOutput;
            case 1:
                sendOutput(FunctionElseIf1, m_factory, execInfo, *result);
                return ResultNone;
            case 2:
                sendOutput(FunctionElseIf2, m_factory, execInfo, *result);
                return ResultNone;
            case 3:
                sendOutput(FunctionElseIf3, m_factory, execInfo, *result);
                return ResultNone;
            case 4:
                sendOutput(FunctionElseIf4, m_factory, execInfo, *result);
                return ResultNone;
            default:
                sendOutput(FunctionElseIf5, m_factory, execInfo, *result);
                return ResultNone;
            }
        }
        page++;
    }
    *result = values->clone();
    sendOutput(FunctionDenial, m_factory, execInfo, *result);
    if ((*result)->valueCount() == 1) {
        delete *result;
        *result = 0;
    } else {
        (*result)->clip(1, -1);
    }
    sendOutput(FunctionElse, m_factory, execInfo, *result);
    return ResultNone;
}
