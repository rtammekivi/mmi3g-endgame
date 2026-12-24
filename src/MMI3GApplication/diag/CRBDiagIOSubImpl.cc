/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 _ZThn40_N12CRBDiagIOSub4Impl12timerExpiredEv=0x093b3974 _ZN12CRBDiagIOSub4Impl12timerExpiredEv=0x093b3980 _ZNK15CDiagParameters4sizeEv=0x08fd6558 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZdlPv=0x0807e414 */
#include "CRBDiagIOSub.h"
#include "diagConvert.h"

extern "C" int printf(const char *format, ...);

extern const char textNoAsyncSection[] __asm__("s_09a25f28");
extern const char textCannotActivate[] __asm__("s_09a263e4");
extern const char textCannotDeactivate[] __asm__("s_09a263f8");
extern const char textCannotStore[] __asm__("s_09a26410");
extern const char textCannotLoadFirst[] __asm__("s_09a264b0");
extern const char textCannotLoadSecond[] __asm__("s_09a264c4");
extern const char textCannotStart[] __asm__("s_09a264d8");
extern const char textCannotStop[] __asm__("s_09a26514");
extern const char textCannotReset[] __asm__("s_09a26550");
extern const char textCannotSetMode[] __asm__("s_09a2613c");
extern const char textTriggerFailed[] __asm__("s_09a26154");
extern const char textTriggerSent[] __asm__("s_09a26174");

enum { StatusInterval = 30000 };

int CRBDiagIOSub::Impl::isExternal(int scope, int id) const
{
    if (scope < -199 || scope > -100)
        return 0;
    return 1;
}

void CRBDiagIOSub::Impl::addFunction(int function)
{
    if (function == FunctionGetIndex)
        m_hasGetIndex = 1;
}

int CRBDiagIOSub::Impl::waitForStatus(CRBDiagExecInfo *execInfo)
{
    if (m_hasStatus) {
        m_type = DIAG_VALUE_UCHARARRAY;
        m_isAnswered = 0;
        if (!enter(execInfo, 1, 0)) {
            diagError(1793, textNoAsyncSection);
            return ResultError;
        }
    }
    m_timer->start(StatusInterval, 1);
    return ResultOutput;
}

int CRBDiagIOSub::Impl::scope(CDiagParameters *values) const
{
    if (m_scope == Open) {
        if (!values || !values->valueCount())
            return -1;
        return values->int32(0);
    }
    return m_scope;
}

int CRBDiagIOSub::Impl::subIndex(CDiagParameters *values) const
{
    unsigned char position = 0;
    if (m_subIndex == Open) {
        if (m_scope == Open)
            position = 1;
        if (m_id == Open)
            position++;
        if (values)
            return values->int32(position);
        return 0;
    }
    return m_subIndex;
}

int CRBDiagIOSub::Impl::openKeyCount() const
{
    int count = 0;
    if (m_scope == Open)
        count++;
    if (m_id == Open)
        count++;
    if (m_subIndex == Open)
        count++;
    if (m_openType == Open)
        count++;
    return count;
}

int CRBDiagIOSub::Impl::type(CDiagParameters *values) const
{
    int position = 0;
    if (m_scope == Open)
        position++;
    if (m_id == Open)
        position++;
    if (m_subIndex == Open)
        position++;
    if (m_openType == Open || m_openType == SameType) {
        if (!values || values->valueCount() <= position)
            return -1;
        if (m_openType == Open)
            return values->int32(position);
        switch (((const CDiagParameters *)values)->parameter(position, DIAG_BY_VALUE).type()) {
        case DIAG_INT8:
            return DIAG_VALUE_CHAR;
        case DIAG_UINT8:
            return DIAG_VALUE_UCHAR;
        case DIAG_INT16:
            return DIAG_VALUE_SHORT;
        case DIAG_UINT16:
            return DIAG_VALUE_USHORT;
        case DIAG_INT32:
            return DIAG_VALUE_LONG;
        case DIAG_UINT32:
            return DIAG_VALUE_ULONG;
        case DIAG_BYTE_ARRAY:
            return DIAG_VALUE_UCHARARRAY;
        case DIAG_UINT8_PTR:
            return DIAG_VALUE_UCHARARRAY;
        default:
            return 0;
        }
    }
    return m_openType;
}

