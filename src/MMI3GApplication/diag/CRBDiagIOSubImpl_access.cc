/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZNK15CDiagParameters4sizeEv=0x08fd6558 */
#include "CRBDiagIOSub.h"
#include "diagConvert.h"

extern const char textGetNoParameters[] __asm__("s_09a25f68");
extern const char textGetNotSent[] __asm__("s_09a25f9c");
extern const char textGetNoAsyncSection[] __asm__("s_09a25fd4");
extern const char textGetFailed[] __asm__("s_09a26000");
extern const char textSetNoParameters[] __asm__("s_09a26048");
extern const char textSetNotSent[] __asm__("s_09a2607c");
extern const char textSetFailed[] __asm__("s_09a260b4");
extern const char textSetNoAsyncSection[] __asm__("s_09a26100");

enum { OperationSet = 1, OperationGet = 2 };
enum { AnswerInterval = 30000 };

int CRBDiagIOSub::Impl::get(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result,
                            int hasParameters)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    int valueType = type(values);
    m_type = valueType;
    int isMissing = identifier == -1 || valueType == -1;
    if (isMissing) {
        diagError(1794, textGetNoParameters);
        return ResultError;
    }
    m_isAnswered = 0;
    if (m_isLocal) {
        if (valueType == DIAG_VALUE_UCHARARRAY) {
            unsigned short size;
            unsigned char *bytes = 0;
            if (CDiagWrapper::instance()->localBytes(identifier, &size, &bytes)) {
                *result = createParameters(0, 0);
                for (unsigned short i = 0; i < size; i++)
                    (*result)->append(bytes[i]);
                return ResultOutput;
            }
        }
        unsigned value = CDiagWrapper::instance()->localValue(identifier);
        *result = createParameters(0, 0);
        appendValue(value, valueType, result);
        return ResultOutput;
    }
    CDiagParameters *parameters = 0;
    if (hasParameters == 1)
        copyParameters(values, &parameters);
    else
        parameters = createParameters(0, 0);
    if (isExternal(target, identifier)) {
        if (CDiagWrapper::instance()->sendReply(OperationGet, target, identifier, -1, parameters, *result))
            return ResultOutput;
        diagError(1807, textGetNotSent);
        delete parameters;
        return ResultError;
    }
    if (!enter(execInfo, 1, 0)) {
        diagError(1795, textGetNoAsyncSection);
        delete parameters;
        return ResultError;
    }
    m_timer->start(AnswerInterval, 1);
    int isSent = CDiagWrapper::instance()->get(target, identifier, index, parameters, valueType, this);
    delete parameters;
    if (!isSent) {
        diagError(1796, textGetFailed);
        return ResultError;
    }
    return ResultNone;
}

int CRBDiagIOSub::Impl::set(CRBDiagExecInfo *execInfo, CDiagParameters *values, int isFirst)
{
    int target = scope(values);
    int identifier = id(values);
    int index = subIndex(values);
    int valueType = type(values);
    if (!identifier)
        return ResultOutput;
    int isMissing = identifier == -1 || valueType == -1;
    if (isMissing) {
        diagError(1797, textSetNoParameters);
        return ResultError;
    }
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (m_isLocal) {
        if (valueType == DIAG_VALUE_UCHARARRAY) {
            unsigned short size = parameters->size();
            unsigned char *bytes = new unsigned char[size];
            parameters->serialize(bytes);
            CDiagWrapper::instance()->setLocalBytes(identifier, bytes, size);
            return ResultOutput;
        }
        int value = parameters->int32(0);
        CDiagWrapper::instance()->setLocalValue(identifier, value);
        delete parameters;
        return ResultOutput;
    }
    if (isExternal(target, identifier)) {
        CDiagParameters *answer = 0;
        if (CDiagWrapper::instance()->sendReply(OperationSet, target, identifier, -1, parameters, answer))
            return ResultOutput;
        diagError(1808, textSetNotSent);
        return ResultError;
    }
    m_type = DIAG_VALUE_UCHARARRAY;
    CDiagParameters *converted = 0;
    if (m_indexed) {
        index = AnyIndex;
        converted = m_indexed;
        converted->setIndexed();
    } else if (m_array) {
        index = AnyIndex;
        converted = m_array;
        converted->setArray();
    } else {
        converted = createParameters(0, 0);
        diagUnpack(parameters, valueType, &converted);
    }
    int isSent = CDiagWrapper::instance()->set(target, identifier, index, converted, m_hasStatus ? this : 0, valueType);
    m_arrayState = ArraySent;
    if (!converted->isIndexed())
        delete converted;
    if (!isSent) {
        diagError(1798, textSetFailed);
        return ResultError;
    }
    if (m_hasStatus == 1) {
        m_isAnswered = 0;
        if (!enter(execInfo, 1, 0)) {
            diagError(1799, textSetNoAsyncSection);
            return ResultError;
        }
        m_timer->start(AnswerInterval, 1);
        delete parameters;
        return ResultOutput;
    }
    delete parameters;
    return ResultOutput;
}
