/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CSwdlDeviceVectorC1EPv=0x0865807c _ZN17CSwdlModuleVectorC1Eii=0x08644dac _ZN17CSwdlModuleVectorD1Ev=0x086435c4 _ZN11CSwdlModuleC1ERK11CSwdlStringhii=0x086df2d8 _ZN11CSwdlModuleD1Ev=0x086df378 _ZN11CSwdlDeviceC1ERK11CSwdlStringS2_S2_ih=0x0865afc0 _ZN11CSwdlDeviceD1Ev=0x0865af10 */
#include "CASWDLFileCopyManager.h"

extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sModuleKey[] __asm__("s_095b0bbc");
extern const char sAudiInfoFile[] __asm__("s_095b0f44");

CSwdlDeviceVector CASWDLFileCopyManager::devices()
{
    CSwdlDeviceVector devices(&m_semaphore);
    CHBList<CHBString> listed;
    CHBList<CHBString> done;
    const CASWDLFileCopyInfoVector *infos = m_infos;
    for (int i = 0; i < infos->count(); i++) {
        const CHBString &device = (*infos)[i].m_device;
        if (indexOf(done, device) == -1) {
            CSwdlModuleVector modules(1, 1);
            CSwdlString partNumber;
            CSwdlString serialNumber;
            unsigned char count = 0;
            int state = 255;
            int j;
            for (j = i; j < infos->count(); j++) {
                const CASWDLFileCopyInfo &info = (*infos)[j];
                CHBString key;
                key.format(sModuleKey, info.m_device.c_str(), info.m_module.c_str(), info.m_hardware);
                if (device == info.m_device) {
                    if (info.m_1c == info.m_18 || (info.m_144 == 0 && indexOf(listed, key) == -1)) {
                        count++;
                        if (info.m_module != CHBString(sAudiInfoFile)) {
                            if (!serialNumber.isEmpty()) {
                                int isDifferent = (serialNumber == CSwdlString(info.m_1c)) ^ 1;
                                if (isDifferent)
                                    hbAssertFailed(1145, sSourceFile);
                            } else {
                                serialNumber = CSwdlString(info.m_1c);
                            }
                            if (!partNumber.isEmpty()) {
                                int isDifferent = (partNumber == CSwdlString(info.m_14c)) ^ 1;
                                if (isDifferent)
                                    hbAssertFailed(1149, sSourceFile);
                            } else {
                                partNumber = CSwdlString(info.m_14c);
                            }
                        }
                        state = combinedState(state, info.m_1ac);
                        if (info.m_144 == 0) {
                            listed.append(key);
                            if (info.m_module != CHBString(sAudiInfoFile))
                                setVersion(device, info.m_18);
                        }
                        CSwdlModule module(CSwdlString(info.m_module), info.m_hardware, 0, info.m_144);
                        module.m_isApplicationCurrent = info.m_1ac;
                        module.setState(info.m_1ac);
                        module.m_targetApplication = info.m_version;
                        modules.append(module);
                    }
                }
            }
            CSwdlDevice entry(CSwdlString(device), partNumber, serialNumber, state, count);
            for (j = 0; j < modules.count(); j++)
                entry.addModule(modules[j]);
            devices.append(entry);
            done.append(device);
        }
    }
    return devices;
}
