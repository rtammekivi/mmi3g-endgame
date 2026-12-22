/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9THBVectorI19TelPhonebookStorageEC1Ei=0x08988ff8 _ZN9THBVectorI19TelPhonebookStorageED1Ev=0x084bea9c _ZN9THBVectorI19TelPhonebookStorageEixEi=0x08989198 _ZNK9THBVectorI19TelPhonebookStorageEixEi=0x084beea8 _ZN9THBVectorI19TelPhonebookStorageE6appendERKS0_=0x084bf96c */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d078b4 __asm__("d_09d078b4");
extern const CHBTraceInfo d_09d077f4 __asm__("d_09d077f4");
extern const CHBTraceInfo d_09d077e8 __asm__("d_09d077e8");
extern const CHBTraceInfo d_09d0780c __asm__("d_09d0780c");
extern const CHBTraceInfo d_09d077d0 __asm__("d_09d077d0");
extern const CHBTraceInfo d_09d078a8 __asm__("d_09d078a8");
extern const char s_0970b4b8[] __asm__("s_0970b4b8");
extern const char s_0970b4cc[] __asm__("s_0970b4cc");
extern const char s_0970b6d4[] __asm__("s_0970b6d4");
extern const char s_0970b96c[] __asm__("s_0970b96c");
extern const char s_0970b97c[] __asm__("s_0970b97c");
extern const char s_0970b9a8[] __asm__("s_0970b9a8");
extern const char s_0970b9f4[] __asm__("s_0970b9f4");
extern const char s_0970ba84[] __asm__("s_0970ba84");
extern const char s_0970ba98[] __asm__("s_0970ba98");

void CPhonebookDownloadCtrlActionHandlerImpl::download(const CPhonebookStorageList &storages)
{
    CHBTrace trace(&d_09d078b4);
    trace.info(s_0970b4b8);
    if (m_ctrl->getClient()) {
        m_ctrl->getClient()->setStorages(storages);
        m_ctrl->getClient()->requestDownload(storages);
    } else {
        trace.error(s_0970b4cc);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::requestAvailableStorages()
{
    CHBTrace trace(&d_09d077f4);
    if (m_ctrl->getClient()) {
        m_ctrl->getClient()->resetSupportedStorages();
        m_ctrl->getClient()->requestAvailableStorages();
        m_ctrl->getFSM().m_storagesRequested = 1;
    } else {
        trace.error(s_0970b6d4);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::requestSupportedStorages()
{
    CHBTrace trace(&d_09d077e8);
    if (m_ctrl->getClient())
        m_ctrl->getClient()->requestSupportedStorages();
    else
        trace.error(s_0970b6d4);
}

void CPhonebookDownloadCtrlActionHandlerImpl::switchTables()
{
    CHBTrace trace(&d_09d0780c);
    if (m_ctrl->getClient()) {
        for (int i = 0; i < m_ctrl->getClient()->getStorages().count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_0970b96c, m_ctrl->getClient()->getStorages()[i]);
        }
        m_ctrl->getClient()->requestSwitch(m_ctrl->getClient()->getStorages());
    } else {
        trace.error(s_0970b97c);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::downloadCallstack(const CPhonebookStorageList &storages)
{
    CHBTrace trace(&d_09d077d0);
    int direct = 1;
    for (int i = 0; i < storages.count(); i++) {
        if (storages[i] == STORAGE_ME) {
            trace.error(s_0970b9a8);
            direct = 0;
        }
        if (storages[i] == STORAGE_SIM) {
            trace.error(s_0970b9f4);
            direct = 0;
        }
    }
    if (direct)
        download(storages);
    else
        m_ctrl->getFSM().processEvent(PBEVENT_LOCK_REQUIRED);
}

void CPhonebookDownloadCtrlActionHandlerImpl::downloadAll()
{
    CHBTrace trace(&d_09d078a8);
    CPhonebookStorageList &supported = m_ctrl->getSupportedStorages();
    CPhonebookStorageList storages(supported.count());
    for (int i = 0; i < supported.count(); i++) {
        switch (supported[i]) {
        case STORAGE_LAST_DIALED:
        case STORAGE_RECEIVED:
        case STORAGE_MISSED:
        case STORAGE_SIMU_LAST_DIALED:
        case STORAGE_SIMU_RECEIVED:
        case STORAGE_SIMU_MISSED:
        case STORAGE_SIMU_MISSED_UNSEEN:
        case STORAGE_COMBINED_CALLS:
            trace.info(s_0970ba84, supported[i]);
            break;
        default:
            trace.info(s_0970ba98, supported[i]);
            storages.append(supported[i]);
            break;
        }
    }
    m_ctrl->getClient()->setDownloadAll(1);
    download(storages);
}
