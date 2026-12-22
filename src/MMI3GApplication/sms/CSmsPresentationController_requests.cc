/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7CIdListC1Ev=0x08099b5c _ZN7CIdListD1Ev=0x080728e0 _ZN10CSmsObjectC1Ev=0x08962030 _ZN7CIdListC1Ei=0x080728b0 _ZN12CSmsListItemC1Ev=0x08968b88 _ZN12CSmsListItemD1Ev=0x08968c14 _ZN12CSmsItemListC1Ei=0x089630d8 _ZN12CSmsItemListD1Ev=0x0895dadc */
#include "CSmsPresentationController.h"

extern const CHBTraceInfo traceCopyNames __asm__("d_09d056e0");
extern const CHBTraceInfo traceRequestList __asm__("d_09d05734");
extern const CHBTraceInfo traceRequestStorePdu __asm__("d_09d05764");
extern const CHBTraceInfo traceRequestDeleteAll __asm__("d_09d05740");
extern const CHBTraceInfo traceRequestDelete __asm__("d_09d0574c");
extern const CHBTraceInfo traceRequestStoreText __asm__("d_09d05758");
extern const CHBTraceInfo traceRequestSendPdu __asm__("d_09d05770");
extern const CHBTraceInfo traceRequestSendText __asm__("d_09d0577c");
extern const CHBTraceInfo traceDownloadFinished __asm__("d_09d05728");
extern const char sNameListSmsListSizeDoesNot[] __asm__("s_096ec69c");
extern const char sText[] __asm__("s_096ec6d4");
extern const char sNumberMatch[] __asm__("s_096ec718");
extern const char sNewNameLocationIndex[] __asm__("s_096ec72c");
extern const char sRequestForUnkownStorageDeliverWholeList[] __asm__("s_096ec750");
extern const char sUnkownState[] __asm__("s_096ec3dc");
extern const char sUnsupportedStorage[] __asm__("s_096ec9f0");
extern const char sRequestDeleteAllSMCalled[] __asm__("s_096eca08");
extern const char sLocationStatus[] __asm__("s_096eca30");
extern const char sTriggerDelete[] __asm__("s_096eca48");
extern const char sDeleteAllObjectID[] __asm__("s_096eca58");
extern const char sStorageEmpty[] __asm__("s_096eca70");
extern const char sNotSuccessfull[] __asm__("s_096eca80");
extern const char sDeleteMessageStorageIndexObjectID[] __asm__("s_096eca90");
extern const char sText2[] __asm__("s_096ec5b4");

void CSmsPresentationController::copyNames(const CStringList &names, CSmsItemList &changed)
{
    CHBTrace trace(&traceCopyNames);
    CSmsListItem item;
    changed.clear();
    if (names.count() != m_entries.count()) {
        trace.warning(sNameListSmsListSizeDoesNot);
    } else {
        trace.info(sText);
        for (int i = 0; i < names.count(); ++i) {
            if (trace.isEnabled(64))
                trace.debug(sNumberMatch, m_entries[i].m_number.c_str(), names[i].c_str());
            if (m_entries[i].m_name != names[i]) {
                bool valid = true;
                int storage = 1;
                item.m_index = m_entries[i].m_index;
                item.m_storage = m_entries[i].m_storage;
                item.m_name = names[i];
                switch (item.m_storage) {
                case 0:
                    storage = 1;
                    break;
                case 1:
                    storage = 0;
                    break;
                default:
                    valid = false;
                    break;
                }
                if (valid) {
                    int device = 0;
                    while (device < m_storages.count() && m_storages[device].m_storage != storage)
                        ++device;
                    int object = 0;
                    while (device < m_storages.count() && object < m_storages[device].m_objects.count()
                           && m_storages[device].m_objects[object].m_index != item.m_index)
                        ++object;
                    if (device < m_storages.count() && object < m_storages[device].m_objects.count()) {
                        item.m_data = m_storages[device].m_objects[object].m_number;
                        switch (m_storages[device].m_objects[object].m_status) {
                        case 1:
                            item.m_status = 2;
                            break;
                        case 3:
                            item.m_status = 3;
                            break;
                        case 0:
                            item.m_status = 1;
                            break;
                        case 2:
                            item.m_status = 4;
                            break;
                        default:
                            item.m_status = 0;
                            break;
                        }
                        if (trace.isEnabled(64))
                            trace.debug(sNewNameLocationIndex, item.m_name.c_str(), item.m_storage,
                                        item.m_index);
                        changed.append(item);
                    }
                }
            }
            m_entries[i].m_name = names[i];
        }
        trace.info(sText);
    }
}

void CSmsPresentationController::requestList(const int &storage)
{
    CHBTrace trace(&traceRequestList);
    CSmsItemList items(0);
    int requested;
    int location;
    switch (storage) {
    case 1:
        requested = 0;
        break;
    case 0:
        requested = 1;
        break;
    case 4:
        requested = 3;
        break;
    default:
        requested = 3;
        trace.info(sRequestForUnkownStorageDeliverWholeList);
        break;
    }
    for (int i = 0; i < m_storages.count(); ++i) {
        switch (m_storages[i].m_storage) {
        case 0:
            location = 1;
            break;
        case 1:
            location = 0;
            break;
        default:
            location = 4;
            break;
        }
        if (requested == 3 || m_storages[i].m_storage == requested) {
            const CSmsObjectList &objects = m_storages[i].m_objects;
            items.reserve(items.count() + objects.count());
            for (int j = 0; j < objects.count(); ++j) {
                CSmsListItem item;
                item.m_index = objects[j].m_index;
                item.m_storage = location;
                switch (objects[j].m_status) {
                case 1:
                    item.m_status = 2;
                    break;
                case 0:
                    item.m_status = 1;
                    break;
                case 3:
                    item.m_status = 3;
                    break;
                case 2:
                    item.m_status = 4;
                    break;
                default:
                    trace.error(sUnkownState);
                    item.m_status = 0;
                    break;
                }
                item.m_name = nameOf(location, item.m_index);
                item.m_data = objects[j].m_number;
                items.append(item);
            }
        }
    }
    responseList(0, items);
}

