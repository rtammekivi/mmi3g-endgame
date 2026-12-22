/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9THBVectorI19TelPhonebookStorageEC1Ev=0x084be93c _ZN9THBVectorI19TelPhonebookStorageEC1Ei=0x08988ff8 _ZN9THBVectorI19TelPhonebookStorageEC1ERKS1_=0x084cd6d8 _ZN9THBVectorI19TelPhonebookStorageED1Ev=0x084bea9c _ZN9THBVectorI19TelPhonebookStorageEixEi=0x08989198 _ZNK9THBVectorI19TelPhonebookStorageEixEi=0x084beea8 _ZN9THBVectorI19TelPhonebookStorageE6removeEii=0x0899fce4 _ZN9THBVectorI19TelPhonebookStorageE6appendERKS0_=0x084bf96c _ZN9THBVectorI19TelPhonebookStorageEaSERKS1_=0x084cd800 _ZNK9THBVectorI19TelPhonebookStorageE7indexOfERKS0_=0x089889e8 _ZN9THBVectorI18CTelCallListDeviceEC1Ev=0x08988890 _ZN9THBVectorI18CTelCallListDeviceED1Ev=0x08988d68 _ZN9THBVectorI18CTelCallListDeviceE6appendERKS0_=0x0898af78 _ZN9THBVectorI23CPhonebookStorageDeviceEixEi=0x0899d804 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07824 __asm__("d_09d07824");
extern const CHBTraceInfo d_09d076c8 __asm__("d_09d076c8");
extern const CHBTraceInfo d_09d07740 __asm__("d_09d07740");
extern const CHBTraceInfo d_09d07734 __asm__("d_09d07734");
extern const CHBTraceInfo d_09d07788 __asm__("d_09d07788");
extern const CHBTraceInfo d_09d07704 __asm__("d_09d07704");
extern const CHBTraceInfo d_09d076e0 __asm__("d_09d076e0");
extern const CHBTraceInfo d_09d077c4 __asm__("d_09d077c4");
extern const char s_0970ba40[] __asm__("s_0970ba40");
extern const char s_0970ba64[] __asm__("s_0970ba64");
extern const char s_0970ba70[] __asm__("s_0970ba70");
extern const char s_0970b6d4[] __asm__("s_0970b6d4");
extern const char s_0970bab0[] __asm__("s_0970bab0");
extern const char s_0970badc[] __asm__("s_0970badc");
extern const char s_0970bb08[] __asm__("s_0970bb08");
extern const char s_0970bb1c[] __asm__("s_0970bb1c");
extern const char s_0970bb38[] __asm__("s_0970bb38");
extern const char s_0970bb50[] __asm__("s_0970bb50");
extern const char s_0970bb64[] __asm__("s_0970bb64");
extern const char s_0970bb78[] __asm__("s_0970bb78");
extern const char s_0970bb8c[] __asm__("s_0970bb8c");

void CPhonebookDownloadCtrlActionHandlerImpl::notifyDownloadFinished()
{
    CHBTrace trace(&d_09d07824);
    int me = 0;
    int sim = 0;
    CPhonebookStorageDeviceList &available = m_ctrl->getAvailableStorages();
    for (int i = 0; i < available.count(); i++) {
        if (available[i].m_storage == STORAGE_ME)
            me = available[i].m_deviceId;
        if (available[i].m_storage == STORAGE_SIM)
            sim = available[i].m_deviceId;
    }
    m_ctrl->getClient()->setDownloadAll(0);
    m_ctrl->getProfileManager().requestDownloadFinished(me, sim);
    m_ctrl->responseDownload(PBRESPONSE_OK);
}

void CPhonebookDownloadCtrlActionHandlerImpl::setDownloadedStorages()
{
    CHBTrace trace(&d_09d076c8);
    trace.info(s_0970ba40);
    CPhonebookStorageList storages(7);
    storages.append(STORAGE_LAST_DIALED);
    storages.append(STORAGE_RECEIVED);
    storages.append(STORAGE_MISSED);
    storages.append(STORAGE_SIMU_LAST_DIALED);
    storages.append(STORAGE_SIMU_MISSED);
    storages.append(STORAGE_SIMU_MISSED_UNSEEN);
    storages.append(STORAGE_SIMU_RECEIVED);
    m_ctrl->getClient()->getStorages() = storages;
}

