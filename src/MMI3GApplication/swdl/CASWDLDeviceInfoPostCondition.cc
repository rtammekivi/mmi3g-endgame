/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN15CASWDLErrorFileC1Ev=0x0868cc24 _ZN16IASWDLDeviceInfoC2EP16CASWDLDeviceInfo=0x086c4e2c _ZN29CASWDLDeviceInfoPostConditionC1EP16CASWDLDeviceInfo=0x0865474c _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZTV29CASWDLDeviceInfoPostCondition=0x095b2528 _Znwj=0x0807e738 */
#include "CASWDLDeviceInfoCondition.h"

void *operator new(unsigned size) throw();
extern const char sNone[] __asm__("s_095b2598");
extern const char sSourceFile[] __asm__("s_095b2574");
extern const char sText[] __asm__("s_095b259c");

CASWDLDeviceInfoPostCondition::CASWDLDeviceInfoPostCondition(CASWDLDeviceInfo *info) : IASWDLDeviceInfo(info), m_errors(0)
{
    m_file = CASWDLPostCondition::open(CASWDownloadCtrlDataContainer::instance()->conditionFile(CSwdlString(sNone)));
    if (!m_file)
        hbAssertFailed(72, sSourceFile);
}

void CASWDLDeviceInfoPostCondition::requestGetAdditionalInfo()
{
    CHBList<int> states;
    states.append(summaryState(m_file->installedState(-1, -1)));
    states.append(summaryState(m_file->availableState(-1, -1)));
    m_info->m_stub.responseGetAdditionalInfo(states);
}

void CASWDLDeviceInfoPostCondition::requestGetErrors()
{
    if (!m_errors) {
        m_errors = new CASWDLErrorFile;
        if (!m_errors)
            hbAssertFailed(144, sSourceFile);
    }
    m_errors->load();
    CHBList<int> errors;
    CHBList<unsigned char> codes;
    CSwdlString device = m_file->deviceName(-1);
    device << CSwdlString(sText) << m_file->deviceNumber(-1);
    for (int i = 0; i < m_errors->count(); i++) {
        if (m_errors->device(i).startsWith(device)) {
            int code = m_errors->error(i);
            CASWDLSummaryError error = summaryErrorOf(code);
            if (error) {
                errors.append(error);
                codes.append(code);
            }
        }
    }
    m_info->m_stub.responseGetErrors(errors, codes);
}

void CASWDLDeviceInfoPostCondition::requestGetLanguages()
{
    CHBList<CHBString> languages;
    CSwdlString current = m_file->currentLanguage(-1);
    languages.append(current.toHBString());
    unsigned char currentIndex = 0;
    CSwdlString target = m_file->targetLanguage(-1);
    unsigned char targetIndex = 0;
    if (target != current) {
        languages.append(target.toHBString());
        targetIndex = 1;
    }
    CSwdlString available = m_file->availableLanguage(-1);
    languages.append(available.toHBString());
    m_info->m_stub.responseGetLanguages(languages, currentIndex, targetIndex);
}

void CASWDLDeviceInfoPostCondition::requestGetModules()
{
    CHBList<CHBString> modules;
    CHBList<int> states;
    CHBList<unsigned char> hardware;
    int count = m_file->moduleCount(-1);
    CSwdlString text;
    for (int i = 0; i < count; i++) {
        modules.append(m_file->moduleName(i, -1).toHBString());
        states.append(summaryState(m_file->moduleState(i, -1)));
        hardware.append(m_file->moduleHardware(i, -1));
    }
    m_info->m_stub.responseGetModules(modules, states, hardware);
}

void CASWDLDeviceInfoPostCondition::requestGetDevices()
{
    CHBList<CHBString> names;
    CHBList<int> states;
    if (m_file) {
        m_file->load(CSwdlString(sNone));
        int count = m_file->deviceCount();
        for (int i = 0; i < count; i++) {
            unsigned char number = m_file->deviceNumber(i);
            CSwdlString name = m_file->deviceName(i);
            if (number)
                name << number;
            names.append(name.toHBString());
            states.append(summaryState(m_file->deviceState(i)));
        }
    }
    m_info->m_stub.responseGetDevices(names, states);
}
