/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoSummary.h"

extern const CHBTraceInfo traceSummary __asm__("d_09ce369c");
extern const char sText[] __asm__("s_095b23a8");
extern const char sText2[] __asm__("s_095b22e4");
extern const char sText3[] __asm__("s_095b22e8");
extern const char sSummaryOverviewNoFileCopyIncludedOKNOKNo[] __asm__("s_095b2428");

void CASWDLDeviceInfoSummary::requestGetModules()
{
    CHBList<CHBString> modules;
    CHBList<int> states;
    CHBList<unsigned char> hardware;
    if (m_device.isEmpty()) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        m_modules.clear();
        CSwdlString device = container->summaryDevice();
        int number = container->summaryDeviceNumber();
        CSwdlString otherDevice;
        if (device.isEmpty())
            return;
        CSwdlString module;
        CSwdlString otherModule;
        const CASWDLUpdateResultVector &results = CASWDownloadCtrlDataContainer::instance()->updateResults();
        unsigned count = results.count();
        for (unsigned i = 0; i < count; i++) {
            const CASWDLUpdateResult &result = results.at(i);
            module = result.m_module;
            if (!(device != result.m_device) && number == result.m_deviceIndex && (module.isEmpty() || !hasModule(module))) {
                unsigned installed;
                unsigned target;
                unsigned available;
                int state = result.state(installed, target, available, 0);
                for (unsigned j = i + 1; j < count; j++) {
                    const CASWDLUpdateResult &other = results.at(j);
                    otherDevice = other.m_device;
                    otherModule = other.m_module;
                    if (!otherDevice.isEmpty() && otherDevice.compare(device, 1) == 0 && other.m_deviceIndex == number && otherModule.compare(module, 1) == 0)
                        state = combinedResult(other.state(installed, target, available, 0), state);
                }
                if (!module.isEmpty()) {
                    modules.append(module.toHBString());
                    states.append(summaryState(state));
                    addModule(module);
                    hardware.append(result.m_hardware);
                }
            }
        }
    } else {
        m_copyModules.clear();
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        for (int i = 0; i < infos.count(); i++) {
            if (m_device == infos[i].m_device && (infos[i].m_138 || infos[i].m_13c) && indexOf(m_copyModules, infos[i].m_module) == -1) {
                m_copyModules.append(infos[i].m_module);
                modules.append(infos[i].m_module);
                states.append(summaryState(copyResult(infos[i])));
                hardware.append(infos[i].m_hardware);
            }
        }
        for (int i = 0; i < infos.count(); i++) {
            if (m_device == infos[i].m_device && !infos[i].m_138 && !infos[i].m_13c && indexOf(m_copyModules, infos[i].m_module) == -1) {
                m_copyModules.append(infos[i].m_module);
                modules.append(infos[i].m_module);
                states.append(summaryState(copyResult(infos[i])));
                hardware.append(infos[i].m_hardware);
            }
        }
    }
    m_info->m_stub.responseGetModules(modules, states, hardware);
}

void CASWDLDeviceInfoSummary::requestGetDevices()
{
    CHBTrace trace(&traceSummary);
    CHBList<CHBString> names;
    CHBList<int> states;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    const CASWDLUpdateResultVector &results = container->updateResults();
    unsigned count = results.count();
    int updated = 0;
    int failed = 0;
    int unchanged = 0;
    m_devices.clear();
    CSwdlString otherDevice;
    CSwdlString device;
    CSwdlString entry;
    CSwdlString name;
    CSwdlString suffix;
    for (unsigned i = 0; i < count; i++) {
        const CASWDLUpdateResult &result = results[i];
        device = result.m_device;
        int number = result.m_deviceIndex;
        suffix = CSwdlString(sText);
        suffix << CSwdlString(sText2) << number << CSwdlString(sText3);
        entry = device + suffix;
        name = device;
        if (number > 0) {
            suffix = CSwdlString(sText);
            suffix << number;
            name.append(suffix);
        }
        if (!device.isEmpty() && !hasDevice(entry) && !container->isSkipped(device, number)) {
            addDevice(entry);
            int detail = 255;
            unsigned installed;
            unsigned target;
            unsigned available;
            int state = result.state(installed, target, available, &detail);
            int total = combinedResult(0, state);
            for (unsigned j = i + 1; j < count; j++) {
                const CASWDLUpdateResult &other = results[j];
                otherDevice = other.m_device;
                if (!otherDevice.isEmpty() && otherDevice.compare(device, 1) == 0 && other.m_deviceIndex == number) {
                    int otherState = other.state(installed, target, available, &detail);
                    total = combinedResult(total, otherState);
                    state = combinedResult(otherState, state);
                }
            }
            if (state == 0)
                unchanged++;
            else if (state == 1)
                updated++;
            else if (state == 2)
                failed++;
            names.append(CHBString(name.c_str()));
            states.append(summaryState(state));
        }
    }
    trace.info(sSummaryOverviewNoFileCopyIncludedOKNOKNo, updated, failed, unchanged);
    m_copyDevices.clear();
    const CASWDLFileCopyInfoVector &infos = *container->fileCopyManager()->infos();
    for (int i = 0; i < infos.count(); i++) {
        const CHBString &copyDevice = infos[i].m_device;
        if (indexOf(m_copyDevices, copyDevice) == -1) {
            m_copyDevices.append(copyDevice);
            names.append(copyDevice);
            int state = 0;
            for (int j = 0; j < infos.count(); j++) {
                const CASWDLFileCopyInfo &info = infos[j];
                if (copyDevice == info.m_device && (info.m_138 || info.m_13c))
                    state = combinedResult(copyResult(info), state);
            }
            states.append(summaryState(state));
        }
    }
    m_info->m_stub.responseGetDevices(names, states);
}