void CPhonebookDownloadCtrlActionHandlerImpl::setReloadCS(const int &reload)
{
    CHBTrace trace(&d_09d07740);
    m_ctrl->getFSM().m_reload = reload;
    if (reload == 0) {
        CPhonebookStorageList none;
        m_ctrl->getFSM().m_reloadStorages = none;
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::addReloadStorages(const CPhonebookStorageList &storages)
{
    CHBTrace trace(&d_09d07734);
    CPhonebookStorageList reload(m_ctrl->getFSM().m_reloadStorages);
    if (storages.count() > 0)
        m_ctrl->getFSM().m_reload = 1;
    for (int i = 0; i < storages.count(); i++) {
        int missing = 1;
        for (int j = 0; missing && j < reload.count(); j++)
            missing = storages[i] == reload[j] ? 0 : missing;
        if (missing)
            reload.append(storages[i]);
    }
    m_ctrl->getFSM().m_reloadStorages = reload;
}

void CPhonebookDownloadCtrlActionHandlerImpl::autoStorageUpdate(const CPhonebookStorageList &storages)
{
    CHBTrace trace(&d_09d07788);
    trace.info(s_0970ba64);
    CPhonebookStorageList update(storages);
    int unseenMissing = update.indexOf(STORAGE_SIMU_MISSED) != -1 && update.indexOf(STORAGE_SIMU_MISSED_UNSEEN) == -1;
    if (unseenMissing)
        update.append(STORAGE_SIMU_MISSED_UNSEEN);
    int missedMissing = update.indexOf(STORAGE_SIMU_MISSED) == -1 && update.indexOf(STORAGE_SIMU_MISSED_UNSEEN) != -1;
    if (missedMissing)
        update.append(STORAGE_SIMU_MISSED);
    if (m_ctrl->getClient()) {
        CPhonebookStorageList saved;
        saved = m_ctrl->getClient()->getStorages();
        m_ctrl->getClient()->setStorages(update);
        notifyCallstackDLFinished();
        m_ctrl->getClient()->setStorages(saved);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::updateSimu()
{
    CHBTrace trace(&d_09d07704);
    if (m_ctrl->getClient()) {
        m_ctrl->getClient()->setDownloadAll(0);
        switch (m_ctrl->getPhone()->getDeviceInfo().m_type) {
        case 0:
        case 1:
        case 2: {
            CPhonebookStorageList storages(4);
            storages.append(STORAGE_SIMU_LAST_DIALED);
            storages.append(STORAGE_SIMU_MISSED);
            storages.append(STORAGE_SIMU_MISSED_UNSEEN);
            storages.append(STORAGE_SIMU_RECEIVED);
            autoStorageUpdate(storages);
            break;
        }
        default:
            trace.info(s_0970ba70);
            break;
        }
    } else {
        trace.error(s_0970b6d4);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::testLDAvailable()
{
    CHBTrace trace(&d_09d076e0);
    CPhonebookStorageList &supported = m_ctrl->getSupportedStorages();
    if (supported.indexOf(STORAGE_COMBINED_CALLS) == -1) {
        trace.info(s_0970bab0);
        m_ctrl->getFSM().processEvent(PBEVENT_LAST_DIALED_NEEDED);
    } else {
        trace.info(s_0970badc);
        int i = supported.indexOf(STORAGE_LAST_DIALED);
        if (i != -1)
            supported.removeAt(i);
        m_ctrl->getFSM().processEvent(PBEVENT_LAST_DIALED_NOT_NEEDED);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::notifyCallstackDLFinished()
{
    CHBTrace trace(&d_09d077c4);
    CTelCallListDeviceList lists;
    if (m_ctrl->getClient()) {
        for (int i = 0; i < m_ctrl->getClient()->getStorages().count(); i++) {
            int deviceId = 0;
            CPhonebookStorageDeviceList &available = m_ctrl->getAvailableStorages();
            for (int j = 0; j < available.count(); j++) {
                if (available[j].m_storage == m_ctrl->getClient()->getStorages()[i])
                    deviceId = available[j].m_deviceId;
            }
            if (deviceId) {
                CTelCallListDevice list;
                list.m_list = STORAGE_NONE;
                list.m_deviceId = deviceId;
                trace.info(s_0970bb08, deviceId);
                switch (m_ctrl->getClient()->getStorages()[i]) {
                case STORAGE_LAST_DIALED:
                case STORAGE_RECEIVED:
                case STORAGE_MISSED:
                case STORAGE_SIMU_LAST_DIALED:
                case STORAGE_SIMU_RECEIVED:
                case STORAGE_SIMU_MISSED:
                case STORAGE_SIMU_MISSED_UNSEEN:
                case STORAGE_COMBINED_CALLS:
                    list.m_list = m_ctrl->getClient()->getStorages()[i];
                    break;
                }
                if (list.m_list != STORAGE_NONE) {
                    trace.info(s_0970bb1c, list.m_list, list.m_deviceId);
                    lists.append(list);
                } else if (trace.isEnabled(64)) {
                    trace.debug(s_0970bb38, m_ctrl->getClient()->getStorages()[i]);
                }
            } else {
                trace.info(s_0970bb50);
            }
        }
        if (lists.count() > 0) {
            trace.info(s_0970bb64);
            const int &reload = m_ctrl->getFSM().m_reload;
            const CPhonebookStorageList &storages = m_ctrl->getFSM().m_reloadStorages;
            m_ctrl->getPhone()->m_callHistory.updateCallLists(lists, reload, storages);
        } else {
            trace.info(s_0970bb78);
        }
    } else {
        trace.error(s_0970bb8c);
    }
}
