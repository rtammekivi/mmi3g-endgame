/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CIdListD1Ev=0x080728e0 _ZN13CSmsFolderMapD1Ev=0x08834018 _ZN9CSmsEntryD1Ev=0x08961efc _ZN19CSmsSortedEntryListC1Ei=0x08963c08 _ZN19CSmsSortedEntryListD1Ev=0x08963c38 _ZN13CSmsFolderMapC1Ev=0x089624f8 _ZN10CSmsFolderC1Ev=0x0907b086 _ZN7CIdListC1ERKS_=0x0831b288 */
#include "CSmsPresentationController.h"

extern const CHBTraceInfo traceStoragesChanged __asm__("d_09d05704");
extern const CHBTraceInfo traceStatusChanged __asm__("d_09d05668");
extern const CHBTraceInfo traceMessageReceived __asm__("d_09d056c8");
extern const CHBTraceInfo traceMessagesDeleted __asm__("d_09d056a4");
extern const CHBTraceInfo traceMessageSent __asm__("d_09d056b0");
extern const CHBTraceInfo traceMessageStored __asm__("d_09d05710");
extern const char sUnkownStorage[] __asm__("s_096ec780");
extern const char sCouldNotFindOldMessageForStatus[] __asm__("s_096ec794");
extern const char sCouldNotFindDevice[] __asm__("s_096ec7c4");
extern const char sNoStorageFoundForIncomingSms[] __asm__("s_096ec7dc");
extern const char sIncomingMessageBelongsToStorageDevIDMsg[] __asm__("s_096ec800");
extern const char sMessageWithIndexAlreadyExitsReplaceSms[] __asm__("s_096ec848");
extern const char sCouldNotFindAdditionalData[] __asm__("s_096ec87c");
extern const char sRespDelete[] __asm__("s_096ec89c");
extern const char sRespDeleteAll[] __asm__("s_096ec8ac");
extern const char sSendMessageBelongsToStorageDevIDMsg[] __asm__("s_096ec8c0");
extern const char sSmsHasZeroIndexSmsHasNot[] __asm__("s_096ec914");
extern const char sNoStorageFoundForSendSms[] __asm__("s_096ec944");
extern const char sSendSmFailed[] __asm__("s_096ec964");
extern const char sWriteSmFailed[] __asm__("s_096ec974");
extern const char sNoStorageFoundForWriteSms[] __asm__("s_096ec988");
extern const char sWrittenMessageBelongsToStorageDevIDMsg[] __asm__("s_096ec9a8");

void CSmsPresentationController::storagesChanged(CSmsStorageBuffer &storages)
{
    CHBTrace trace(&traceStoragesChanged);
    int indication = 0;
    CSmsFolderMap folders;
    CSmsSortedEntryList entries(1);
    for (int i = 0; i < storages.count(); ++i) {
        CSmsDeviceObjects &storage = storages[i];
        CSmsFolder folder;
        switch (storage.m_storage) {
        case 1:
            folder.m_storage = 0;
            break;
        case 0:
            folder.m_storage = 1;
            break;
        default:
            trace.error(sUnkownStorage, storage.m_storage);
            break;
        }
        folder.m_used = storage.m_capacity;
        folder.m_total = storage.m_used;
        folders.append(folder);
        for (int j = 0; j < storage.m_objects.count(); ++j) {
            CSmsEntry entry = decode(storage.m_objects[j]);
            entry.m_storage = folder.m_storage;
            if (entry.m_status == 1)
                indication = 2;
            bool found = false;
            for (int k = 0; k < m_entries.count() && !found; ++k) {
                if (m_entries[k].m_storage == entry.m_storage && m_entries[k].m_index == entry.m_index) {
                    entry.m_name = m_entries[k].m_name;
                    found = true;
                }
            }
            entries.append(entry);
        }
    }
    m_folders = folders;
    if (m_indication != 1)
        m_indication = indication;
    m_entries = entries;
}

