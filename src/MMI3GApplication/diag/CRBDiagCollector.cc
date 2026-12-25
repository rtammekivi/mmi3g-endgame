/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN16CRBDiagCollector9addOutputEi=0x093aab2c _ZN16CRBDiagCollector9onConnectEiiP15CDiagParameters=0x093abcac _ZN16CRBDiagCollector10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093abb70 _ZN7CHBListIcEixEi=0x0835cd80 _ZN7CHBListIcE6appendERKc=0x0832bf24 */
#include "CRBDiagCollector.h"

extern const char textBadChannel[] __asm__("s_09a25014");
extern const char textUnknownFunction[] __asm__("s_09a25040");

void CRBDiagCollector::addOutput(int output)
{
    if (output == FunctionDenial)
        m_hasDenial = 1;
}

int CRBDiagCollector::count(int isSet, int value, char *mode)
{
    if (isSet) {
        switch (*mode) {
        case 0:
            m_value += value;
            break;
        case 1:
            m_value = value;
            break;
        }
    } else if (m_hasDenial)
        return 1;
    *mode = 4;
    return 0;
}

int CRBDiagCollector::getValue(CDiagParameters **result)
{
    *result = createParameters(0, 0);
    (*result)->append(m_value);
    return ResultOutput;
}

int CRBDiagCollector::setValue(CDiagParameters *values)
{
    if (values && values->valueCount())
        m_value = values->int32(0);
    else
        m_value = 0;
    return ResultOutput;
}

void CRBDiagCollector::reset()
{
    unsigned short i;
    for (i = 0; i < m_received.count(); i++)
        m_received[i] = 0;
    for (i = 0; i < m_required.count(); i++)
        m_required[i] = 0;
    if (m_values) {
        if (m_count > 0) {
            for (i = 0; i < m_count; i++)
                delete m_values[i];
        }
        delete[] m_values;
        m_values = 0;
        m_count = 0;
    }
}

void CRBDiagCollector::setCount(int count)
{
    reset();
    m_count = count;
    m_values = new CDiagParameters *[count];
    for (int i = 0; i < m_count; i++)
        m_values[i] = 0;
}

CDiagParameters *CRBDiagCollector::flush()
{
    CDiagParameters *all = createParameters(0, 0);
    if (m_values) {
        for (int i = 0; i < m_count; i++) {
            CDiagParameters *values = m_values[i];
            if (values) {
                for (int j = 0; j < values->count(); j++)
                    all->append(values->parameter(j, DIAG_RAW));
            }
        }
        reset();
    }
    return all;
}

int CRBDiagCollector::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionCollectEvents: {
        CRBDiagExecInfo *execInfo = input->execInfo();
        return collect(execInfo, 0, input->channel(), result, 0);
    }
    case FunctionCollect: {
        CRBDiagExecInfo *execInfo = input->execInfo();
        CDiagParameters *values = input->values();
        return collect(execInfo, values, input->channel(), result, 1);
    }
    case FunctionFlush:
        return flush(input->values(), result);
    case FunctionGetValue:
        return getValue(result);
    case FunctionSetValue:
        return setValue(input->values());
    default:
        return error(513, textUnknownFunction);
    }
}

void CRBDiagCollector::onConnect(int function, int channel, CDiagParameters *values)
{
    if (function == FunctionCollect) {
        if (channel >= m_valueCount) {
            short place;
            if (!values)
                place = m_received.count();
            else
                place = values->int32(0);
            for (short i = m_received.count(); i <= place; i++)
                m_received.append(0);
            m_places.append(place);
            m_valueCount = channel + 1;
        }
    } else if (function == FunctionCollectEvents) {
        if (channel >= m_eventCount) {
            short place;
            if (!values)
                place = m_required.count();
            else
                place = values->int32(0);
            for (short i = m_required.count(); i <= place; i++)
                m_required.append(0);
            m_kinds.append(place);
            m_eventCount = channel + 1;
        }
    }
    m_size = m_valueCount + m_eventCount;
}

int CRBDiagCollector::collect(CRBDiagExecInfo *execInfo, CDiagParameters *values, int channel,
                              CDiagParameters **const result, int isEvent)
{
    char hasDenial;
    if (!m_values && m_received.count() > 0)
        setCount(m_received.count());
    if (channel < 0)
        return error(514, textBadChannel);
    int hasValues = (m_values != 0);
    int hasInput = (values != 0);
    int hasBoth = hasValues & hasInput;
    if (hasBoth && values->valueCount() > 0 && isEvent == 1) {
        if (m_values[m_places[channel]])
            delete m_values[m_places[channel]];
        unsigned slot = (unsigned)(m_places[channel] * 4) + (unsigned)m_values;
        *(CDiagParameters **)slot = values->clone();
    }
    if (isEvent == 1) {
        m_received[m_places[channel]] = isEvent;
    } else {
        m_required[m_kinds[channel]] = 1;
    }
    if (isComplete() == 1) {
        if (m_isSorted == 1) {
            *result = flush();
        } else {
            *result = merge(&hasDenial);
            if (hasDenial) {
                sendOutput(FunctionDenial, m_factory, execInfo, *result);
                return ResultNone;
            }
        }
        sendOutput(FunctionCollect, m_factory, execInfo, *result);
    } else {
        sendOutput(FunctionNotComplete, m_factory, execInfo, *result);
    }
    return ResultNone;
}
