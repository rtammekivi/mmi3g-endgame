/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strlen=0x0804cc08 sprintf=0x0804bf58 sscanf=0x0804b4d8 _ZNK12CRBDiagDebug10functionIdEPKc=0x093b6714 _ZN12CRBDiagDebug10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093b6afc */
#include "CRBDiagDebug.h"
#include "diagLog.h"

extern "C" int sscanf(const char *text, const char *format, ...);
int compareTextIgnoreCase(const char *a, const char *b) __asm__("FUN_0804bcd4");

enum { LevelCount = 10 };

extern unsigned char levels[LevelCount] __asm__("d_09a5cbb8");
extern int diagHasErrorText __asm__("d_09a5cba0");
extern unsigned char isFallbackUsed __asm__("d_09a5cba4");
extern unsigned startDuration __asm__("d_09a5cba8");

extern const char sourceFile[] __asm__("s_09a26870");
extern const char textDump[] __asm__("s_09a26880");
extern const char textGet[] __asm__("d_09a26888");
extern const char textOutput[] __asm__("s_09a2688c");
extern const char textSetParams[] __asm__("s_09a26894");
extern const char textGetInfo[] __asm__("s_09a268a0");
extern const char textSetTimeInfo[] __asm__("s_09a268a8");
extern const char formatPrint[] __asm__("s_09a268c8");
extern const char textEnd[] __asm__("d_09a268e0");
extern const char formatPrintEmpty[] __asm__("s_09a268e4");
extern const char textNoParameters[] __asm__("s_09a26908");
extern const char formatOutput[] __asm__("s_09a26918");
extern const char formatHex[] __asm__("d_09a26930");
extern const char textNoFunction[] __asm__("s_09a26934");

int CRBDiagDebug::functionId(const char *name) const
{
    if (!name)
        hbAssertFailed(54, sourceFile);
    else {
        if (!compareTextIgnoreCase(textDump, name))
            return FunctionDump;
        if (!compareTextIgnoreCase(textGet, name))
            return FunctionGet;
        if (!compareTextIgnoreCase(textOutput, name))
            return FunctionOutput;
        if (!compareTextIgnoreCase(textSetParams, name))
            return FunctionSetParams;
        if (!compareTextIgnoreCase(textGetInfo, name))
            return FunctionGetInfo;
        if (!compareTextIgnoreCase(textSetTimeInfo, name))
            return FunctionSetTimeInfo;
    }
    return NoFunction;
}

int CRBDiagDebug::dump(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result)
{
    char text[2000];
    if (values) {
        if (m_isPrinting) {
            diagPrintTime();
            const char *ownName = name();
            diagPrint(formatPrint, ownName, values->toString());
            diagFlush(textEnd);
        }
        *result = values->clone();
    } else if (m_isPrinting) {
        diagPrintTime();
        diagPrint(formatPrintEmpty, name());
        diagFlush(textEnd);
    }
    if (m_hasOutput == 1) {
        CDiagParameters *output = createParameters(0, 0);
        const char *ownName = name();
        sprintf(text, formatOutput, ownName, values ? values->toString() : textNoParameters);
        for (unsigned short i = 0; i < strlen(text); i++)
            output->append((unsigned char)text[i]);
        sendOutput(FunctionOutput, m_factory, execInfo, output);
    }
    return ResultOutput;
}

int CRBDiagDebug::setParams(CDiagParameters *values)
{
    if (!values)
        return ResultOutput;
    for (unsigned short i = 0; i < values->valueCount(); i++) {
        if (i >= LevelCount)
            break;
        levels[i] = values->uint8(i);
    }
    return ResultOutput;
}

int CRBDiagDebug::getInfo(CDiagParameters *values, CDiagParameters **result)
{
    unsigned char info = 0;
    if (values)
        info = values->uint8(0);
    *result = createParameters(0, 0);
    if (*result) {
        switch (info) {
        case InfoLevels:
            for (unsigned char i = 0; i < LevelCount; i++)
                (*result)->append(levels[i]);
            break;
        case InfoFallback:
            (*result)->append(isFallbackUsed);
            break;
        case InfoStart:
            (*result)->append(startDuration);
            break;
        case InfoErrorText:
            (*result)->append((unsigned short)diagHasErrorText);
            break;
        }
    }
    return ResultOutput;
}

int CRBDiagDebug::setTimeInfo()
{
    const char *text = name();
    int info = 0;
    if (strlen(text) > 1)
        sscanf(text + 1, formatHex, &info);
    diagRecord(DIAG_EVENT_DEBUG_TIME_INFO, info, 0);
    return ResultNone;
}

int CRBDiagDebug::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input.m_input->function()) {
    case FunctionDump: {
        CDiagParameters *values = input.m_input->values();
        return dump(input.m_input->execInfo(), values, result);
    }
    case FunctionGet:
        return get(input.m_input->values(), result);
    case FunctionSetParams:
        return setParams(input.m_input->values());
    case FunctionGetInfo:
        return getInfo(input.m_input->values(), result);
    case FunctionSetTimeInfo:
        return setTimeInfo();
    default:
        return error(1281, textNoFunction);
    }
}