void CRBDiagIOSub::Impl::appendValue(unsigned value, short type, CDiagParameters **result) const
{
    int width;
    switch (type) {
    case DIAG_VALUE_CHAR:
        width = DIAG_WIDTH_INT8;
        break;
    case DIAG_VALUE_UCHAR:
        width = DIAG_WIDTH_UINT8;
        break;
    case DIAG_VALUE_SHORT:
        width = DIAG_WIDTH_INT16;
        break;
    case DIAG_VALUE_USHORT:
        width = DIAG_WIDTH_UINT16;
        break;
    case DIAG_VALUE_LONG:
        width = DIAG_WIDTH_INT32;
        break;
    default:
        width = DIAG_WIDTH_UINT32;
        break;
    }
    diagAppend(value, width, result);
}

int CRBDiagIOSub::Impl::setMode(CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->setMode(target, identifier, index, parameters, 0))
        printf(textCannotSetMode);
    delete parameters;
    return ResultOutput;
}

int CRBDiagIOSub::Impl::sendTrigger(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    CDiagParameters *parameters;
    if (!copyParameters(values, &parameters))
        parameters->append((unsigned char)0);
    int isSent = CDiagWrapper::instance()->receive(target, identifier, AnyIndex, 10, parameters, 1, 0);
    delete parameters;
    if (!isSent) {
        printf(textTriggerFailed);
        continueEvent(FunctionDenial, execInfo, 0, m_block);
        return ResultNone;
    }
    printf(textTriggerSent);
    return ResultOutput;
}

int CRBDiagIOSub::Impl::append(CDiagParameters *values)
{
    if (values) {
        int position = values->int32(0);
        int type = values->int32(1);
        CDiagParameters *copy = values->clone();
        copy->clip(2, -1);
        CDiagParameter *parameter;
        diagConvert(copy, type, &parameter);
        if (m_arrayState != ArrayFilled) {
            m_array = createParameters(0, 0);
            m_array->setArray();
        }
        if (m_array) {
            m_array->append((unsigned)position);
            m_array->append(*parameter);
        }
        m_arrayState = ArrayFilled;
    }
    return ResultOutput;
}

int CRBDiagIOSub::Impl::initArray(CDiagParameters *values)
{
    unsigned count = subIndex(values);
    delete m_indexed;
    m_indexed = createParameters(0, 0);
    CDiagParameters *parameters;
    if (copyParameters(values, &parameters) == 1) {
        CDiagParameter *parameter;
        diagConvert(parameters, type(values), &parameter);
        for (unsigned short i = 0; i < count; i++)
            m_indexed->append(*parameter);
        delete parameter;
    }
    return ResultOutput;
}

int CRBDiagIOSub::Impl::activateErrorCode(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->activateErrorCode(target, identifier, index, parameters, m_hasStatus ? this : 0))
        printf(textCannotActivate);
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::deactivateErrorCode(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->deactivateErrorCode(target, identifier, index, parameters, m_hasStatus ? this : 0))
        printf(textCannotDeactivate);
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::store(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->request(16, target, identifier, index, parameters, m_hasStatus ? this : 0))
        printf(textCannotStore);
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::load(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->request(17, target, identifier, index, parameters, m_hasStatus ? this : 0))
        printf(textCannotLoadFirst);
    if (!CDiagWrapper::instance()->request(18, target, identifier, index, parameters, m_hasStatus ? this : 0))
        printf(textCannotLoadSecond);
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::start(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->request(3, target, identifier, index, parameters, m_hasStatus ? this : 0)) {
        diagError(1825, textCannotStart);
        delete parameters;
        return ResultError;
    }
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::stop(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (!CDiagWrapper::instance()->request(4, target, identifier, index, parameters, m_hasStatus ? this : 0)) {
        diagError(1826, textCannotStop);
        delete parameters;
        return ResultError;
    }
    delete parameters;
    return waitForStatus(execInfo);
}

void CRBDiagIOSub::Impl::addOutput(int output)
{
    if (output == FunctionStatus)
        m_hasStatus = 1;
    else if (output == FunctionDenial)
        m_hasDenial = 1;
    else if (output == 1)
        m_hasOutput = 1;
}

void CRBDiagIOSub::Impl::timerExpired()
{
    if (!CDiagWrapper::instance()->reset(m_scope, m_id, m_subIndex, this))
        printf(textCannotReset);
    CRBDiagAsyncSection::remove(0);
}
