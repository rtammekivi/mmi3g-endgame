/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CRBDiagNextLayerC1EP14CDiagNextLayerP19CRBDiagBlockFactoryPKcS5_=0x093b0550 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN19CRBDiagAsyncSectionC2EP19CRBDiagBlockFactory=0x093ac838 _ZTV16CRBDiagNextLayer=0x09a25b6c _ZTV17CRBDiagLowerLayer=0x0996faf4 _ZNK16CRBDiagNextLayer10functionIdEPKc=0x093b05c0 _ZNK16CRBDiagNextLayer12functionNameEi=0x093b06cc _ZN16CRBDiagNextLayer11submitErrorEP15CRBDiagExecInfo=0x093b08d8 _ZN16CRBDiagNextLayer12submitDenialEP15CRBDiagExecInfoP15CDiagParametersi=0x093b0940 _ZN16CRBDiagNextLayer11submitReadyEP15CRBDiagExecInfoP15CDiagParametersi=0x093b0a50 _ZN16CRBDiagNextLayer14submitResponseEP15CRBDiagExecInfoP15CDiagParametersi=0x093b0b50 _ZN16CRBDiagNextLayer10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b0e58 _ZN15CRBDiagExecInfoC1ERKS_=0x093b07b4 _ZN15CRBDiagExecInfoD1Ev=0x093b6480 _ZNK15CDiagParameters4sizeEv=0x08fd6558 _ZN15CDiagParametersD1Ev=0x086f1f08 _ZN15CDiagDataBlocksC1EPK15CDiagParameters=0x08fda744 _ZN15CDiagDataBlocksD1Ev=0x08fda0dc _ZN17CRBDiagServiceKeyC1Ev=0x08fd9130 _ZN17CRBDiagServiceKeyD1Ev=0x08fd92f4 */
#include "CRBDiagNextLayer.h"
#include "diagLog.h"

int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");
const char *numberedName(const char *name, int first, int id) __asm__("FUN_08fd4160");
int numberedId(const char *text, const char *name, int first, unsigned short *id) __asm__("FUN_08fd41a0");
int isNumbered(unsigned char id, int first, unsigned char *number) __asm__("FUN_08fd422c");

extern const char textNextLayer[] __asm__("s_09a25c04");
extern const char sourceFile[] __asm__("s_09a25c10");
extern const char textPass[] __asm__("s_09a25c24");
extern const char textPassRes[] __asm__("s_09a25c2c");
extern const char textResponse[] __asm__("s_09a25c34");
extern const char textReady[] __asm__("s_09a25c40");
extern const char textDenial[] __asm__("s_09a25c48");
extern const char textError[] __asm__("s_09a25c50");
extern const char textNoFunctionName[] __asm__("s_09a25c58");
extern const char textNoExecInfo[] __asm__("s_09a25c6c");
extern const char textNoFunction[] __asm__("s_09a25c94");

CRBDiagNextLayer::CRBDiagNextLayer(CDiagNextLayer *next, CRBDiagBlockFactory *factory, const char *name, const char *processor)
    : CRBDiagBlock(name ? name : textNextLayer, 56, processor)
    , CRBDiagAsyncSection(factory)
    , m_next(next)
{
}

int CRBDiagNextLayer::functionId(const char *name) const
{
    if (!name)
        hbAssertFailed(50, sourceFile);
    else {
        if (!compareTextIgnoreCase(textPass, name))
            return FunctionPass;
        if (!compareTextIgnoreCase(textPassRes, name))
            return FunctionPassRes;
        if (!compareTextIgnoreCase(textResponse, name))
            return FunctionResponse;
        if (!compareTextIgnoreCase(textReady, name))
            return FunctionReady;
        if (!compareTextIgnoreCase(textDenial, name))
            return FunctionDenial;
        if (!compareTextIgnoreCase(textError, name))
            return FunctionError;
        unsigned short id;
        if (numberedId(name, textPass, FirstPass, &id))
            return id;
        if (numberedId(name, textPassRes, FirstPassRes, &id))
            return id;
        if (numberedId(name, textResponse, FirstResponse, &id))
            return id;
        if (numberedId(name, textDenial, FirstDenial, &id))
            return id;
        if (numberedId(name, textReady, FirstReady, &id))
            return id;
    }
    return NoFunction;
}

const char *CRBDiagNextLayer::functionName(int function) const
{
    const char *name = numberedName(textPass, FirstPass, function);
    if (name)
        return name;
    name = numberedName(textPassRes, FirstPassRes, function);
    if (name)
        return name;
    name = numberedName(textResponse, FirstResponse, function);
    if (name)
        return name;
    name = numberedName(textDenial, FirstDenial, function);
    if (name)
        return name;
    name = numberedName(textReady, FirstReady, function);
    if (name)
        return name;
    switch (function) {
    case FunctionPass:
        return textPass;
    case FunctionPassRes:
        return textPassRes;
    case FunctionResponse:
        return textResponse;
    case FunctionReady:
        return textReady;
    case FunctionDenial:
        return textDenial;
    case FunctionError:
        return textError;
    default:
        return textNoFunctionName;
    }
}

