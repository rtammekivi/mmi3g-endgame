/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjEC1Ev=0x08073e7c _ZN7CHBListIjED1Ev=0x0804d504 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoSelection.h"

extern const CHBTraceInfo traceSetDevice __asm__("d_09ce3678");
extern const CHBTraceInfo traceSetModule __asm__("d_09ce366c");
extern const char sEmpty[] __asm__("s_095b2150");
extern const char sSelectionSelectedDevice[] __asm__("s_095b2154");
extern const char sDefault[] __asm__("s_095b21a4");
extern const char sSelectionSelectedModule[] __asm__("s_095b21ac");

static inline int isCopied(int state)
{
    return state == 0 || state == 3;
}

void CASWDLDeviceInfoSelection::requestGetFileDetails(const unsigned short &)
{
    CHBList<CHBString> names;
    m_info->m_stub.responseGetFileDetails(0, 0, 0, 0, 0, 0, CHBString(sEmpty), CHBString(sEmpty));
}

void CASWDLDeviceInfoSelection::requestSetDevice(const unsigned char &index)
{
    CHBTrace trace(&traceSetDevice);
    if (index < dataContainer->devices().count()) {
        dataContainer->selectDevice(index);
        m_device = sEmpty;
        if (trace.isEnabled(64))
            trace.debug(sSelectionSelectedDevice, dataContainer->devices()[index].name().c_str());
    } else {
        m_device = m_devices[index - dataContainer->devices().count()];
        if (trace.isEnabled(64))
            trace.debug(sSelectionSelectedDevice, m_device.c_str());
    }
    dataContainer->fileCopyManager()->setCurrentDevice(m_device);
}

int CASWDLDeviceInfoSelection::stateOf(const CHBString &module) const
{
    const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
    for (int i = 0; i < infos.count(); i++) {
        const CASWDLFileCopyInfo &info = infos[i];
        if (m_device == info.m_device && module == info.m_module && isCopied(info.m_1ac))
            return info.m_1ac;
    }
    return 1;
}

void CASWDLDeviceInfoSelection::requestToggleSelection(const unsigned char &mode)
{
    if (!dataContainer->isStarted()) {
        if (m_module.isEmpty()) {
            dataContainer->toggleSelection(mode);
        } else if (mode == 1) {
            const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
            for (int i = 0; i < infos.count(); i++) {
                const CASWDLFileCopyInfo &info = infos[i];
                if (m_device == info.m_device && m_module == info.m_module) {
                    if (info.m_1c == info.m_18 || info.m_1c == CHBString(sDefault)) {
                        CASWDLFileCopyManager *manager = dataContainer->fileCopyManager();
                        if (info.m_1c == CHBString(sDefault))
                            manager->selectVersion(0, info.m_18);
                        manager->toggle(i);
                        break;
                    }
                }
            }
        }
    }
    dataContainer->dependencies()->clear();
    dataContainer->updateCompatibilityInfo();
    requestGetAdditionalInfo();
}

void CASWDLDeviceInfoSelection::requestSetModule(const unsigned char &index)
{
    CHBTrace trace(&traceSetModule);
    if (m_device.isEmpty()) {
        dataContainer->selectModule(index);
        m_module = sEmpty;
        if (trace.isEnabled(64))
            trace.debug(sSelectionSelectedModule, const_cast<CSwdlModuleVector &>(dataContainer->devices()[dataContainer->selectedDevice()].modules())[index].name().c_str());
    } else {
        m_module = m_modules[index];
        if (trace.isEnabled(64))
            trace.debug(sSelectionSelectedModule, m_module.c_str());
    }
}

void CASWDLDeviceInfoSelection::requestGetAdditionalInfo()
{
    CHBList<int> states;
    CASWDLDependencyContainer *dependencies = dataContainer->dependencies();
    if (m_module.isEmpty()) {
        const CSwdlDeviceVector &devices = dataContainer->devices();
        const CSwdlDevice &device = devices[dataContainer->selectedDevice()];
        const CSwdlModule &installed = device.modules()[dataContainer->selectedModule()];
        states.append(dependencies->stateOf(device, installed, 0, toDeviceInfoState(dataContainer->installedState())));
        const CSwdlModule &available = device.modules()[dataContainer->selectedModule()];
        int state = dependencies->stateOf(device, available, 1, toDeviceInfoState(dataContainer->availableState()));
        states.append(state);
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        int i;
        for (i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module) {
                if (info.m_1c == info.m_18 || info.m_1c == CHBString(sDefault)) {
                    states.append(3);
                    states.append(dependencies->stateOf(info, toDeviceInfoState(info.m_1ac)));
                    break;
                }
            }
        }
        if (i >= infos.count()) {
            states.append(3);
            states.append(3);
        }
    }
    m_info->m_stub.responseGetAdditionalInfo(states);
}

void CASWDLDeviceInfoSelection::requestGetTargetVersions()
{
    CHBList<unsigned> versions;
    if (m_module.isEmpty()) {
        versions.append(dataContainer->installedTargetVersion());
        versions.append(dataContainer->availableTargetVersion());
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        int i;
        for (i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module) {
                if (info.m_1c == info.m_18 || info.m_1c == CHBString(sDefault)) {
                    versions.append(0);
                    versions.append(info.m_version);
                    break;
                }
            }
        }
        if (i >= infos.count()) {
            versions.append(0);
            versions.append(0);
        }
    }
    m_info->m_stub.responseGetTargetVersions(versions);
}

void CASWDLDeviceInfoSelection::requestGetVersions()
{
    CHBList<unsigned> versions;
    if (m_module.isEmpty()) {
        versions.append(dataContainer->installedVersion());
        versions.append(dataContainer->availableVersion());
    } else {
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        for (int i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device && m_module == info.m_module) {
                if (info.m_1c == info.m_18 || info.m_1c == CHBString(sDefault)) {
                    versions.append(0);
                    versions.append(info.m_144);
                    break;
                }
            }
        }
    }
    m_info->m_stub.responseGetVersions(versions);
}
