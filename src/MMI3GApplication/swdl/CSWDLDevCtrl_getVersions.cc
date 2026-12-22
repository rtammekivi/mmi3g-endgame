/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListC1Ev=0x080642b0 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN12CSwdlIntListC1Ev=0x08073e7c _ZN12CSwdlIntListD1Ev=0x0804d504 _ZN13CSwdlByteListC1Ev=0x08085636 _ZN13CSwdlByteListD1Ev=0x0808588c _ZN11CSwdlStringD1Ev=0x08609ae0 */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"

extern const CHBTraceInfo tiTrace __asm__("d_09ce3378");

CSwdlStringList collectDevices()
{
    CHBTrace trace(&tiTrace);
    CSwdlStringList names;
    CASWDLDeviceTable *devices = dataContainer->deviceTable();
    for (int i = 0; i < devices->count(); i++)
        names.append(devices->at(i).displayName().string());
    CSwdlStringList others;
    CASWDLModuleTable *modules = dataContainer->metaInfo()->modules();
    for (int i = 0; i < modules->count(); i++) {
        const CHBString &device = modules->at(i).m_device;
        if (others.indexOf(device) == -1) {
            others.append(device);
            names.append(device);
        }
    }
    return names;
}

void CSWDLDevCtrl::requestGetDevices()
{
    CSPSwdlDevCtrlDebug::requestGetDevices();
    CSPSwdlDevCtrlDebug::responseGetDevices(collectDevices());
}

void CSWDLDevCtrl::requestGetDeviceName(const int &device)
{
    CSPSwdlDevCtrlDebug::requestGetDeviceName(device);
    CSPSwdlDevCtrlDebug::responseGetDeviceName(deviceName(device));
}

void CSWDLDevCtrl::requestGetVersionsForDevice(const int &device)
{
    CSPSwdlDevCtrlDebug::requestGetDeviceName(device);
    CHBString name;
    CSwdlStringList modules;
    CSwdlIntList current;
    CSwdlIntList target;
    int state;
    collectVersions(name, device, state, modules, current, target);
    CSPSwdlDevCtrlDebug::responseGetVersionsForDevice(name, device, state, modules, current, target);
}

CSwdlIntList collectModuleVersions(const unsigned char &device, const unsigned char &module)
{
    CSwdlIntList versions;
    if (device < dataContainer->deviceTable()->count()) {
        versions.append(dataContainer->installedVersion(device, module));
        versions.append(dataContainer->availableVersion(device, module));
    } else {
        CSwdlStringList devices;
        CASWDLModuleTable *table = dataContainer->metaInfo()->modules();
        for (int i = 0; i < table->count(); i++) {
            const CHBString &name = table->at(i).m_device;
            if (devices.indexOf(name) == -1)
                devices.append(name);
        }
        int index = device - dataContainer->deviceTable()->count();
        CHBString deviceName(devices[index]);
        CSwdlStringList modules;
        for (int i = 0; i < table->count(); i++) {
            if (deviceName == table->at(i).m_device && modules.indexOf(table->at(i).m_module) == -1) {
                modules.append(table->at(i).m_module);
                if (module == modules.count()) {
                    versions.append(0);
                    versions.append(table->at(i).m_version);
                    break;
                }
            }
        }
    }
    return versions;
}

void CSWDLDevCtrl::requestGetVersions(const unsigned char &device, const unsigned char &module)
{
    CSPSwdlDevCtrlDebug::requestGetVersions(device, module);
    CSPSwdlDevCtrlDebug::responseGetVersions(collectModuleVersions(device, module), device, module);
}

CSwdlStringList collectModules(const unsigned char &device, CSwdlByteList &instances)
{
    CHBTrace trace(&tiTrace);
    CSwdlStringList names;
    if (device < dataContainer->deviceTable()->count()) {
        int count = dataContainer->moduleCount(device);
        for (int i = 0; i < count; i++) {
            names.append(dataContainer->moduleName(i, device).string());
            instances.append(dataContainer->moduleInstance(i, device));
        }
    } else {
        CSwdlStringList devices;
        CASWDLModuleTable *table = dataContainer->metaInfo()->modules();
        for (int i = 0; i < table->count(); i++) {
            const CHBString &name = table->at(i).m_device;
            if (devices.indexOf(name) == -1)
                devices.append(name);
        }
        int index = device - dataContainer->deviceTable()->count();
        CHBString deviceName(devices[index]);
        CSwdlStringList modules;
        for (int i = 0; i < table->count(); i++) {
            if (deviceName == table->at(i).m_device && modules.indexOf(table->at(i).m_module) == -1) {
                modules.append(table->at(i).m_module);
                names.append(table->at(i).m_module);
                instances.append(table->at(i).m_instance);
            }
        }
    }
    return names;
}

void CSWDLDevCtrl::requestGetModules(const unsigned char &device)
{
    CSPSwdlDevCtrlDebug::requestGetModules(device);
    CSwdlByteList instances;
    CSPSwdlDevCtrlDebug::responseGetModules(collectModules(device, instances), instances, device);
}