int CRBDiagNextLayer::submitError(CRBDiagExecInfo *execInfo)
{
    if (!execInfo)
        return 0;
    CRBDiagExecInfo own(*execInfo);
    own.popLowerLayer();
    return continueEvent(FunctionError, &own, 0, this);
}

int CRBDiagNextLayer::submitDenial(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code)
{
    if (!execInfo)
        return 0;
    CRBDiagExecInfo own(*execInfo);
    CDiagParameters *copy = 0;
    own.popLowerLayer();
    if (values && values->size()) {
        copy = createParameters(0, 0);
        if (!copy)
            return 0;
        for (unsigned i = 0; i < values->count(); i++)
            copy->append(((const CDiagParameters *)values)->parameter(i, DIAG_RAW));
    }
    diagRecord(DIAG_EVENT_NEXT_LAYER_DENIAL, 0, 0);
    int isSent;
    if (code == CRBDiagExecInfo::NoFunction)
        isSent = continueEvent(FunctionDenial, &own, copy, this);
    else
        isSent = continueEvent(code + FirstDenial, &own, copy, this);
    delete copy;
    return isSent;
}

int CRBDiagNextLayer::submitReady(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code)
{
    if (!execInfo)
        return 0;
    CRBDiagExecInfo own(*execInfo);
    CDiagParameters *copy = 0;
    own.popLowerLayer();
    if (values && values->size()) {
        copy = createParameters(0, 0);
        if (!copy)
            return 0;
        for (unsigned i = 0; i < values->count(); i++)
            copy->append(((const CDiagParameters *)values)->parameter(i, DIAG_RAW));
    }
    int isSent;
    if (code == CRBDiagExecInfo::NoFunction)
        isSent = continueEvent(FunctionReady, &own, copy, this);
    else
        isSent = continueEvent(code + FirstReady, &own, copy, this);
    delete copy;
    return isSent;
}

int CRBDiagNextLayer::submitResponse(CRBDiagExecInfo *execInfo, CDiagParameters *values, int code)
{
    if (!execInfo)
        return 0;
    CRBDiagExecInfo own(*execInfo);
    CDiagParameters *copy = 0;
    own.popLowerLayer();
    if (values && values->size()) {
        copy = createParameters(0, 0);
        if (!copy)
            return 0;
        for (unsigned i = 0; i < values->count(); i++)
            copy->append(((const CDiagParameters *)values)->parameter(i, DIAG_RAW));
    }
    diagRecord(DIAG_EVENT_NEXT_LAYER_RESULT, 0, 0);
    int isSent;
    if (code == CRBDiagExecInfo::NoFunction)
        isSent = continueEvent(FunctionResponse, &own, copy, this);
    else
        isSent = continueEvent(code + FirstResponse, &own, copy, this);
    delete copy;
    return isSent;
}

int CRBDiagNextLayer::pass(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result, int hasResult,
                           unsigned short code)
{
    unsigned char isReceived = 0;
    if (!execInfo)
        return error(2307, textNoExecInfo);
    if (!values)
        return ResultNone;
    if (values->size()) {
        unsigned char head[100];
        unsigned char tail[100];
        CRBDiagServiceKey key;
        diagRecord(DIAG_EVENT_NEXT_LAYER_PASS, values->int32(0), 0);
        CDiagDataBlocks blocks(values);
        execInfo->tail().serialize(tail);
        execInfo->head().serialize(head);
        blocks.setHead(head, execInfo->head().size());
        blocks.setTail(tail, execInfo->tail().size());
        key = execInfo->key();
        if (hasResult == 1)
            key.append(this);
        else
            key.append(0);
        isReceived = m_next->receive(&blocks, key, code);
    }
    if (hasResult == 1) {
        *result = createParameters(0, 0);
        (*result)->append(isReceived);
        return ResultOutput;
    }
    return ResultNone;
}

int CRBDiagNextLayer::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    unsigned char code = 0;
    unsigned short function = input.m_input->functionId();
    switch (function) {
    case FunctionPass: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return pass(execInfo, values, result, 0, CRBDiagExecInfo::NoFunction);
    }
    case FunctionPassRes: {
        CRBDiagExecInfo *execInfo = input.m_input->execInfo();
        CDiagParameters *values = input.m_input->values();
        return pass(execInfo, values, result, 1, CRBDiagExecInfo::NoFunction);
    }
    default:
        if (isNumbered(input.m_input->functionId(), FirstPass, &code) == 1) {
            CRBDiagExecInfo *execInfo = input.m_input->execInfo();
            CDiagParameters *values = input.m_input->values();
            return pass(execInfo, values, result, 0, code);
        }
        if (isNumbered(input.m_input->functionId(), FirstPassRes, &code) == 1) {
            CRBDiagExecInfo *execInfo = input.m_input->execInfo();
            CDiagParameters *values = input.m_input->values();
            return pass(execInfo, values, result, 1, code);
        }
        return error(2305, textNoFunction);
    }
}
