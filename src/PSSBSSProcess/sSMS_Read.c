/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x160 - 0x004];
    int format;
    char pad164[0x16c - 0x164];
    void *oacore;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int ObjectAccessCore_Begin(void *db, const char *name) __asm__("FUN_08079ec4");
int ObjectAccessCore_Commit(void *db, const char *name) __asm__("FUN_08079f1c");
int ObjectAccessCore_Rollback(void *db, const char *name) __asm__("FUN_08079f9c");
int ObjectAccessCore_OICmplx_GetObjects(void *core, int device, int type, const char *filter, int **objs, int **items,
                                        int *count) __asm__("FUN_0807821c");
int ObjectAccessCore_Object_Delete(void *core, int id) __asm__("FUN_080760c4");
int SmsStorage_toStr(int v, const char **out) __asm__("FUN_08097a80");
int sSMS_OpenDevice(struct SMS *m, int *id, int storage, int create) __asm__("FUN_080916bc");
int sSMS_PhoneSMSReadDetail(struct SMS *m, int storage, int index, char *buf, int format, int mark, int *status)
    __asm__("FUN_08091d68");
int sSMS_Insert(struct SMS *m, void *data, int tag, int deviceId, int *entryId, int *objectId) __asm__("FUN_08092f2c");
int sSMS_SwitchTEStatus(struct SMS *m, int index, int *status) __asm__("FUN_08093e7c");

extern const char empty_str[] __asm__("d_082a6560");
extern const char s_smsRead[] __asm__("s_082a9378");
extern const char msg_badObjectID[] __asm__("s_082a9384");
extern const char msg_badStatusChanged[] __asm__("s_082a93b0");
extern const char msg_notOpened[] __asm__("s_082a7594");
extern const char msg_begin[] __asm__("s_082a93e4");
extern const char msg_storageStr[] __asm__("s_082a942c");
extern const char msg_createDevice[] __asm__("s_082a9464");
extern const char fmt_idx[] __asm__("s_082a929c");
extern const char msg_sprintf[] __asm__("s_082a948c");
extern const char msg_getIDs[] __asm__("s_082a94c8");
extern const char msg_delete[] __asm__("s_082a9518");
extern const char msg_commit[] __asm__("s_082a955c");
extern const char msg_rollback[] __asm__("s_082a95a4");

int sSMS_Read(struct SMS *m, int index, unsigned int storage, int statusChange, const int pass, int *objectId,
              int *status)
    __asm__("FUN_08094060");

int sSMS_Read(struct SMS *m, int index, unsigned int storage, int statusChange, const int pass, int *objectId,
              int *status)
{
    int type = 0;
    int deviceId = 0;
    int entryId = 0;
    const char *str = 0;
    int *objs = 0;
    int *items = 0;
    int count = 0;
    int state = 1;
    int ret = 1;
    int i;
    char data[0x1d4];
    char filter[20];
    char *f = filter;

    *f = empty_str[0];
    memset(f + 1, 0, 19);
    if (m == 0)
        ret = 5;
    else if (objectId == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badObjectID);
    } else if (status == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badStatusChanged);
    } else {
        do {
            if (SMS_GetControlMode(m) != 2) {
                state = 0;
                ret = 6;
                CDispatcher_SendError2Router(m->owner, msg_notOpened);
            } else
                switch (state) {
            case 1:
                if (ObjectAccessCore_Begin(m->oacore, s_smsRead) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_begin);
                    state = 8;
                } else if (SmsStorage_toStr(storage, &str) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_storageStr);
                    state = 8;
                } else {
                    switch (storage) {
                    case 1:
                        type = 1;
                        break;
                    case 0:
                        type = 0;
                        break;
                    case 2:
                        type = 2;
                        break;
                    default:
                        type = 0;
                        break;
                    }
                    state = 2;
                }
                break;
            case 2:
                if (sSMS_OpenDevice(m, &deviceId, storage, pass) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_createDevice);
                }
                state = 8;
                if (ret == 1)
                    state = 3;
                break;
            case 3:
                if (StarRec_PAL_sprintf(filter, fmt_idx, index) == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_sprintf);
                } else if (ObjectAccessCore_OICmplx_GetObjects(m->oacore, deviceId, 6, filter, &objs, &items, &count)
                           != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getIDs);
                }
                state = 8;
                if (ret == 1)
                    state = storage == 3 ? 5 : 4;
                break;
            case 5:
                if (count > 0)
                    *objectId = objs[0];
                if (statusChange != 0)
                    sSMS_SwitchTEStatus(m, index, status);
                state = 8;
                break;
            case 4:
                for (i = 0; i < count; i++)
                    if (ObjectAccessCore_Object_Delete(m->oacore, objs[i]) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_delete);
                    }
                state = 8;
                if (ret == 1)
                    state = 6;
                break;
            case 6:
                ret = sSMS_PhoneSMSReadDetail(m, type, index, data, m->format, statusChange, status);
                if (ret == 1)
                    state = data[68] == 0 ? 8 : 7;
                else
                    state = 8;
                break;
            case 7:
                if (ret == 1) {
                    ret = sSMS_Insert(m, data, index, deviceId, objectId, &entryId);
                    if (ret == 7)
                        ret = 1;
                }
                state = 8;
                break;
            case 8:
                if (ret == 1) {
                    if (ObjectAccessCore_Commit(m->oacore, s_smsRead) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_commit);
                    }
                } else if (ObjectAccessCore_Rollback(m->oacore, s_smsRead) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_rollback);
                }
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
        } while (state != 0);
    }
    if (objs != 0)
        StarRec_PAL_MemFree(objs);
    if (items != 0)
        StarRec_PAL_MemFree(items);
    return ret;
}
