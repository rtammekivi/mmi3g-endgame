/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[36];
    void *oacore;
    void *oacoreCallStack;
    int devGroup;
    char pad34[0x90 - 0x34];
    char btAddr[0xf0 - 0x90];
    char imei[0x130 - 0xf0];
    char simId[0x170 - 0x130];
    char imsi[64];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, unsigned int idx, unsigned int *v) __asm__("FUN_08046df4");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");
int DD_IsCallState(int state) __asm__("FUN_0807c3c0");
int ObjectAccessCore_DevProp_GetDevices(void *db, int group, void *names, void *values, void *ids)
    __asm__("FUN_08075420");
int ObjectAccessCore_Device_Delete(void *db, int id) __asm__("FUN_08074b0c");

extern const char str_0[] __asm__("d_082893a4");
extern const char str_1[] __asm__("d_082893a8");
extern const char key_simId[] __asm__("s_082893e0");
extern const char key_imsi[] __asm__("s_08289480");
extern const char key_btAddr[] __asm__("s_08289520");
extern const char key_imei[] __asm__("s_08289528");
extern const char key_storage[] __asm__("s_0828974c");
extern const char key_switched[] __asm__("s_082897f0");
extern const char msg_id[] __asm__("s_08289220");
extern const char msg_initNames[] __asm__("s_0828925c");
extern const char msg_initValues[] __asm__("s_082892b0");
extern const char msg_initIds[] __asm__("s_08289308");
extern const char msg_storageStr[] __asm__("s_0828935c");
extern const char msg_switch[] __asm__("s_082893ac");
extern const char msg_addSimId[] __asm__("s_082893e8");
extern const char msg_addSimIdValue[] __asm__("s_08289430");
extern const char msg_addImsi[] __asm__("s_08289488");
extern const char msg_addImsiValue[] __asm__("s_082894d0");
extern const char msg_addBtAddr[] __asm__("s_08289530");
extern const char msg_addBtAddrValue[] __asm__("s_0828957c");
extern const char msg_addImei[] __asm__("s_082895dc");
extern const char msg_addImeiValue[] __asm__("s_08289634");
extern const char msg_addImsi2[] __asm__("s_08289694");
extern const char msg_addImsiValue2[] __asm__("s_082896ec");
extern const char msg_addStorage[] __asm__("s_08289754");
extern const char msg_addStorageValue[] __asm__("s_082897a0");
extern const char msg_addSwitched[] __asm__("s_082897fc");
extern const char msg_addSwitchedValue[] __asm__("s_08289848");
extern const char msg_getDevices[] __asm__("s_0828989c");
extern const char msg_numItems[] __asm__("s_082898f4");
extern const char msg_getId0[] __asm__("s_08289944");
extern const char msg_getId[] __asm__("s_08289994");
extern const char msg_deviceDelete[] __asm__("s_082899e0");

int sDeviceData_GetDeviceID(struct DD *m, int storage, unsigned int switched, unsigned int *id) __asm__("FUN_0807c3dc");

int sDeviceData_GetDeviceID(struct DD *m, int storage, unsigned int switched, unsigned int *id)
{
    int ret = 1;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    const char *switchedStr = 0;
    const char *storageStr = 0;
    unsigned int numItems = 0;
    unsigned int maxId = 0;
    unsigned int i = 0;

    if (m == 0)
        ret = 5;
    else if (id == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_id);
    } else if (GCFStrArray_Init(&names) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_initNames);
    } else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_initValues);
    } else if (GCFStrArray_Init(&ids) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_initIds);
    } else if (DdStorage_toStr(storage, &storageStr) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_storageStr);
    } else {
        switch (switched) {
        case 0:
            switchedStr = str_0;
            break;
        case 1:
            switchedStr = str_1;
            break;
        case 2:
            break;
        default:
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_switch);
            break;
        }
        switch (storage) {
        case 0:
            if (GCFStrArray_Add(names, key_simId) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addSimId);
            } else if (GCFStrArray_Add(values, m->simId) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addSimIdValue);
            } else if (GCFStrArray_Add(names, key_imsi) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImsi);
            } else if (GCFStrArray_Add(values, m->imsi) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImsiValue);
            } else if (GCFStrArray_Add(names, key_storage) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addStorage);
            } else if (GCFStrArray_Add(values, storageStr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addStorageValue);
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (GCFStrArray_Add(names, key_btAddr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addBtAddr);
            } else if (GCFStrArray_Add(values, m->btAddr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addBtAddrValue);
            } else if (GCFStrArray_Add(names, key_imei) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImei);
            } else if (GCFStrArray_Add(values, m->imei) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImeiValue);
            } else if (GCFStrArray_Add(names, key_storage) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addStorage);
            } else if (GCFStrArray_Add(values, storageStr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addStorageValue);
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            if (GCFStrArray_Add(names, key_btAddr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addBtAddr);
            } else if (GCFStrArray_Add(values, m->btAddr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addBtAddrValue);
            } else if (GCFStrArray_Add(names, key_imei) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImei);
            } else if (GCFStrArray_Add(values, m->imei) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImeiValue);
            } else if (GCFStrArray_Add(names, key_imsi) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImsi2);
            } else if (GCFStrArray_Add(values, m->imsi) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addImsiValue2);
            } else if (GCFStrArray_Add(names, key_storage) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addStorage);
            } else if (GCFStrArray_Add(values, storageStr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addStorageValue);
            }
            break;
        default:
            *id = 0;
            ret = 2;
            break;
        }
        if (ret == 1) {
            if (switched != 2) {
                if (GCFStrArray_Add(names, key_switched) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addSwitched);
                } else if (GCFStrArray_Add(values, switchedStr) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addSwitchedValue);
                }
            }
        }
        if (ret == 1) {
            if (ObjectAccessCore_DevProp_GetDevices(DD_IsCallState(storage) == 1 ? m->oacoreCallStack : m->oacore,
                                                    m->devGroup, names, values, ids) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getDevices);
            } else if (GCFStrArray_GetNumOfItems(ids, &numItems) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_numItems);
            } else if (numItems == 1) {
                if (GCFStrArray_GetAsInteger(ids, 0, id) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getId0);
                }
            } else if (numItems == 0)
                *id = 0;
            else {
                for (; i < numItems; i++) {
                    if (GCFStrArray_GetAsInteger(ids, i, id) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_getId);
                    } else if (maxId < *id) {
                        if (maxId != 0) {
                            if (ObjectAccessCore_Device_Delete(DD_IsCallState(storage) == 1 ? m->oacoreCallStack
                                                                                           : m->oacore,
                                                               maxId) != 1) {
                                ret = 5;
                                CDispatcher_SendError2Router(m->owner, msg_deviceDelete);
                            }
                        }
                        maxId = *id;
                    }
                }
                *id = maxId;
            }
        }
    }
    if (names != 0)
        GCFStrArray_DeInit(&names);
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ids != 0)
        GCFStrArray_DeInit(&ids);
    return ret;
}
