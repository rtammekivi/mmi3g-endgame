/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 sprintf=0x0804bf58 sscanf=0x0804b4d8 */
#include "CASWDownloadCtrlDataContainer.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern "C" int sprintf(char *buffer, const char *format, ...);
extern const char sFilename[] __asm__("s_095b2fe4");
extern const char sChecksum[] __asm__("s_095b2ff0");
extern const char sVersion[] __asm__("s_095b2ffc");
extern const char sText[] __asm__("s_095b3004");
extern const char sCASWDLDeviceDescriptionCpp[] __asm__("s_095b3008");
extern const char sText2[] __asm__("s_095b3024");
extern const char sText3[] __asm__("s_095b3028");

static inline const CSwdlMetaInfo *updateInfo()
{
    return metaInfo;
}

int CSwdlDevice::readApplicationVersion(CSwdlModule &module, int isInstalled, unsigned installed)
{
    CSwdlString version;
    int language = 0;
    CSwdlString variant = metaInfo->findApplicationVariant(m_name, module, 0);
    if (updateInfo()->hasVariant(m_name, module.name(), module.hardware(), targetLanguage(), variant))
        language = m_targetLanguage;
    else if (!updateInfo()->hasVariant(m_name, module.name(), module.hardware(), language, variant))
        return 0;
    CSwdlString checksum;
    CSwdlString file;
    int isFound;
    if ((isFound = (updateInfo()->findValue(m_name, module.name(), module.hardware(), language, variant, sFilename, file)
        && updateInfo()->findValue(m_name, module.name(), module.hardware(), language, variant, sChecksum, checksum)
        && updateInfo()->findValue(m_name, module.name(), module.hardware(), language, variant, sVersion, version)))) {
        if (version.find(sText, 0) != -1)
            hbAssertFailed(239, sCASWDLDeviceDescriptionCpp);
        unsigned value = 0;
        sscanf(version.c_str(), sText2, &value);
        module.m_targetApplication = value;
        char number[12];
        sprintf(number, sText3, module.hardware());
        module.setApplicationPath(updateInfo()->filePath(*this, module, language, 1, file));
        if (isInstalled) {
            if (installed < module.m_targetApplication)
                module.m_isApplicationCurrent = 0;
            else
                module.m_isApplicationCurrent = 1;
        } else {
            module.m_isApplicationCurrent = 1;
        }
        return 1;
    }
    return 0;
}

int CSwdlDevice::readBootloaderVersion(CSwdlModule &module, int isInstalled, unsigned installed)
{
    CSwdlString version;
    int language = 0;
    CSwdlString variant = metaInfo->findBootloaderVariant(m_name, module, 0);
    if (updateInfo()->hasVariant(m_name, module.name(), module.hardware(), targetLanguage(), variant))
        language = m_targetLanguage;
    else if (!updateInfo()->hasVariant(m_name, module.name(), module.hardware(), language, variant))
        return 0;
    CSwdlString checksum;
    CSwdlString file;
    int isFound;
    if ((isFound = (updateInfo()->findValue(m_name, module.name(), module.hardware(), language, variant, sFilename, file)
        && updateInfo()->findValue(m_name, module.name(), module.hardware(), language, variant, sChecksum, checksum)
        && updateInfo()->findValue(m_name, module.name(), module.hardware(), language, variant, sVersion, version)))) {
        if (version.find(sText, 0) != -1)
            hbAssertFailed(317, sCASWDLDeviceDescriptionCpp);
        unsigned value = 0;
        sscanf(version.c_str(), sText2, &value);
        module.m_targetBootloader = value;
        module.setBootloaderPath(updateInfo()->filePath(*this, module, language, 0, file));
        if (isInstalled) {
            if (installed < module.m_targetBootloader)
                module.m_isBootloaderCurrent = 0;
            else
                module.m_isBootloaderCurrent = 1;
        } else {
            module.m_isBootloaderCurrent = 1;
        }
        return 1;
    }
    return 0;
}

void CSwdlDevice::readVersions(CSwdlModule &module, int isInstalled, unsigned bootloader, unsigned application)
{
    if (metaInfo) {
        if (!readBootloaderVersion(module, isInstalled, bootloader)) {
            if (isInstalled)
                module.m_isBootloaderCurrent = 3;
            module.m_targetBootloader = 0;
        }
        if (!readApplicationVersion(module, isInstalled, application)) {
            if (isInstalled)
                module.m_isApplicationCurrent = 3;
            module.m_targetApplication = 0;
        }
        module.m_isTargetKnown = 1;
    }
}
