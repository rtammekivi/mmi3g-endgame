/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad004[0x2c - 0x04];
    void *db;
    int group;
    char pad034[0x90 - 0x34];
    char address[0xf0 - 0x90];
    char imei[0x170 - 0xf0];
    char imsi[0x1b0 - 0x170];
    char pad1b0[0x6e4 - 0x1b0];
    unsigned int simuCallstackLimit;
};

struct OA_object {
    int id;
    int deviceId;
    int type;
    int parent;
    char timestamp[20];
};

struct OA_device {
    int id;
    int pad04;
    char name[64];
    char pad48[20];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int ObjectAccessCore_Device_Add(void *db, int group, struct OA_device *dev) __asm__("FUN_08074674");
int ObjectAccessCore_Object_GetCount(void *core, int device, int type, int *count) __asm__("FUN_080757e4");
int ObjectAccessCore_Object_AddV2(void *db, struct OA_object *obj) __asm__("FUN_08075924");
int ObjectAccessCore_Object_SetHashcode(void *core, int object, int hashcode, const char *timestamp)
    __asm__("FUN_08075c50");
int ObjectAccessCore_Object_GetMinTimestamp(void *core, int device, int type, int *object) __asm__("FUN_08075f10");
int ObjectAccessCore_Object_Delete(void *db, int id) __asm__("FUN_080760c4");
int ObjectAccessCore_Object_CalculateHashcode(void *db, int id, int *hashcode) __asm__("FUN_08076308");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");
int ObjectAccessCore_OICmplx_GetObjects(void *core, int device, int type, const char *filter, int **objs, int **items,
    int *count) __asm__("FUN_0807821c");
int ObjectAccessCore_OICmplx_NormalizeNumber(const char *in, char *out, int n) __asm__("FUN_08079264");
int ObjectAccessCore_Begin(void *db, const char *name) __asm__("FUN_08079ec4");
int ObjectAccessCore_Commit(void *db, const char *name) __asm__("FUN_08079f1c");
int ObjectAccessCore_GetError(void *db, const char **out) __asm__("FUN_0807a01c");
int sDeviceData_GetDeviceID(struct DD *m, int storage, unsigned int switched, unsigned int *id) __asm__("FUN_0807c3dc");
int sDeviceData_DevicePropertyAdd(struct DD *m, int deviceId, const char *name, const char *value, const int simuCS)
    __asm__("FUN_0807cf84");
int sDeviceData_SetDeviceName(struct DD *m, unsigned int len, char *name) __asm__("FUN_0807e0d0");
int DD_SimuCallstackChanged_Event(struct DD *p, int a, int b) __asm__("FUN_08087ed0");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");

extern const char str_0[] __asm__("s_082893a4");
extern const char str_1[] __asm__("s_082893a8");
extern const char str_IMSI[] __asm__("s_08289480");
extern const char str_BTADDR[] __asm__("s_08289520");
extern const char str_IMEI[] __asm__("s_08289528");
extern const char str_STORAGE[] __asm__("s_0828974c");
extern const char str_SWITCHED[] __asm__("s_082897f0");
extern const char msg_badEntry[] __asm__("s_0828b5e0");
extern const char msg_storageStringFailed[] __asm__("s_0828b62c");
extern const char msg_begin[] __asm__("s_0828b67c");
extern const char str_transaction[] __asm__("s_0828b6c4");
extern const char msg_beginFailed[] __asm__("s_0828b6e8");
extern const char msg_getDeviceIdFailed[] __asm__("s_0828b744");
extern const char msg_deviceAddFailed[] __asm__("s_0828b798");
extern const char str_HASHCODE[] __asm__("s_0828b7f0");
extern const char str_CALLSTACK_ORDER[] __asm__("s_0828b7fc");
extern const char str_2[] __asm__("s_0828b80c");
extern const char msg_getCountFailed[] __asm__("s_0828b810");
extern const char fmt_number[] __asm__("s_0828b86c");
extern const char msg_getIdsFailed[] __asm__("s_0828b87c");
extern const char msg_setFailed[] __asm__("s_0828b8e0");
extern const char msg_hashcode1Failed[] __asm__("s_0828b938");
extern const char msg_minTimestampFailed[] __asm__("s_0828b99c");
extern const char msg_deleteFailed[] __asm__("s_0828ba00");
extern const char msg_objectAddFailed[] __asm__("s_0828ba58");
extern const char msg_initFailed[] __asm__("s_0828bab0");
extern const char msg_addFailed[] __asm__("s_0828bb04");
extern const char msg_addIntFailed[] __asm__("s_0828bb58");
extern const char msg_callocFailed[] __asm__("s_0828bbb4");
extern const char msg_normalizeFailed[] __asm__("s_0828bbfc");
extern const char msg_addNormFailed[] __asm__("s_0828bc5c");
extern const char msg_cmplxAddFailed[] __asm__("s_0828bcb0");
extern const char msg_hashcode2Failed[] __asm__("s_0828bd08");
extern const char msg_commit[] __asm__("s_0828bd6c");
extern const char msg_commitFailed[] __asm__("s_0828bdb8");
extern const char msg_eventFailed[] __asm__("s_0828be0c");

int sDeviceData_InsertSimuCSEntry(struct DD *m, char *number, int info, int storage) __asm__("FUN_0807e19c");

int sDeviceData_InsertSimuCSEntry(struct DD *m, char *number, int info, int storage)
{
    struct OA_object obj;
    struct OA_device dev;
    char filter[128];
    const char *storageStr;
    const char *err;
    unsigned int deviceId;
    int count;
    int *objs;
    int *items;
    int n;
    int minObj;
    void *values;
    int cmplxId;
    int ret;
    int callType;
    int zero;
    int insert;
    char *normNumber;
    int changed;
    int i;

    deviceId = 0;
    values = 0;
    cmplxId = 0;
    storageStr = 0;
    minObj = 0;
    callType = 0;
    zero = 0;
    count = 0;
    insert = 0;
    normNumber = 0;
    changed = 0;
    if (m == 0)
        ret = 5;
    else if (number == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badEntry);
    } else if (DdStorage_toStr(storage, &storageStr) == 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_storageStringFailed);
    } else {
        StarRec_PAL_memset(&dev, 0, sizeof(dev));
        CDispatcher_SendInfo2Router(m->owner, msg_begin);
        if (ObjectAccessCore_Begin(m->db, str_transaction) != 1) {
            err = 0;
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_beginFailed);
            ObjectAccessCore_GetError(m->db, &err);
            CDispatcher_SendError2Router(m->owner, err);
        } else {
            ret = sDeviceData_GetDeviceID(m, storage, 1, &deviceId);
            if (ret != 1)
                CDispatcher_SendError2Router(m->owner, msg_getDeviceIdFailed);
            else {
                if (deviceId == 0) {
                    sDeviceData_SetDeviceName(m, 64, dev.name);
                    if (ObjectAccessCore_Device_Add(m->db, m->group, &dev) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_deviceAddFailed);
                    } else {
                        ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_BTADDR, m->address, 1);
                        if (ret == 1)
                            ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_IMEI, m->imei, 1);
                        if (ret == 1)
                            ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_IMSI, m->imsi, 1);
                        if (ret == 1)
                            ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_SWITCHED, str_1, 1);
                        if (ret == 1)
                            ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_STORAGE, storageStr, 1);
                        if (ret == 1)
                            ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_HASHCODE, str_0, 1);
                        if (ret == 1)
                            ret = sDeviceData_DevicePropertyAdd(m, dev.id, str_CALLSTACK_ORDER, str_2, 1);
                    }
                    deviceId = dev.id;
                } else if (ObjectAccessCore_Object_GetCount(m->db, deviceId, 2, &count) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getCountFailed);
                }
                if (ret == 1) {
                    if (count > 0) {
                        objs = 0;
                        items = 0;
                        n = 0;
                        StarRec_PAL_sprintf(filter, fmt_number, number);
                        if (ObjectAccessCore_OICmplx_GetObjects(m->db, deviceId, 2, filter, &objs, &items, &n)
                            != 1) {
                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, msg_getIdsFailed);
                        } else if (n > 0) {
                            for (i = 0; n > i && ret == 1; i++) {
                                if (ObjectAccessCore_Object_SetHashcode(m->db, objs[i], 0, 0) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(m->owner, msg_setFailed);
                                } else if (ObjectAccessCore_Object_CalculateHashcode(m->db, objs[i], 0) != 1)
                                    CDispatcher_SendError2Router(m->owner, msg_hashcode1Failed);
                            }
                            changed = 1;
                        } else {
                            insert = 1;
                            if (m->simuCallstackLimit <= count) {
                                if (ObjectAccessCore_Object_GetMinTimestamp(m->db, deviceId, 2, &minObj) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(m->owner, msg_minTimestampFailed);
                                } else if (ObjectAccessCore_Object_Delete(m->db, minObj) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(m->owner, msg_deleteFailed);
                                }
                            }
                        }
                        if (objs != 0)
                            internStarRec_PAL_free(objs);
                        if (items != 0)
                            internStarRec_PAL_free(items);
                    } else
                        insert = 1;
                }
                if (ret == 1 && insert) {
                    StarRec_PAL_memset(&obj, 0, sizeof(obj));
                    obj.deviceId = deviceId;
                    obj.parent = 0;
                    obj.type = 2;
                    zero = 0;
                    switch (storage) {
                    case 5:
                        callType = 4;
                        break;
                    case 7:
                        callType = 6;
                        break;
                    case 6:
                        callType = 5;
                        break;
                    case 8:
                        callType = 7;
                        break;
                    }
                    if (ObjectAccessCore_Object_AddV2(m->db, &obj) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_objectAddFailed);
                    } else if (GCFStrArray_Init(&values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_initFailed);
                    } else if (GCFStrArray_Add(values, number) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addFailed);
                    } else if (GCFStrArray_AddByInteger(values, callType) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
                    } else if (GCFStrArray_AddByInteger(values, zero) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
                    } else if (GCFStrArray_AddByInteger(values, info) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
                    } else if (GCFStrArray_AddByInteger(values, 0) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
                    } else if ((normNumber = internStarRec_PAL_calloc(1, 64)) == 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_callocFailed);
                    } else if (ObjectAccessCore_OICmplx_NormalizeNumber(number, normNumber, 64) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_normalizeFailed);
                    } else if (GCFStrArray_Add(values, normNumber) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addNormFailed);
                    } else if (ObjectAccessCore_OICmplx_Add(m->db, obj.id, 2, values, &cmplxId) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_cmplxAddFailed);
                    } else {
                        if (ObjectAccessCore_Object_CalculateHashcode(m->db, obj.id, 0) != 1)
                            CDispatcher_SendError2Router(m->owner, msg_hashcode2Failed);
                        changed = 1;
                    }
                }
            }
            CDispatcher_SendInfo2Router(m->owner, msg_commit);
            if (ObjectAccessCore_Commit(m->db, str_transaction) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_commitFailed);
            } else if (changed != 0 && DD_SimuCallstackChanged_Event(m, storage, deviceId) == 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_eventFailed);
            }
        }
        if (normNumber != 0)
            internStarRec_PAL_free(normNumber);
        if (values != 0)
            GCFStrArray_DeInit(&values);
    }
    return ret;
}
