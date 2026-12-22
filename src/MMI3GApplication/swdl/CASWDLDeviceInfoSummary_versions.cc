/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjEC1Ev=0x08073e7c _ZN7CHBListIjED1Ev=0x0804d504 */
#include "CASWDLDeviceInfoSummary.h"

extern const char sApplication[] __asm__("s_095b2410");
extern const char sBootloader[] __asm__("s_095b241c");

void CASWDLDeviceInfoSummary::requestGetAdditionalInfo()
{
    CHBList<int> states;
    if (m_module.isEmpty()) {
        int bootloader = 0;
        int application = 0;
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        m_files.clear();
        const CASWDLUpdateResultVector &results = CASWDownloadCtrlDataContainer::instance()->updateResults();
        CSwdlString device = container->summaryDevice();
        int number = container->summaryDeviceNumber();
        CSwdlString text;
        if (device.isEmpty())
            return;
        CSwdlString module = m_modules[container->selectedModule()];
        CSwdlString file;
        CSwdlString version;
        unsigned count = results.count();
        for (unsigned i = 0; i < count; i++) {
            const CASWDLUpdateResult &result = results[i];
            CSwdlString name = result.m_module;
            file = CSwdlString(result.m_isApplication ? sApplication : sBootloader);
            if (device != result.m_device || number != result.m_deviceIndex || module.isEmpty() || module != name || hasFile(file))
                continue;
            int detail = 255;
            unsigned installed;
            unsigned target;
            unsigned available;
            int state = result.state(installed, target, available, &detail);
            if (result.m_isApplication)
                application = state;
            else
                bootloader = state;
        }
        states.append(summaryState(bootloader));
        states.append(summaryState(application));
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        int i;
        for (i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module && (info.m_138 || info.m_13c)) {
                states.append(1);
                states.append(summaryState(copyResult(info)));
                break;
            }
        }
        if (i >= infos.count()) {
            for (int j = 0; j < infos.count(); j++) {
                const CASWDLFileCopyInfo &info = infos[j];
                if (m_device == info.m_device && m_module == info.m_module && !info.m_138 && !info.m_13c) {
                    states.append(1);
                    states.append(summaryState(copyResult(info)));
                    break;
                }
            }
        }
    }
    m_info->m_stub.responseGetAdditionalInfo(states);
}

void CASWDLDeviceInfoSummary::requestGetTargetVersions()
{
    CHBList<unsigned> versions;
    if (m_module.isEmpty()) {
        unsigned bootloader = 0;
        unsigned application = 0;
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        m_files.clear();
        const CASWDLUpdateResultVector &results = CASWDownloadCtrlDataContainer::instance()->updateResults();
        CSwdlString device = container->summaryDevice();
        int number = container->summaryDeviceNumber();
        CSwdlString text;
        if (device.isEmpty())
            return;
        CSwdlString module = m_modules[container->selectedModule()];
        CSwdlString file;
        CSwdlString version;
        unsigned count = results.count();
        for (unsigned i = 0; i < count; i++) {
            const CASWDLUpdateResult &result = results[i];
            CSwdlString name = result.m_module;
            file = CSwdlString(result.m_isApplication ? sApplication : sBootloader);
            if (device != result.m_device || number != result.m_deviceIndex || module.isEmpty() || module != name || hasFile(file))
                continue;
            int detail = 255;
            unsigned installed;
            unsigned target;
            unsigned available;
            result.state(installed, target, available, &detail);
            if (result.m_isApplication)
                application = available;
            else
                bootloader = available;
        }
        versions.append(bootloader);
        versions.append(application);
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        int i;
        for (i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module && (info.m_138 || info.m_13c)) {
                versions.append(0);
                versions.append(info.m_148);
                break;
            }
        }
        if (i >= infos.count()) {
            for (int j = 0; j < infos.count(); j++) {
                const CASWDLFileCopyInfo &info = infos[j];
                if (m_device == info.m_device && m_module == info.m_module && !info.m_138 && !info.m_13c) {
                    versions.append(0);
                    versions.append(info.m_148);
                    break;
                }
            }
        }
    }
    m_info->m_stub.responseGetTargetVersions(versions);
}

void CASWDLDeviceInfoSummary::requestGetVersions()
{
    CHBList<unsigned> versions;
    if (m_module.isEmpty()) {
        unsigned bootloader = 0;
        unsigned application = 0;
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        m_files.clear();
        const CASWDLUpdateResultVector &results = CASWDownloadCtrlDataContainer::instance()->updateResults();
        CSwdlString device = container->summaryDevice();
        int number = container->summaryDeviceNumber();
        CSwdlString text;
        if (device.isEmpty())
            return;
        CSwdlString module = m_modules[container->selectedModule()];
        CSwdlString file;
        CSwdlString version;
        unsigned count = results.count();
        for (unsigned i = 0; i < count; i++) {
            const CASWDLUpdateResult &result = results[i];
            CSwdlString name = result.m_module;
            file = CSwdlString(result.m_isApplication ? sApplication : sBootloader);
            if (device != result.m_device || number != result.m_deviceIndex || module.isEmpty() || module != name || hasFile(file))
                continue;
            int detail = 255;
            unsigned installed;
            unsigned target;
            unsigned available;
            result.state(installed, target, available, &detail);
            if (result.m_isApplication)
                application = installed;
            else
                bootloader = installed;
        }
        versions.append(bootloader);
        versions.append(application);
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        int i;
        for (i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module && (info.m_138 || info.m_13c)) {
                versions.append(0);
                versions.append(info.m_130);
                break;
            }
        }
        if (i >= infos.count()) {
            for (int j = 0; j < infos.count(); j++) {
                const CASWDLFileCopyInfo &info = infos[j];
                if (m_device == info.m_device && m_module == info.m_module && !info.m_138 && !info.m_13c) {
                    versions.append(0);
                    versions.append(info.m_144);
                    break;
                }
            }
        }
    }
    m_info->m_stub.responseGetVersions(versions);
}
