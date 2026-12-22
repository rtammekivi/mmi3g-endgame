/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlStateSummaryC1Ev=0x086e3288 _ZN17CSwdlStateSummaryD1Ev=0x086e32a4 _ZN7CHBListI17CSwdlModuleStatusE6appendERKS0_=0x0865b8d8 _ZN7CHBListI17CSwdlModuleStatusEC1Ev=0x08657e68 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLSummaryContainer.h"

extern CASWDLSummaryContainer *summaryContainer __asm__("d_09a38464");
extern const char sCASWDLDeviceDescriptionCpp[] __asm__("s_095b3008");
extern const char sApplication[] __asm__("s_095b302c");
extern const char sBootloader[] __asm__("s_095b3038");

void CSwdlDevice::selectBootloader(CSwdlModule &module, int isApplicationSelected)
{
    if (mmiControl->isBootloaderUpdateNeeded(m_name) && module.m_isBootloaderCurrent == 0 && module.m_isApplicationCurrent == 1) {
        if (isApplicationSelected)
            module.m_isApplicationCurrent = 0;
        else
            module.m_isBootloaderCurrent = 1;
    }
}

int CSwdlDevice::isInMetaInfo(const CSwdlModule &module, int isApplication)
{
    if (!metaInfo)
        hbAssertFailed(683, sCASWDLDeviceDescriptionCpp);
    CSwdlString section;
    metaInfo->sectionName(section, name(), module.name(), module.hardware(), language(), isApplication ? sApplication : sBootloader);
    return metaInfo->find(section.toLower()) != -1;
}

void CSwdlDevice::retryFailed(CSwdlModule &module, int isApplication)
{
    CASWDLSummaryContainer *container = summaryContainer;
    CASWDLUpdateResult *result = container->find(m_name, module.name(), index(), isApplication);
    if (result) {
        unsigned installed;
        unsigned target;
        unsigned available;
        if (result->state(installed, target, available, 0) == 2 && isInMetaInfo(module, isApplication)) {
            if (isApplication)
                module.m_isApplicationCurrent = 0;
            else
                module.m_isBootloaderCurrent = 0;
        }
    }
}

CSwdlString CSwdlDevice::displayName() const
{
    CSwdlString suffix;
    if (m_index)
        suffix << m_index;
    return name() + suffix;
}

void CSwdlDevice::updateState(int isRefreshed)
{
    CSwdlStateSummary summary;
    int count = m_modules.count();
    for (int i = 0; i < count; i++) {
        CSwdlModule &module = m_modules[i];
        if (isRefreshed)
            module.refreshState();
        summary.add(module.m_state);
    }
    m_state = summary.state();
}

CSwdlDeviceStatus CSwdlDevice::status() const
{
    CSwdlDeviceStatus status;
    for (int i = 0; i < m_modules.count(); i++)
        status.m_modules.append(m_modules[i].status());
    switch (m_state) {
    case 0:
        status.m_state = 1;
        break;
    case 1:
        status.m_state = 0;
        break;
    case 2:
    case 3:
        status.m_state = 3;
        break;
    case 4:
        status.m_state = 2;
        break;
    }
    CSwdlString suffix;
    suffix << m_index;
    status.m_name = (name() + suffix).c_str();
    status.m_displayName = name().c_str();
    status.m_8 = 0;
    status.m_34 = 0;
    return status;
}
