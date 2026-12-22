/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9THBVectorI19TelPhonebookStorageEC1Ei=0x08988ff8 _ZN9THBVectorI19TelPhonebookStorageED1Ev=0x084bea9c _ZNK9THBVectorI19TelPhonebookStorageEixEi=0x084beea8 _ZN9THBVectorI19TelPhonebookStorageE6resizeEiRKS0_=0x084bf800 _ZN9THBVectorI19TelPhonebookStorageE6appendERKS0_=0x084bf96c _ZN9THBVectorI23CPhonebookStorageDeviceEixEi=0x0899d804 _ZN9THBVectorI23CPhonebookStorageDeviceE6resizeEiRKS0_=0x0899fed4 _ZN9THBVectorI23CPhonebookStorageDeviceE6appendERKS0_=0x089a157c _ZNK9THBVectorIiEixEi=0x080a0610 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d078c0 __asm__("d_09d078c0");
extern const CHBTraceInfo d_09d07920 __asm__("d_09d07920");
extern const CHBTraceInfo d_09d0792c __asm__("d_09d0792c");
extern const CHBTraceInfo d_09d078f0 __asm__("d_09d078f0");
extern const char s_0970d110[] __asm__("s_0970d110");
extern const char s_0970d130[] __asm__("s_0970d130");
extern const char s_0970d150[] __asm__("s_0970d150");
extern const char s_0970d274[] __asm__("s_0970d274");
extern const char s_0970d2a8[] __asm__("s_0970d2a8");

void CPhonebookDeviceClient::resetSupportedStorages()
{
    CHBTrace trace(&d_09d078c0);
    trace.info(s_0970d110);
    CPhonebookStorageList &supported = m_ctrl->getSupportedStorages();
    supported.removeAll();
    supported.append(STORAGE_SIM);
    supported.append(STORAGE_ME);
    supported.append(STORAGE_LAST_DIALED);
    supported.append(STORAGE_COMBINED_CALLS);
    supported.append(STORAGE_RECEIVED);
    supported.append(STORAGE_MISSED);
    supported.append(STORAGE_SIMU_LAST_DIALED);
    supported.append(STORAGE_SIMU_RECEIVED);
    supported.append(STORAGE_SIMU_MISSED);
    supported.append(STORAGE_SIMU_MISSED_UNSEEN);
}

void CPhonebookDeviceClient::responseGetSupportedStorages(const int &, const CPhonebookStorageList &storages)
{
    CHBTrace trace(&d_09d07920);
    CPhonebookStorageList &supported = m_ctrl->getSupportedStorages();
    supported.removeAll();
    supported.append(STORAGE_SIM);
    supported.append(STORAGE_ME);
    supported.append(STORAGE_LAST_DIALED);
    supported.append(STORAGE_COMBINED_CALLS);
    supported.append(STORAGE_RECEIVED);
    supported.append(STORAGE_MISSED);
    supported.append(STORAGE_SIMU_LAST_DIALED);
    supported.append(STORAGE_SIMU_RECEIVED);
    supported.append(STORAGE_SIMU_MISSED);
    supported.append(STORAGE_SIMU_MISSED_UNSEEN);
    for (int i = 0; i < storages.count(); i++)
        trace.info(s_0970d130, storages[i]);
    m_ctrl->getFSM().responseSupportedStorages();
}

void CPhonebookDeviceClient::responseGetAvailableStorages(const int &, const CPhonebookStorageList &storages, const THBVector<int> &deviceIds)
{
    CHBTrace trace(&d_09d0792c);
    CPhonebookStorageDeviceList &available = m_ctrl->getAvailableStorages();
    available.removeAll();
    for (int i = 0; i < storages.count(); i++) {
        trace.info(s_0970d150, storages[i], deviceIds[i]);
        CPhonebookStorageDevice device;
        device.m_storage = storages[i];
        device.m_deviceId = deviceIds[i];
        available.append(device);
    }
    m_ctrl->getFSM().responseAvailableStorages();
}

void CPhonebookDeviceClient::responseStorageUpdate(const TelPhonebookStorage &storage, int deviceId)
{
    CHBTrace trace(&d_09d078f0);
    CPhonebookStorageDeviceList &available = m_ctrl->getAvailableStorages();
    int i = 0;
    int replaced = 0;
    for (; i < available.count(); i++) {
        if (available[i].m_storage == storage) {
            const CPhonebookStorageDevice &replacedDevice = available[i];
            trace.info(s_0970d274, replacedDevice.m_deviceId, deviceId, storage);
            available[i].m_deviceId = deviceId;
            replaced = 1;
            break;
        }
    }
    if (!replaced) {
        trace.info(s_0970d2a8, storage, deviceId);
        CPhonebookStorageDevice device;
        device.m_deviceId = deviceId;
        device.m_storage = storage;
        available.append(device);
    }
    CPhonebookStorageList update(1);
    update.append(storage);
    m_ctrl->getFSM().triggerAutoStorageUpdate(update);
}