void CSmsPresentationController::requestStorePdu(const CHBString &data, const int &storage)
{
    CHBTrace trace(&traceRequestStorePdu);
    bool valid = true;
    int location = 1;
    switch (storage) {
    case 0:
        location = 1;
        break;
    case 1:
        location = 0;
        break;
    default:
        trace.info(sUnsupportedStorage, storage);
        valid = false;
        break;
    }
    if (valid) {
        CSmsObject object;
        object.m_number = data;
        object.m_index = 0;
        object.m_objectId = 0;
        object.m_status = 2;
        int request = CSmsFolderStub::newRequest();
        m_requests.insert(request, 1);
        m_device->storePdu(request, object, location);
    } else {
        responseStorePdu(6);
    }
}

void CSmsPresentationController::requestDeleteAll(const int &storage, const int &status)
{
    CHBTrace trace(&traceRequestDeleteAll);
    trace.info(sRequestDeleteAllSMCalled);
    CIdList objects;
    int i = 0;
    int j;
    int objectStatus = 1;
    int location = 0;
    bool found = false;
    bool allStorages = false;
    bool allStates = false;
    bool valid = true;
    trace.info(sLocationStatus, storage, status);
    switch (status) {
    case 2:
        objectStatus = 1;
        break;
    case 1:
        objectStatus = 0;
        break;
    case 3:
        objectStatus = 3;
        break;
    case 4:
        objectStatus = 2;
        break;
    case 0:
        allStates = true;
        break;
    default:
        valid = false;
        break;
    }
    switch (storage) {
    case 1:
        location = 0;
        break;
    case 0:
        location = 1;
        break;
    case 4:
        allStorages = true;
        break;
    default:
        valid = false;
        break;
    }
    for (; valid && i < m_storages.count(); ++i) {
        j = 0;
        if (allStorages || m_storages[i].m_storage == location) {
            for (; j < m_storages[i].m_objects.count(); ++j) {
                if (allStates || m_storages[i].m_objects[j].m_status == objectStatus) {
                    found = true;
                    objects.append(m_storages[i].m_objects[j].m_objectId);
                }
            }
        }
    }
    if (found && valid) {
        trace.info(sTriggerDelete);
        for (j = 0; j < objects.count(); ++j)
            trace.info(sDeleteAllObjectID, objects[j]);
        int request = CSmsStub::newRequest();
        m_requests.insert(request, 1);
        m_device->deleteObjects(request, objects, 1);
    } else if (valid) {
        trace.info(sStorageEmpty);
        responseDeleteAll(found);
    } else {
        trace.info(sNotSuccessfull);
        responseDeleteAll(1);
    }
}

void CSmsPresentationController::requestDelete(const int &index)
{
    CHBTrace trace(&traceRequestDelete);
    int device = 0;
    int item = 0;
    bool found = false;
    CIdList objects(1);
    while (!found && device < m_storages.count()) {
        item = 0;
        while (!found && item < m_storages[device].m_objects.count()) {
            if (m_storages[device].m_objects[item].m_index == index) {
                found = true;
                objects.append(m_storages[device].m_objects[item].m_objectId);
            } else {
                ++item;
            }
        }
        if (!found)
            ++device;
    }
    if (found) {
        const CSmsDeviceObjects &source = m_storages[device];
        const CSmsObject &entry = m_storages[device].m_objects[item];
        int id = m_storages[device].m_objects[item].m_objectId;
        trace.info(sDeleteMessageStorageIndexObjectID, source.m_storage, entry.m_index, id);
        int request = CSmsStub::newRequest();
        m_requests.insert(request, 0);
        m_device->deleteObjects(request, objects, 1);
    } else {
        responseDelete(6);
    }
}

void CSmsPresentationController::requestStoreText(const CHBString &number, const CHBString &text, const int &storage)
{
    CHBTrace trace(&traceRequestStoreText);
    bool valid = true;
    int location = 1;
    switch (storage) {
    case 0:
        location = 1;
        break;
    case 1:
        location = 0;
        break;
    default:
        trace.info(sUnsupportedStorage, storage);
        valid = false;
        break;
    }
    if (valid) {
        int request = CSmsStub::newRequest();
        m_requests.insert(request, 0);
        m_device->storeText(request, number, text, location);
    } else {
        responseStoreText(6);
    }
}

void CSmsPresentationController::requestSendPdu(const CHBString &data)
{
    CHBTrace trace(&traceRequestSendPdu);
    int request = CSmsFolderStub::newRequest();
    m_requests.insert(request, 1);
    CSmsObject object;
    object.m_number = data;
    object.m_index = 0;
    object.m_objectId = 0;
    object.m_status = 3;
    m_device->sendPdu(request, object, sendSettings().m_storeOnSend == 1, 0);
}

void CSmsPresentationController::requestSendText(const CHBString &number, const CHBString &text)
{
    CHBTrace trace(&traceRequestSendText);
    int request = CSmsStub::newRequest();
    m_requests.insert(request, 0);
    m_device->sendText(request, number, text, sendSettings().m_storeOnSend == 1, 0);
}

void CSmsPresentationController::downloadFinished(int, const CSmsStorageBuffer &storages, int valid)
{
    CHBTrace trace(&traceDownloadFinished);
    m_storages = storages;
    if (!valid)
        reportError(3, sText2, 0, 0);
    m_fsm.downloadFinished(1);
}
