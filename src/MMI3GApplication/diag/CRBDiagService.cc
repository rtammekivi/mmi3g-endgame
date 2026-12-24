/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN15CRBDiagExecInfoC1Ev=0x093b657c _ZTV14CRBDiagService=0x09a25750 _ZN14CRBDiagServiceC1EP19CRBDiagBlockFactoryiRK14CDiagByteOrderPKcS6_=0x093ae988 _ZNK14CRBDiagService10functionIdEPKc=0x093ae9f4 _ZNK14CRBDiagService12functionNameEi=0x093aeaac _ZN14CRBDiagService9onConnectEiiP15CDiagParameters=0x093aeb38 */
#include "CRBDiagService.h"
#include "diagLog.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");
const char *numberedName(const char *name, int first, int id) __asm__("FUN_08fd4160");
int numberedId(const char *text, const char *name, int first, unsigned short *id) __asm__("FUN_08fd41a0");

extern const char textService[] __asm__("s_09a25790");
extern const char textExecute[] __asm__("s_09a25798");
extern const char textResponse[] __asm__("s_09a257a0");
extern const char textDenial[] __asm__("s_09a257ac");
extern const char textReady[] __asm__("s_09a257b4");
extern const char textSelectChannel[] __asm__("s_09a257bc");
extern const char textNoFunctionName[] __asm__("s_09a257c8");
extern const char textExecuteNoExecInfo[] __asm__("s_09a257dc");
extern const char textDenialNoExecInfo[] __asm__("s_09a25804");
extern const char textDenialFailed[] __asm__("s_09a2582c");
extern const char textDenialNoLowerLayer[] __asm__("s_09a25868");
extern const char textReadyNoExecInfo[] __asm__("s_09a25890");
extern const char textReadyFailed[] __asm__("s_09a258b8");
extern const char textReadyNoLowerLayer[] __asm__("s_09a258f0");
extern const char textResponseNoExecInfo[] __asm__("s_09a25918");
extern const char textResponseFailed[] __asm__("s_09a25944");
extern const char textResponseNoLowerLayer[] __asm__("s_09a25980");

CRBDiagService::CRBDiagService(CRBDiagBlockFactory *factory, int isAsync, const CDiagByteOrder &order, const char *name,
                               const char *processor)
    : CRBDiagBlock(name ? name : textService, 35, processor)
    , m_isAsync(isAsync)
    , m_hasResponse(0)
    , m_hasDenial(0)
    , m_responseCode(0)
    , m_denialCode(0)
    , m_order(order)
    , m_factory(factory)
{
}

int CRBDiagService::functionId(const char *name) const
{
    if (!compareTextIgnoreCase(textExecute, name))
        return FunctionExecute;
    if (!compareTextIgnoreCase(textResponse, name))
        return FunctionResponse;
    if (!compareTextIgnoreCase(textDenial, name))
        return FunctionDenial;
    if (!compareTextIgnoreCase(textReady, name))
        return FunctionReady;
    if (!compareTextIgnoreCase(textSelectChannel, name))
        return FunctionSelectChannel;
    unsigned short id;
    if (numberedId(name, textExecute, FirstExecute, &id))
        return id;
    if (numberedId(name, textResponse, FirstResponse, &id))
        return id;
    if (numberedId(name, textDenial, FirstDenial, &id))
        return id;
    return NoFunction;
}

const char *CRBDiagService::functionName(int function) const
{
    const char *name = numberedName(textExecute, FirstExecute, function);
    if (name)
        return name;
    name = numberedName(textResponse, FirstResponse, function);
    if (name)
        return name;
    name = numberedName(textDenial, FirstDenial, function);
    if (name)
        return name;
    switch (function) {
    case FunctionExecute:
        return textExecute;
    case FunctionResponse:
        return textResponse;
    case FunctionDenial:
        return textDenial;
    case FunctionReady:
        return textReady;
    default:
        return textNoFunctionName;
    }
}

void CRBDiagService::onConnect(int function, int channel, CDiagParameters *values)
{
    if (!values)
        return;
    if (function == FunctionResponse) {
        if (m_hasResponse) {
            m_hasResponse = 1;
            m_responseCode = values->uint8(0);
        }
    } else if (function == FunctionDenial) {
        m_hasDenial = 1;
        m_denialCode = values->uint8(0);
    }
}

int CRBDiagService::execute(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    if (m_isAsync)
        return ResultNone;
    if (!execInfo)
        return error(3340, textExecuteNoExecInfo);
    diagRecord(DIAG_EVENT_SERVICE_EXEC, 0, 0);
    if (values)
        *result = values->clone();
    if (execInfo->function() != CRBDiagExecInfo::NoFunction) {
        sendOutput((unsigned short)(execInfo->function() + FirstExecute), m_factory, execInfo, *result);
        return ResultNone;
    }
    return ResultOutput;
}

int CRBDiagService::denial(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code)
{
    if (!execInfo)
        return error(3339, textDenialNoExecInfo);
    diagRecord(DIAG_EVENT_SERVICE_DENIAL, 0, 0);
    CRBDiagLowerLayer *lowerLayer = execInfo->lowerLayer();
    if (lowerLayer) {
        if (values)
            values->setByteOrder(m_order.get());
        if (!lowerLayer->submitDenial(execInfo, values, code))
            return error(3335, textDenialFailed);
    } else
        return noLowerLayer(3458, textDenialNoLowerLayer);
    return ResultNone;
}

int CRBDiagService::ready(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    if (!execInfo)
        return error(3338, textReadyNoExecInfo);
    CRBDiagLowerLayer *lowerLayer = execInfo->lowerLayer();
    if (lowerLayer) {
        if (values)
            values->setByteOrder(m_order.get());
        if (!lowerLayer->submitReady(execInfo, values, CRBDiagExecInfo::NoFunction))
            return error(3333, textReadyFailed);
    } else
        return noLowerLayer(3457, textReadyNoLowerLayer);
    return ResultNone;
}

int CRBDiagService::response(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code)
{
    if (!execInfo)
        return error(3337, textResponseNoExecInfo);
    if (code == CRBDiagExecInfo::NoFunction && execInfo->code() != CRBDiagExecInfo::NoCode)
        code = execInfo->code();
    CRBDiagLowerLayer *lowerLayer = execInfo->lowerLayer();
    int first = 0;
    if (values && values->valueCount())
        first = values->uint8(0);
    diagRecord(DIAG_EVENT_SERVICE_RESPONSE, first, 0);
    if (lowerLayer) {
        if (values)
            values->setByteOrder(m_order.get());
        if (!lowerLayer->submitResponse(execInfo, values, code))
            return error(3331, textResponseFailed);
    } else
        return noLowerLayer(3456, textResponseNoLowerLayer);
    return ResultNone;
}
