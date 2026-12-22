/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoSummary.h"

extern const CSwdlString applicationFile __asm__("d_09ce3690");
extern const CSwdlString bootloaderFile __asm__("d_09ce3684");
extern const char sCASWDLDeviceInfoSummaryCpp[] __asm__("s_095b22c8");

void CASWDLDeviceInfoSummary::requestGetFileDetails(const unsigned short &file)
{
    int result = 0;
    unsigned installed = 0;
    unsigned available = 0;
    unsigned target = 0;
    int isUpdated = 0;
    int isLanguageError = 0;
    CHBString installedLanguage;
    CHBString targetLanguage;
    if (m_module.isEmpty()) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        if (file == 1)
            container->setFileType(CSwdlString(applicationFile));
        else if (file == 0)
            container->setFileType(CSwdlString(bootloaderFile));
        container->setFileIndex(file);
        const CASWDLUpdateResultVector &results = CASWDownloadCtrlDataContainer::instance()->updateResults();
        CSwdlString device = container->summaryDevice();
        int number = container->summaryDeviceNumber();
        CSwdlString text;
        if (device.isEmpty())
            return;
        CSwdlString type = container->fileType();
        int isApplication = applicationFile == type;
        CSwdlString module = m_modules[container->selectedModule()];
        unsigned count = results.count();
        for (unsigned i = 0; i < count; i++) {
            const CASWDLUpdateResult &entry = results.at(i);
            if (!(device != entry.m_device) && number == entry.m_deviceIndex && !(module != entry.m_module) && isApplication == entry.m_isApplication) {
                int detail = 255;
                entry.state(installed, target, available, &detail);
                result = fileState(detail);
                isUpdated = entry.m_updated;
            }
        }
    } else if (file == 0) {
        result = 4;
        installed = 0;
        available = 0;
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        int i;
        for (i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module) {
                if (info.m_138 || info.m_13c) {
                    result = fileResult(info);
                    installed = info.m_130;
                    available = info.m_144;
                    target = info.m_148;
                    isUpdated = info.m_138;
                    isLanguageError = info.m_18 != info.m_14c;
                    installedLanguage = info.m_14c;
                    targetLanguage = info.m_18;
                    break;
                }
                if (info.m_18 == info.m_134) {
                    installed = info.m_130;
                    available = info.m_144;
                    target = info.m_130;
                    isLanguageError = info.m_134 != info.m_14c;
                    if (isLanguageError) {
                        installedLanguage = info.m_14c;
                        targetLanguage = info.m_134;
                    }
                    if (info.m_144 != info.m_130 || info.m_134 != info.m_14c) {
                        result = 14;
                    } else {
                        if (isLanguageError)
                            hbAssertFailed(1123, sCASWDLDeviceInfoSummaryCpp);
                        result = 4;
                    }
                    break;
                }
            }
        }
        if (i >= infos.count()) {
            result = 4;
            for (i = 0; i < infos.count(); i++) {
                const CASWDLFileCopyInfo &info = infos[i];
                if (m_device == info.m_device && m_module == info.m_module && !info.m_138 && !info.m_13c) {
                    installed = info.m_144;
                    available = info.m_144;
                    target = info.m_144;
                    isUpdated = 0;
                    isLanguageError = info.m_18 != info.m_14c;
                    installedLanguage = info.m_14c;
                    targetLanguage = info.m_14c;
                    break;
                }
            }
        }
    }
    m_info->m_stub.responseGetFileDetails(result, installed, available, target, isUpdated, isLanguageError, installedLanguage, targetLanguage);
}
