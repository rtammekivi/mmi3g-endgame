/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN16IASWDLDeviceInfoC2EP16CASWDLDeviceInfo=0x086c4e2c _ZN28CASWDLDeviceInfoPreConditionC1EP16CASWDLDeviceInfo=0x08653fe8 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV28CASWDLDeviceInfoPreCondition=0x095b24b4 */
#include "CASWDLDeviceInfoCondition.h"

extern const char sNone[] __asm__("s_095b2524");

CASWDLDeviceInfoPreCondition::CASWDLDeviceInfoPreCondition(CASWDLDeviceInfo *info) : IASWDLDeviceInfo(info)
{
    m_file = CASWDLPreCondition::open(CASWDownloadCtrlDataContainer::instance()->preConditionFile());
}

void CASWDLDeviceInfoPreCondition::requestIsNoExclusiveBoloUpdate()
{
    m_info->m_stub.responseIsNoExclusiveBoloUpdate(m_file->isNoExclusiveBoloUpdate(CSwdlString(sNone)));
}

void CASWDLDeviceInfoPreCondition::requestGetFileDetails(const unsigned short &)
{
    m_info->m_stub.responseGetFileDetails(0, 0, 0, 0, 0, 0, CHBString(sNone), CHBString(sNone));
}

void CASWDLDeviceInfoPreCondition::requestGetAdditionalInfo()
{
    CHBList<int> states;
    states.append(toDeviceInfoState(m_file->installedState()));
    states.append(toDeviceInfoState(m_file->availableState()));
    m_info->m_stub.responseGetAdditionalInfo(states);
}

void CASWDLDeviceInfoPreCondition::requestGetLanguages()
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
    m_info->m_stub.responseGetLanguages(languages, currentIndex, targetIndex);
}

void CASWDLDeviceInfoPreCondition::requestGetModules()
{
    CHBList<CHBString> modules;
    CHBList<int> states;
    CHBList<unsigned char> hardware;
    int count = m_file->moduleCount(-1);
    CSwdlString text;
    for (int i = 0; i < count; i++) {
        modules.append(m_file->moduleName(i, -1).toHBString());
        states.append(toDeviceInfoState(m_file->moduleState(i, -1)));
        hardware.append(m_file->moduleHardware(i, -1));
    }
    m_info->m_stub.responseGetModules(modules, states, hardware);
}

void CASWDLDeviceInfoPreCondition::requestGetDevices()
{
    CHBList<CHBString> names;
    CHBList<int> states;
    if (m_file) {
        m_file->load();
        int count = m_file->deviceCount();
        for (int i = 0; i < count; i++) {
            unsigned char number = m_file->deviceNumber(i);
            CSwdlString name = m_file->deviceName(i);
            if (number)
                name << number;
            names.append(name.toHBString());
            states.append(toDeviceInfoState(m_file->deviceState(i)));
        }
    }
    m_info->m_stub.responseGetDevices(names, states);
}