void CSmsPresentationController::statusChanged(unsigned request, int valid, int oldDevice, int objectId, int newDevice,
                                               const CSmsObject &object)
{
    CHBTrace trace(&traceStatusChanged);
    int error = 0;
    if (!valid)
        error = 1;
    int i = 0;
    int j = 0;
    if (valid) {
        while (m_storages[i].m_device != oldDevice && i < m_storages.count())
            ++i;
        if (i < m_storages.count()) {
            while (m_storages[i].m_objects[j].m_objectId != objectId && j < m_storages[i].m_objects.count())
                ++j;
        }
        if (i < m_storages.count() && j < m_storages[i].m_objects.count()) {
            m_storages[i].m_objects.remove(j, j);
        } else {
            trace.warning(sCouldNotFindOldMessageForStatus);
            error = 6;
        }
        i = 0;
        while (m_storages[i].m_device != newDevice && i < m_storages.count())
            ++i;
        if (i < m_storages.count()) {
            m_storages[i].m_objects.append(object);
            notifyEntryChanged(1, m_storages[i].m_storage, object);
        } else {
            trace.warning(sCouldNotFindDevice);
            error = 6;
        }
        m_indication = 0;
        storagesChanged(m_storages);
        requestNames();
    }
    CSmsStub::resumeRequest(request);
    responseSetRead(error);
}

void CSmsPresentationController::messageReceived(int device, int storage, int, const CSmsObject &object)
{
    CHBTrace trace(&traceMessageReceived);
    int i = 0;
    while (i < m_storages.count() && m_storages[i].m_storage != storage)
        ++i;
    if (i == m_storages.count()) {
        trace.warning(sNoStorageFoundForIncomingSms);
    } else {
        m_indication = 1;
        m_trigger = 1;
        const CSmsDeviceObjects &target = m_storages[i];
        trace.info(sIncomingMessageBelongsToStorageDevIDMsg, storage,
                   target.m_device, device);
        int replaced = 0;
        for (int j = 0; !replaced && j < m_storages[i].m_objects.count(); ++j) {
            const CSmsObject &existing = m_storages[i].m_objects[j];
            if (existing.m_index == object.m_index) {
                trace.info(sMessageWithIndexAlreadyExitsReplaceSms, existing.m_index);
                m_storages[i].m_objects.remove(j, j);
                --m_storages[i].m_used;
                replaced = 1;
            }
        }
        ++m_storages[i].m_used;
        m_storages[i].m_objects.append(object);
        notifyEntryChanged(0, storage, object);
        storagesChanged(m_storages);
        requestNames();
    }
}

void CSmsPresentationController::messagesDeleted(unsigned request, int valid, const CIdList &objects)
{
    CHBTrace trace(&traceMessagesDeleted);
    int i = 0;
    CIdList remaining(objects);
    int error = 0;
    int all = 0;
    int index = m_requests.find(request);
    if (index != -1) {
        int source = m_requests[index];
        m_requests.remove(index);
        all = source == 1;
    } else {
        trace.error(sCouldNotFindAdditionalData);
    }
    if (!valid)
        error = 1;
    for (; remaining.count() > 0 && i < m_storages.count(); ++i) {
        CSmsDeviceObjects &storage = m_storages[i];
        for (int j = 0; remaining.count() > 0 && j < storage.m_objects.count(); ++j) {
            int position = remaining.indexOf(storage.m_objects[j].m_objectId);
            if (position > -1) {
                remaining.remove(position, position);
                const CSmsObject &object = storage.m_objects[j];
                notifyEntryChanged(3, storage.m_storage, object);
                storage.m_objects.remove(j, j);
                --j;
                --storage.m_used;
            }
        }
    }
    m_indication = 0;
    storagesChanged(m_storages);
    requestNames();
    updateEntries(m_entries);
    CSmsStub::resumeRequest(request);
    if (!all) {
        trace.info(sRespDelete, error);
        responseDelete(error);
    } else {
        trace.info(sRespDeleteAll, error);
        responseDeleteAll(error);
    }
}

