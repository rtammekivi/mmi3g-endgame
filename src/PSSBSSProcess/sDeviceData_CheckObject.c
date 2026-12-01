/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[0x28 - 0x04];
    void *oaCore;
    void *oaCoreSimuCS;
    char pad30[0x90 - 0x30];
    char btaddr[0xf0 - 0x90];
    char imei[0x130 - 0xf0];
    char simid[0x170 - 0x130];
    char imsi[64];
};

struct ObjectAccessObject {
    int id;
    int device;
    int type;
    int hashcode;
    char timestamp[20];
};

struct ObjectAccessDevProp {
    int id;
    int device;
    char name[64];
    char value[64];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int ObjectAccessCore_Object_Get(void *core, struct ObjectAccessObject *o) __asm__("FUN_08075d94");
int ObjectAccessCore_DevProp_GetAll(void *core, int device, struct ObjectAccessDevProp **props, int *count)
    __asm__("FUN_08074f14");
int DdStorage_fromStr(const char *s, unsigned int *out) __asm__("FUN_08089b54");

extern const char msg_param[] __asm__("s_0828a654");
extern const char msg_get[] __asm__("s_0828a694");
extern const char msg_getall[] __asm__("s_0828a6e8");
extern const char msg_storage[] __asm__("s_0828a73c");
extern const char msg_switched[] __asm__("s_0828a780");
extern const char msg_device[] __asm__("s_0828a7c4");
extern const char msg_contact[] __asm__("s_0828a814");
extern const char msg_callstack[] __asm__("s_0828a864");
extern const char str_storage[] __asm__("s_0828974c");
extern const char str_simid[] __asm__("s_082893e0");
extern const char str_imei[] __asm__("s_08289528");
extern const char str_imsi[] __asm__("s_08289480");
extern const char str_btaddr[] __asm__("s_08289520");
extern const char str_switched[] __asm__("s_082897f0");
extern const char str_0[] __asm__("d_082893a2+2");

int sDeviceData_CheckObject(struct DeviceData *dd, int id, int simuCS, unsigned int *pStorageType) __asm__("FUN_0807d314");

int sDeviceData_CheckObject(struct DeviceData *dd, int id, int simuCS, unsigned int *pStorageType)
{
    int ret = 1;
    struct ObjectAccessObject obj;
    char imei[64];
    char simid[64];
    char imsi[64];
    char btaddr[18];
    struct ObjectAccessDevProp *props = 0;
    int count;
    int haveImei = 0;
    int haveSimid = 0;
    int haveImsi = 0;
    int haveBtaddr = 0;
    int match = 0;
    count = 0;
    int i;

    if (dd == 0)
        ret = 5;
    else if (pStorageType == 0) {
        ret = 5;
        CDispatcher_SendError2Router(dd->owner, msg_param);
    } else {
        StarRec_PAL_memset(btaddr, 0, sizeof(btaddr));
        StarRec_PAL_memset(imsi, 0, sizeof(imsi));
        StarRec_PAL_memset(simid, 0, sizeof(simid));
        StarRec_PAL_memset(imei, 0, sizeof(imei));
        StarRec_PAL_memset(&obj, 0, sizeof(obj));
        obj.id = id;
        if (ObjectAccessCore_Object_Get(simuCS == 1 ? dd->oaCoreSimuCS : dd->oaCore, &obj) != 1) {
            ret = 4;
            CDispatcher_SendError2Router(dd->owner, msg_get);
        } else if (ObjectAccessCore_DevProp_GetAll(simuCS == 1 ? dd->oaCoreSimuCS : dd->oaCore, obj.device, &props,
                                                   &count) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(dd->owner, msg_getall);
        } else {
            for (i = 0; count > i && ret == 1; i++) {
                if (StarRec_PAL_strcmp(str_storage, props[i].name) == 0) {
                    if (DdStorage_fromStr(props[i].value, pStorageType) == 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(dd->owner, msg_storage);
                    }
                } else if (StarRec_PAL_strcmp(str_simid, props[i].name) == 0) {
                    StarRec_PAL_strcpy(simid, props[i].value);
                    haveSimid = 1;
                } else if (StarRec_PAL_strcmp(str_imei, props[i].name) == 0) {
                    StarRec_PAL_strcpy(imei, props[i].value);
                    haveImei = 1;
                } else if (StarRec_PAL_strcmp(str_imsi, props[i].name) == 0) {
                    StarRec_PAL_strcpy(imsi, props[i].value);
                    haveImsi = 1;
                } else if (StarRec_PAL_strcmp(str_btaddr, props[i].name) == 0) {
                    StarRec_PAL_strcpy(btaddr, props[i].value);
                    haveBtaddr = 1;
                } else if (StarRec_PAL_strcmp(str_switched, props[i].name) == 0
                           && StarRec_PAL_strcmp(str_0, props[i].value) == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(dd->owner, msg_switched);
                }
            }
            if (ret == 1) {
                switch (*pStorageType) {
                case 0:
                    if (haveSimid)
                        if (haveImsi)
                            if (StarRec_PAL_strcmp(dd->simid, simid) == 0 && StarRec_PAL_strcmp(dd->imsi, imsi) == 0)
                                match = 1;
                    break;
                case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
                case 13: case 14:
                    if (haveBtaddr)
                        if (haveImei)
                            if (StarRec_PAL_strcmp(dd->imei, imei) == 0 && StarRec_PAL_strcmp(dd->btaddr, btaddr) == 0)
                                match = 1;
                    break;
                default:
                    ret = 5;
                }
                if (match == 0) {
                    ret = 3;
                    CDispatcher_SendError2Router(dd->owner, msg_device);
                }
                if (ret == 1) {
                    switch (*pStorageType) {
                    case 0: case 1: case 9: case 10: case 11: case 12: case 13:
                        if (obj.type != 1) {
                            ret = 5;
                            CDispatcher_SendError2Router(dd->owner, msg_contact);
                        }
                        break;
                    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 14:
                        if (obj.type != 2) {
                            ret = 5;
                            CDispatcher_SendError2Router(dd->owner, msg_callstack);
                        }
                        break;
                    default:
                        ret = 5;
                    }
                }
            }
        }
    }
    if (props != 0)
        StarRec_PAL_MemFree(props);
    return ret;
}
