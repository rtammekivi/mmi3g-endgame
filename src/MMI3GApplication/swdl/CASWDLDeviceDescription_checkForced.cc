/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 */
#include "CASWDownloadCtrlDataContainer.h"

extern const char sUseDowngrade[] __asm__("s_095b3044");
extern const char sOpen[] __asm__("s_095b3064");
extern const char sClose[] __asm__("s_095b3068");
extern const char sTrue[] __asm__("s_095b306c");
extern const char sSeparator[] __asm__("s_095b3074");
extern const char sDefaultBootloader[] __asm__("s_095b3078");
extern const char sAllUpdates[] __asm__("s_095b3090");
extern const char sAllApplicationUpdates[] __asm__("s_095b30a0");
extern const char sCheckUpdate[] __asm__("s_095b30bc");
extern const char sIfNotEqual[] __asm__("s_095b30c8");
extern const char sDefaultApplication[] __asm__("s_095b30d8");

int CSwdlDevice::isDowngradeSelected() const
{
    const CSwdlMetaInfo *info = metaInfo;
    return info->isSet(sUseDowngrade)
        || info->value(CSwdlString(sOpen) + name() + CSwdlString(sClose), sUseDowngrade).compare(sTrue, 1) == 0;
}

int CSwdlDevice::isBootloaderCheckForced(const CSwdlModule &module) const
{
    const CSwdlMetaInfo *info = metaInfo;
    CSwdlString deviceSection = CSwdlString(sOpen) + name() + CSwdlString(sClose);
    CSwdlString moduleSection;
    moduleSection << sOpen << name() << sSeparator << module.name() << sSeparator << module.hardware() << sDefaultBootloader;
    return info->isSet(sAllUpdates) || info->isSet(sAllApplicationUpdates)
        || info->value(deviceSection, sAllUpdates).compare(sTrue, 1) == 0
        || info->value(deviceSection, sAllApplicationUpdates).compare(sTrue, 1) == 0
        || info->value(moduleSection, sCheckUpdate).compare(sTrue, 1) == 0
        || ((info->isSet(sIfNotEqual) || info->value(deviceSection, sIfNotEqual).compare(sTrue, 1) == 0)
            && module.m_targetBootloader != module.m_bootloader);
}

int CSwdlDevice::isApplicationCheckForced(const CSwdlModule &module) const
{
    const CSwdlMetaInfo *info = metaInfo;
    CSwdlString deviceSection = CSwdlString(sOpen) + name() + CSwdlString(sClose);
    CSwdlString moduleSection;
    moduleSection << sOpen << name() << sSeparator << module.name() << sSeparator << module.hardware() << sDefaultApplication;
    return info->isSet(sAllUpdates) || info->isSet(sAllApplicationUpdates)
        || info->value(deviceSection, sAllUpdates).compare(sTrue, 1) == 0
        || info->value(deviceSection, sAllApplicationUpdates).compare(sTrue, 1) == 0
        || info->value(moduleSection, sCheckUpdate).compare(sTrue, 1) == 0
        || ((info->isSet(sIfNotEqual) || info->value(deviceSection, sIfNotEqual).compare(sTrue, 1) == 0)
            && module.m_targetApplication != module.m_application);
}