void CSmsPresentationController::messageSent(unsigned request, bool sent, bool stored, int device, int storage,
                                             const CSmsObjectList &objects)
{
    CHBTrace trace(&traceMessageSent);
    int i = 0;
    int pdu = 0;
    int index = m_requests.find(request);
    if (index != -1) {
        int source = m_requests[index];
        m_requests.remove(index);
        pdu = source == 1;
    } else {
        trace.error(sCouldNotFindAdditionalData);
    }
    if (sent && stored) {
        while (i < m_storages.count() && m_storages[i].m_storage != storage)
            ++i;
        if (i != m_storages.count()) {
            if (sendSettings().m_storeOnSend == 1) {
                int j;
                int appended = 0;
                for (j = 0; j < objects.count(); ++j) {
                    const CSmsObject &object = objects[j];
                    const CSmsDeviceObjects &target = m_storages[i];
                    trace.info(sSendMessageBelongsToStorageDevIDMsg,
                               storage, target.m_device, device, object.m_index);
                    if (object.m_index != 0) {
                        appended = 1;
                        ++m_storages[i].m_used;
                        m_storages[i].m_objects.append(object);
                        notifyEntryChanged(2, storage, object);
                    } else {
                        trace.info(sSmsHasZeroIndexSmsHasNot);
                    }
                }
                if (appended) {
                    storagesChanged(m_storages);
                    requestNames();
                }
            }
            if (pdu) {
                CSmsFolderStub::resumeRequest(request);
                responseSendPdu(0);
            } else {
                CSmsStub::resumeRequest(request);
                responseSendText(0);
            }
        } else {
            trace.error(sNoStorageFoundForSendSms);
            if (pdu) {
                CSmsFolderStub::resumeRequest(request);
                responseSendPdu(1);
            } else {
                CSmsStub::resumeRequest(request);
                responseSendText(1);
            }
        }
    } else if (!sent) {
        trace.info(sSendSmFailed);
        if (pdu) {
            CSmsFolderStub::resumeRequest(request);
            responseSendPdu(5);
        } else {
            CSmsStub::resumeRequest(request);
            responseSendText(5);
        }
    } else {
        trace.info(sWriteSmFailed);
        if (pdu) {
            CSmsFolderStub::resumeRequest(request);
            responseSendPdu(6);
        } else {
            CSmsStub::resumeRequest(request);
            responseSendText(6);
        }
    }
}

void CSmsPresentationController::messageStored(unsigned request, int valid, int device, int storage,
                                               const CSmsObject &object)
{
    CHBTrace trace(&traceMessageStored);
    int i = 0;
    int pdu = 0;
    int index = m_requests.find(request);
    if (index != -1) {
        int source = m_requests[index];
        m_requests.remove(index);
        pdu = source == 1;
    } else {
        trace.error(sCouldNotFindAdditionalData);
    }
    if (valid) {
        while (i < m_storages.count() && m_storages[i].m_storage != storage)
            ++i;
        if (i == m_storages.count()) {
            trace.error(sNoStorageFoundForWriteSms);
            valid = 0;
        }
        if (valid) {
            const CSmsDeviceObjects &target = m_storages[i];
            trace.info(sWrittenMessageBelongsToStorageDevIDMsg, storage,
                       target.m_device, device);
            ++m_storages[i].m_used;
            m_storages[i].m_objects.append(object);
            notifyEntryChanged(2, storage, object);
            storagesChanged(m_storages);
            requestNames();
            if (pdu) {
                CSmsFolderStub::resumeRequest(request);
                responseStorePdu(0);
            } else {
                CSmsStub::resumeRequest(request);
                responseStoreText(0);
            }
        } else {
            if (pdu) {
                CSmsFolderStub::resumeRequest(request);
                responseStorePdu(1);
            } else {
                CSmsStub::resumeRequest(request);
                responseStoreText(1);
            }
        }
    } else {
        trace.info(sWriteSmFailed);
        if (pdu) {
            CSmsFolderStub::resumeRequest(request);
            responseStorePdu(1);
        } else {
            CSmsStub::resumeRequest(request);
            responseStoreText(6);
        }
    }
}
