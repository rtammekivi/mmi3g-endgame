/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c __sdivsi3_i4=0x08048e3c _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _ZN7CHBListIsEixEi=0x0806b67c _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CRBDiagPass.h"
#include "diagConvert.h"

int CRBDiagPass::clear(CRBDiagExecInfo *execInfo, CDiagParameters **result)
{
    delete m_values;
    m_values = createParameters(0, 0);
    if (m_values)
        *result = m_values->clone();
    m_received = 0;
    return ResultOutput;
}

int CRBDiagPass::getNext(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    m_position++;
    if (!m_values || m_position >= m_values->valueCount()) {
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    *result = createParameters(0, 0);
    (*result)->append((unsigned)m_values->int32(m_position));
    return ResultOutput;
}

int CRBDiagPass::getFirst(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    if (!m_values || !m_values->valueCount()) {
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    *result = createParameters(0, 0);
    m_position = 0;
    (*result)->append((unsigned)m_values->int32(0));
    return ResultOutput;
}

int CRBDiagPass::set(CDiagParameters *values, CDiagParameters **result)
{
    if (m_hasBuffer && m_buffer)
        delete[] m_buffer;
    if (m_values) {
        delete m_values;
        m_values = 0;
    }
    if (!values)
        m_values = createParameters(0, 0);
    else
        m_values = values->clone();
    *result = m_values->clone();
    m_hasBuffer = 0;
    m_received = 0;
    return ResultOutput;
}

void CRBDiagPass::loadBuffer()
{
    if (m_hasBuffer && m_values && m_buffer) {
        short size = m_values->size();
        if (m_values) {
            delete m_values;
            m_values = 0;
        }
        m_values = createParameters(0, 0);
        for (short i = 0; i < size; i++)
            m_values->append((unsigned char)m_buffer[i]);
        delete[] m_buffer;
        m_hasBuffer = 0;
    }
}

int CRBDiagPass::compare(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    int isMissing = !m_values || !values;
    if (isMissing) {
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    if (m_values->valueCount() != values->valueCount()) {
        sendOutput(FunctionDenial, m_factory, execInfo, 0);
        return ResultNone;
    }
    for (unsigned short i = 0; i < values->valueCount(); i++) {
        if (values->uint8(i) != m_values->uint8(i)) {
            sendOutput(FunctionDenial, m_factory, execInfo, 0);
            return ResultNone;
        }
    }
    *result = m_values->clone();
    return ResultOutput;
}

int CRBDiagPass::connectValues(CDiagParameters *values, CDiagParameters **result)
{
    loadBuffer();
    if (!m_values) {
        m_values = createParameters(0, 0);
        m_received = 0;
    }
    if (values) {
        for (int i = 0; i < values->valueCount(); i++)
            m_values->append(values->uint8(i));
    }
    m_received++;
    if (m_received % m_groupSize)
        return ResultNone;
    if (m_values)
        *result = m_values->clone();
    return ResultOutput;
}

int CRBDiagPass::connectParameters(CDiagParameters *values, CDiagParameters **result)
{
    if (!values) {
        m_received++;
        return ResultNone;
    }
    loadBuffer();
    if (!m_values) {
        m_values = createParameters(0, 0);
        m_received = 0;
    }
    for (int i = 0; i < values->count(); i++)
        m_values->append(((const CDiagParameters *)values)->parameter(i, DIAG_RAW));
    m_received++;
    if (m_received % m_groupSize)
        return ResultNone;
    if (m_values)
        *result = m_values->clone();
    return ResultOutput;
}

int CRBDiagPass::setAt(CDiagParameters *values, int index, CDiagParameters **result)
{
    int isMissing = 0;
    unsigned char *bytes = 0;
    CDiagByteOrder order(DIAG_BIG_ENDIAN);
    if (!values)
        return ResultOutput;
    if (index + 1 > m_ranges.count())
        isMissing = 1;
    else if (m_ranges[index] == -1)
        isMissing = 1;
    short position;
    short size;
    if (isMissing) {
        CDiagParameters *copy = values->clone();
        position = copy->int32(0);
        (*result)->clip(1, -1);
        diagCopyBytes(&bytes, copy, order);
        size = copy->size();
        delete copy;
    } else {
        if (!diagCopyBytes(&bytes, values, order))
            return ResultOutput;
        position = m_ranges[index];
        size = values->size();
    }
    if (!m_hasBuffer) {
        if (!diagCopyBytes((unsigned char **)&m_buffer, m_values, order))
            return ResultOutput;
        m_hasBuffer = 1;
    }
    short from = 0;
    if (m_values && m_buffer) {
        for (short i = position; i < position + size; i++) {
            short last = m_values->size() - 1;
            if (i > last)
                break;
            m_buffer[i] = bytes[from];
            from++;
        }
    }
    delete[] bytes;
    return ResultOutput;
}
