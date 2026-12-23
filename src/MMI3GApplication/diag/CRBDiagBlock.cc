/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CRBDiagBlock8dispatchEP12CRBDiagInputPP15CDiagParameters=0x093ac6bc _ZN15CRBDiagInputRefC1EP12CRBDiagInput=0x093ac668 _ZN17CRBDiagConnectionC1EP12CRBDiagBlockiiP15CDiagParameters=0x093a6c58 _ZN17CRBDiagConnectionD1Ev=0x093a6d08 _ZN18CRBDiagConnectionsC1Ev=0x093a5fac _ZN12CRBDiagInputC1EP15CRBDiagExecInfoRK17CRBDiagConnectionP15CDiagParameters=0x093a5d90 _ZN12CRBDiagInputD1Ev=0x093a5e34 */
#include "CRBDiagBlockFactory.h"
#include "diagLog.h"

enum {
    LogInputs = 1,
    LogOutputs = 2
};

extern unsigned char diagBlockLog __asm__("d_09a5cbba");
extern int diagHasErrorText __asm__("d_09a5cba0");

extern const char formatFullName[] __asm__("s_09a2496c");
extern const char textNoOutputParameters[] __asm__("s_09a24980");
extern const char formatOutput[] __asm__("s_09a24994");
extern const char textBlock[] __asm__("s_09a249b8");
extern const char textNone[] __asm__("s_09a249bc");
extern const char formatInput[] __asm__("s_09a249c4");
extern const char textNoErrorText[] __asm__("s_09a252d0");

static inline int isLogged(int kind)
{
    return diagBlockLog & kind;
}

static inline int capacity(const CHBString &text)
{
    return (*(int *const *)&text)[1];
}

CHBString CRBDiagBlock::fullName() const
{
    if (!capacity(m_processor))
        return m_name;
    CHBString text;
    text.format(formatFullName, m_processor.c_str(), m_name.c_str());
    return text;
}

void CRBDiagBlock::sendOutput(int output, CRBDiagBlockFactory *factory, CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    if (!factory)
        return;
    int index = (unsigned short)m_outputs.find(output);
    if (index == CRBDiagOutputs::NotFound)
        return;
    if (execInfo && isLogged(LogOutputs)) {
        diagPrintTime();
        diagPrint(formatOutput, fullName().c_str(), typeName(), functionName(output), output,
                  values ? values->toString() : textNoOutputParameters);
        diagFlush(textBlock);
    }
    const CRBDiagConnectionList &connections = m_outputs.at(index).m_connections->list();
    for (unsigned short i = 0; i != connections.count(); i++) {
        CDiagParameters *own = connections.at(i).values();
        const CRBDiagConnection &connection = connections.at(i);
        CRBDiagInput input(execInfo, connection, own);
        factory->send(&input, values);
    }
}

int CRBDiagBlock::process(CRBDiagInput *input, CRBDiagBlockFactory *factory)
{
    if (isLogged(LogInputs)) {
        diagPrintTime();
        diagPrint(formatInput, fullName().c_str(), typeName(), functionName(input->functionId()), input->functionId(),
                  input->values() ? input->values()->toString() : textNone);
        diagFlush(textBlock);
    }
    CDiagParameters *result = 0;
    int output = dispatch(input, &result);
    if (output == OutputFailed)
        return 0;
    if (output != NoOutput)
        sendOutput(output, factory, input->execInfo(), result);
    delete result;
    return 1;
}

int CRBDiagBlock::connect(int output, CRBDiagBlock *target, int function, int channel, CDiagParameters *connectionValues,
                          CDiagParameters *values)
{
    if (!target)
        return 0;
    CRBDiagConnection connection(target, function, channel, connectionValues);
    target->onConnect(function, channel, values);
    addOutput(output);
    int index = (unsigned short)m_outputs.find(output);
    int number;
    if (index == CRBDiagOutputs::NotFound) {
        CRBDiagConnections *connections = new CRBDiagConnections;
        number = connections->add(connection);
        m_outputs.insert(output, connections);
        connections = 0;
    } else
        number = m_outputs.at(index).m_connections->add(connection);
    return number;
}

int CRBDiagBlock::dispatch(CRBDiagInput *input, CDiagParameters **result)
{
    switch (onDispatch(input, result)) {
    case ResultNone:
        return NoOutput;
    case ResultError:
        if (!diagHasErrorText)
            error(-1, textNoErrorText);
        return OutputFailed;
    case ResultOutput:
        return input->functionId();
    default:
        return OutputFailed;
    }
}
