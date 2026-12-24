/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CRBDiagIOSub.h"
#include "diagConvert.h"

extern const char textGetNoParameters[] __asm__("s_09a25f68");
extern const char textGetNotSent[] __asm__("s_09a25f9c");
extern const char textGetNoAsyncSection[] __asm__("s_09a25fd4");
extern const char textGetFailed[] __asm__("s_09a26000");

enum { OperationGet = 2 };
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
