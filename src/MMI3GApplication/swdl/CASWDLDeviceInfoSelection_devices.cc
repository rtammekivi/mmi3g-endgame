/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoSelection.h"

extern const char sText[] __asm__("s_095b21f0");
extern const char sAudiInfoFile[] __asm__("s_095b2194");
extern const char sDefault[] __asm__("s_095b21a4");

void CASWDLDeviceInfoSelection::requestGetModules()
{
    CHBList<CHBString> modules;
    CHBList<int> states;
    CHBList<unsigned char> hardware;
    CASWDLDependencyContainer *dependencies = dataContainer->dependencies();
    if (m_device.isEmpty()) {
        const CSwdlDeviceVector &devices = dataContainer->devices();
        int count = dataContainer->moduleCount(-1);
        for (int i = 0; i < count; i++) {
            const CSwdlDevice &device = devices[dataContainer->selectedDevice()];
            modules.append(dataContainer->moduleName(i, -1).toHBString());
            const CSwdlModule &module = device.modules()[dataContainer->selectedModule()];
            states.append(dependencies->stateOf(device, module, toDeviceInfoState(dataContainer->moduleState(i, -1))));
            hardware.append(dataContainer->moduleHardware(i, -1));
        }
    } else {
        m_modules.clear();
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        for (int i = 0; i < infos.count(); i++) {
            if (m_device == infos[i].m_device) {
                const CASWDLFileCopyInfo &info = infos[i];
                if (indexOf(m_modules, info.m_module) == -1 && info.m_1c == info.m_18) {
                    m_modules.append(info.m_module);
                    modules.append(info.m_module);
                    states.append(dependencies->stateOf(info, toDeviceInfoState(stateOf(info.m_module))));
                    hardware.append(info.m_hardware);
                }
            }
        }
    }
    m_info->m_stub.responseGetModules(modules, states, hardware);
}

void CASWDLDeviceInfoSelection::requestGetDevices()
{
    int isUpdateMode = dataContainer->updateMode();
    CHBList<CHBString> names;
    CHBList<int> states;
    CASWDLDependencyContainer *dependencies = dataContainer->dependencies();
    const CSwdlDeviceVector &devices = dataContainer->devices();
    for (int i = 0; i < devices.count(); i++) {
        names.append(devices[i].displayName().toHBString());
        int state = toDeviceInfoState(devices[i].state());
        states.append(dependencies->stateOf(devices[i], state));
    }
    CHBList<CHBString> copied;
    m_devices.clear();
    const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
    for (int i = 0; i < infos.count(); i++) {
        const CHBString &device = infos[i].m_device;
        if (indexOf(m_devices, device) == -1) {
            int state = 255;
            int isRemoved = 1;
            int j;
            for (j = i; j < infos.count(); j++) {
                const CASWDLFileCopyInfo &info = infos[j];
                if (device == info.m_device && (info.m_144 != 0 || info.m_138 != 0)) {
                    isRemoved = 0;
                    break;
                }
            }
            int isIncompatible = 0;
            int isSelectable = 0;
            if (dataContainer->fileCopyManager()->isInMetaInfo(infos[i]) && infos[i].m_1c == infos[i].m_18)
                isSelectable = 1;
            for (j = i; j < infos.count(); j++) {
                const CASWDLFileCopyInfo &info = infos[j];
                CHBString key;
                key.format(sText, info.m_device.c_str(), info.m_module.c_str(), info.m_hardware);
                if (device == info.m_device) {
                    if (!isUpdateMode ? info.m_1c == info.m_18 || (isRemoved && info.m_144 == 0 && indexOf(copied, key) == -1) : info.m_13c != 0) {
                        isIncompatible = isIncompatible || dependencies->stateOf(info, toDeviceInfoState(info.m_1ac)) == 6;
                        dependencies->stateOf(info, toDeviceInfoState(info.m_1ac));
                        state = combinedState(state, info.m_1ac);
                        if (info.m_144 == 0) {
                            copied.append(key);
                            if (info.m_module != CHBString(sAudiInfoFile))
                                dataContainer->fileCopyManager()->setVersion(device, info.m_18);
                        }
                    } else if (info.m_1c == CHBString(sDefault)) {
                        state = combinedState(state, info.m_1ac);
                    }
                    int isPresent = dataContainer->fileCopyManager()->isInMetaInfo(info) && info.m_1c == info.m_18;
                    isSelectable = isSelectable || isPresent;
                }
            }
            if (!isSelectable)
                state = 3;
            if (state == 255) {
                if (isSelectable)
                    state = 1;
            }
            m_devices.append(device);
            names.append(device);
            states.append(isIncompatible ? 6 : toDeviceInfoState(state));
        }
    }
    m_info->m_stub.responseGetDevices(names, states);
}
