/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _Znwj=0x0807e738 sprintf=0x0804bf58 _ZN12CRBDiagBlockC2EPKciS1_=0x093ac814 _ZN12CRBDiagBlockD2Ev=0x093ac7f4 _ZN19CRBDiagAsyncSectionC2EP19CRBDiagBlockFactory=0x093ac838 _ZN19CRBDiagAsyncSectionD2Ev=0x093ac884 _ZN22CDiagComponentListenerD2Ev=0x093aa3a0 _ZTV16CHBDiagComponent=0x09a24e00 _ZN16CHBDiagComponentC1EP19CRBDiagBlockFactoryiiPKcS3_=0x093aa404 _ZN16CHBDiagComponentD1Ev=0x093aa494 _ZN16CHBDiagComponentD0Ev=0x093aa520 _ZThn76_N16CHBDiagComponentD1Ev=0x093aa47c _ZThn40_N16CHBDiagComponentD1Ev=0x093aa488 _ZThn76_N16CHBDiagComponentD0Ev=0x093aa508 _ZThn40_N16CHBDiagComponentD0Ev=0x093aa514 _ZNK16CHBDiagComponent8typeNameEv=0x093aa5d0 _ZN16CHBDiagComponent10sendResultEiP15CDiagParametersi=0x093aa738 _ZThn76_N16CHBDiagComponent10sendResultEiP15CDiagParametersi=0x093aa72c _ZN16CHBDiagComponent15isSectionActiveEv=0x093aa70c _ZThn76_N16CHBDiagComponent15isSectionActiveEv=0x093aa700 _ZN16CHBDiagComponent10onDispatchERK15CRBDiagInputRefPP15CDiagParameters=0x093aa8a4 _ZN14CDiagParameterC1Ev=0x08fd5a08 _ZN14CDiagParameterC1ERKS_=0x08fd5c40 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZN17CRBDiagServiceKeyC1Ev=0x08fd9130 _ZN17CRBDiagServiceKeyD1Ev=0x08fd92f4 _ZN15CRBDiagExecInfoC1E14CDiagParameterRK17CRBDiagServiceKeyi=0x093b64d8 */
#include "CHBDiagComponent.h"

extern const char textNotAvailable[] __asm__("s_09a24eb8");
extern const char formatTypeName[] __asm__("s_09a24ecc");
extern const char textNoComponent[] __asm__("s_09a24ef4");
extern const char textNoExecInfo[] __asm__("s_09a24f28");
extern char componentTypeName[] __asm__("d_09da5298");

CHBDiagComponent::CHBDiagComponent(CRBDiagBlockFactory *factory, int component, int function, const char *name, const char *processor)
    : CRBDiagBlock(name, 255, processor)
    , CRBDiagAsyncSection(factory)
    , m_execInfo(0)
{
    m_component = CDiagComponentFactory::instance()->create(component, function, this);
}

CHBDiagComponent::~CHBDiagComponent()
{
    delete m_component;
    m_component = 0;
}

const char *CHBDiagComponent::typeName() const
{
    if (!m_component)
        return textNotAvailable;
    sprintf(componentTypeName, formatTypeName, m_component->getName());
    return componentTypeName;
}

int CHBDiagComponent::isSectionActive()
{
    return getExecInfo(0) != 0;
}

void CHBDiagComponent::sendResult(int output, CDiagParameters *values, int isAsync)
{
    if (m_execInfo) {
        if (isAsync == 1)
            continueEvent(output, m_execInfo, values, this);
        else
            sendOutput(output, m_factory, m_execInfo, values);
    }
}

int CHBDiagComponent::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    CDiagParameter target;
    CRBDiagServiceKey key;
    if (!m_component)
        return error(769, textNoComponent);
    if (!m_execInfo)
        m_execInfo = new CRBDiagExecInfo(target, key, 0xffff);
    if (!m_execInfos)
        return error(770, textNoExecInfo);
    m_execInfo->copy(input->execInfo());
    int function = input->function();
    switch (m_component->dispatch(function, input->values(), result)) {
    case CDiagComponent::ResultPending:
        return ResultNone;
    case CDiagComponent::ResultDone:
        return ResultOutput;
    default:
        return ResultError;
    }
}
