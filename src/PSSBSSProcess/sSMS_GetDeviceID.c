/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x68 - 0x04];
    char btAddr[0x168 - 0x68];
    int devProp;
    void *oacore;
    char imei[0x190 - 0x170];
    char simId[0x1b0 - 0x190];
    char imsi[0x20];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_GetNumOfItems(void *a, int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int SmsStorage_toStr(int v, const char **out) __asm__("FUN_08097a80");
int sSMS_BoolToStr(unsigned int v, const char **out) __asm__("FUN_08090f94");
int ObjectAccessCore_DevProp_GetDevices(void *db, int prop, void *names, void *values, void *ids) __asm__("FUN_08075420");

extern const char empty_str[] __asm__("d_082a6560");
void *memset(void *s, int c, unsigned int n);
extern const char msg_badId[] __asm__("s_082a6568");
extern const char msg_initNames[] __asm__("s_082a659c");
extern const char msg_initValues[] __asm__("s_082a65e8");
extern const char msg_initIds[] __asm__("s_082a6638");
extern const char msg_storage[] __asm__("s_082a6684");
extern const char msg_switch[] __asm__("s_082a66c0");
extern const char s_simId[] __asm__("s_082a66fc");
extern const char msg_addSimId[] __asm__("s_082a6704");
extern const char msg_addSimIdVal[] __asm__("s_082a6748");
extern const char s_imsi[] __asm__("s_082a6790");
extern const char msg_addImsi[] __asm__("s_082a6798");
extern const char msg_addImsiVal[] __asm__("s_082a67d8");
extern const char s_btaddr[] __asm__("s_082a6820");
extern const char msg_addBtaddr[] __asm__("s_082a6828");
extern const char msg_addBtaddrVal[] __asm__("s_082a686c");
extern const char s_imei[] __asm__("s_082a68b4");
extern const char msg_addImei[] __asm__("s_082a68bc");
extern const char msg_addImeiVal[] __asm__("s_082a68fc");
extern const char s_storage[] __asm__("s_082a6558");
extern const char msg_addStorage[] __asm__("s_082a6944");
extern const char msg_addStorageVal[] __asm__("s_082a6988");
extern const char s_switched[] __asm__("s_082a69d4");
extern const char msg_addSwitched[] __asm__("s_082a69e0");
extern const char msg_addSwitchedVal[] __asm__("s_082a6a24");
extern const char msg_getDevices[] __asm__("s_082a6a70");
extern const char msg_getNum[] __asm__("s_082a6ac0");
extern const char msg_getInt[] __asm__("s_082a6b08");
extern const char msg_multiple[] __asm__("s_082a6b50");

int sSMS_GetDeviceID(struct SMS *sms, unsigned int storage, int create, int *id) __asm__("FUN_08091120");

int sSMS_GetDeviceID(struct SMS *sms, unsigned int storage, int create, int *id)
{
    int ret = 1;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    char flag[8];
    int n;
    const char *stor;
    const char *sw;

    flag[0] = empty_str[0];
    memset(&flag[1], 0, 7);
    n = 0;
    stor = 0;


    if (sms == 0)
        ret = 5;
    else if (id == 0) {
        ret = 5;
        CDispatcher_SendError2Router(sms->owner, msg_badId);
    } else if (GCFStrArray_Init(&names) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(sms->owner, msg_initNames);
    } else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(sms->owner, msg_initValues);
    } else if (GCFStrArray_Init(&ids) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(sms->owner, msg_initIds);
    } else if (SmsStorage_toStr(storage, &stor) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(sms->owner, msg_storage);
    } else {
        if (sSMS_BoolToStr(create, &sw) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(sms->owner, msg_switch);
        } else if (sw != 0)
            StarRec_PAL_strcpy(flag, sw);
        if (ret == 1) {
            if (storage < 4) {
                if (storage != 1) {
                    if (GCFStrArray_Add(names, s_simId) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addSimId);
                    } else if (GCFStrArray_Add(values, sms->simId) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addSimIdVal);
                    } else if (GCFStrArray_Add(names, s_imsi) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addImsi);
                    } else if (GCFStrArray_Add(values, sms->imsi) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addImsiVal);
                    }
                }
                if (ret == 1 && storage - 1 < 2) {
                    __asm__ volatile ("" : : "r" (storage));
                    if (GCFStrArray_Add(names, s_btaddr) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addBtaddr);
                    } else if (GCFStrArray_Add(values, sms->btAddr) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addBtaddrVal);
                    } else if (GCFStrArray_Add(names, s_imei) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addImei);
                    } else if (GCFStrArray_Add(values, sms->imei) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(sms->owner, msg_addImeiVal);
                    }
                }
            } else {
                *id = 0;
                ret = 2;
            }
        }
        if (ret == 1) {
            if (GCFStrArray_Add(names, s_storage) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(sms->owner, msg_addStorage);
            } else if (GCFStrArray_Add(values, stor) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(sms->owner, msg_addStorageVal);
            } else if (create != 2) {
                if (GCFStrArray_Add(names, s_switched) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(sms->owner, msg_addSwitched);
                } else if (GCFStrArray_Add(values, flag) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(sms->owner, msg_addSwitchedVal);
                }
            }
        }
        if (ret == 1) {
            if (ObjectAccessCore_DevProp_GetDevices(sms->oacore, sms->devProp, names, values, ids) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(sms->owner, msg_getDevices);
            } else if (GCFStrArray_GetNumOfItems(ids, &n) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(sms->owner, msg_getNum);
            } else if (n == 1) {
                if (GCFStrArray_GetAsInteger(ids, 0, id) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(sms->owner, msg_getInt);
                }
            } else if (n == 0)
                *id = 0;
            else {
                ret = 5;
                CDispatcher_SendError2Router(sms->owner, msg_multiple);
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
