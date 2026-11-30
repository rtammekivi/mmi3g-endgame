/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct DataCtrlInfo {
    const char *service;
    const char *component;
};

struct DataCtrl {
    void *owner;
    struct DataCtrlInfo *info;
    char sendDest[64];
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *list;
};

struct DataCtrlEntry {
    int type;
    char name[64];
    union {
        char assigned[64];
        struct {
            int a;
            int b;
        } v;
    } u;
    int dataType;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned long *len) __asm__("FUN_08048070");

int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned long *len) __asm__("FUN_08048000");
int StarRec_LL_init(void *list) __asm__("FUN_0804801c");
int StarRec_LL_addLast(void *list, void *item) __asm__("FUN_080481a4");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
int DataType_fromStr(const char *s, int *out) __asm__("FUN_08060b7c");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_append(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc65c");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int DataCtrl_RegisterCallbacks(struct DataCtrl *m) __asm__("FUN_08060c94");
int DataCtrl_DeInit(struct DataCtrl **pp) __asm__("FUN_0805fe6c");

extern const char msg_malloc[] __asm__("s_0826027c");
extern const char msg_service[] __asm__("s_082602ac");
extern const char msg_component[] __asm__("s_082602d4");
extern const char msg_llInit[] __asm__("s_08260300");
extern const char str_zero[] __asm__("d_0826032c");
extern const char msg_configMgr[] __asm__("s_0826036c");
extern const char key_svcCompNameList[] __asm__("s_082603a8");
extern const char msg_getElem[] __asm__("s_082603b8");
extern const char msg_elemEmpty[] __asm__("s_0826040c");
extern const char msg_elemLong[] __asm__("s_08260460");
extern const char str_phonebook[] __asm__("s_082604a4");
extern const char key_name[] __asm__("s_082604b0");
extern const char key_type[] __asm__("s_082604b8");
extern const char str_btPhone[] __asm__("s_082604c0");
extern const char key_assignedPhone[] __asm__("s_082604d4");
extern const char str_empty[] __asm__("d_082604e2+2");
extern const char msg_getAssignedPhone[] __asm__("s_082604e8");
extern const char msg_assignedPhoneLong[] __asm__("s_08260538");
extern const char msg_assignedPhoneEmpty[] __asm__("s_08260578");
extern const char str_deviceData[] __asm__("s_082605b4");
extern const char msg_getName[] __asm__("s_082605c0");
extern const char msg_getType[] __asm__("s_08260608");
extern const char msg_badType[] __asm__("s_08260650");
extern const char key_assignedDevice[] __asm__("s_082606ec");
extern const char str_sms[] __asm__("d_082606fb+1");
extern const char msg_nameLen[] __asm__("s_08260700");
extern const char msg_getAssignedDevice[] __asm__("s_08260744");
extern const char msg_assignedDeviceLong[] __asm__("s_08260794");
extern const char msg_assignedDeviceEmpty[] __asm__("s_082607d4");
extern const char str_vcard[] __asm__("s_08260810");
extern const char msg_vcardNameLen[] __asm__("s_08260818");
extern const char msg_entryMalloc[] __asm__("s_08260858");
extern const char msg_addLast[] __asm__("s_082608a0");
extern const char msg_noInstance[] __asm__("s_082608e8");
extern const char msg_dsInit1[] __asm__("s_0826092c");
extern const char str_pbHeader[] __asm__("s_08260964");
extern const char msg_dsAppend1[] __asm__("s_082609a0");
extern const char msg_dsInit2[] __asm__("s_082609d8");
extern const char str_vcHeader[] __asm__("s_08260a10");
extern const char msg_dsAppend2[] __asm__("s_08260a48");
extern const char str_ddHeader[] __asm__("s_08260a80");
extern const char msg_dsInit3[] __asm__("s_08260abc");
extern const char str_smsHeader[] __asm__("s_08260af4");
extern const char msg_dsAppend3[] __asm__("s_08260b28");
extern const char msg_getFirst[] __asm__("s_08260b60");
extern const char fmt_pb[] __asm__("s_08260b9c");
extern const char fmt_vc[] __asm__("s_08260ba8");
extern const char fmt_dd[] __asm__("s_08260bb0");
extern const char msg_noConfig[] __asm__("s_08260bbc");
extern const char msg_getCount[] __asm__("s_08260c0c");
extern const char key_sendDest[] __asm__("s_08260c5c");
extern const char msg_getSendDest[] __asm__("s_08260c70");
extern const char msg_sendDestLong[] __asm__("s_08260cd8");
extern const char msg_checkDef[] __asm__("s_08260d34");
extern const char str_msgMgrThread[] __asm__("s_08260d6c");
extern const char msg_gcfMsgMgr[] __asm__("s_08260d88");
extern const char msg_regCb[] __asm__("s_08260db4");
extern const char msg_sysCallMgr[] __asm__("s_08260dec");

int DataCtrl_Init(struct DataCtrl **pp, void *owner, void *cfg, struct DataCtrlInfo *info) __asm__("FUN_0805ff84");

static __inline__ int sDataCtrl_CheckDefValues(struct DataCtrl *m, void *cfg)
{
    int err = 0;
    char key[64];
    unsigned int count;
    const char *value;
    unsigned long len;
    unsigned int i;
    dynstring_t *dsPb;
    dynstring_t *dsVc;
    dynstring_t *dsDd;
    dynstring_t *dsSms;
    struct DataCtrlEntry *entry;
    unsigned int nPb;
    unsigned int nVc;
    unsigned int nDd;
    unsigned int nSms;

    len = 0;
    value = 0;
    dsPb = 0;
    dsVc = 0;
    dsDd = 0;
    dsSms = 0;
    count = 0;
    nPb = 0;
    nVc = 0;
    nDd = 0;
    nSms = 0;
    entry = 0;
    key[0] = str_zero[0];
    memset(key + 1, 0, sizeof(key) - 1);
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else {
        switch (ConfigMgr_GetArrayCount(cfg, m->info->service, key_svcCompNameList, &count)) {
        case 0:
            for (i = 0; (i < count) & !err; i++) {
                if (ConfigMgr_GetValueStringElem(cfg, m->info->service, key_svcCompNameList, i, &value, &len) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_getElem);
                } else if (len == 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_elemEmpty);
                } else if (len > 63) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_elemLong);
                } else if (StarRec_PAL_strncmp(str_phonebook, value, StarRec_PAL_strlen(str_phonebook)) == 0) {
                    StarRec_PAL_memset(key, 0, sizeof(key));
                    StarRec_PAL_strncpy(key, value, len);
                    if (ConfigMgr_GetValueStringDef(cfg, key, key_name, key, &value, &len) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_getName);
                    } else if (len > 63) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_nameLen);
                    } else if ((entry = internStarRec_PAL_malloc(sizeof(*entry))) == 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_entryMalloc);
                    } else {
                        StarRec_PAL_memset(entry, 0, sizeof(*entry));
                        StarRec_PAL_strncpy(entry->name, value, len);
                        entry->type = 0;
                        if (ConfigMgr_GetValueStringDef(cfg, key, key_type, str_btPhone, &value, &len) != 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getType);
                        } else if (DataType_fromStr(value, &entry->dataType) == 1) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_badType);
                        } else if (ConfigMgr_GetValueStringDef(cfg, key, key_assignedPhone, str_empty, &value, &len) != 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getAssignedPhone);
                        } else if (len > 63) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_assignedPhoneLong);
                        } else if (len == 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_assignedPhoneEmpty);
                        } else {
                            StarRec_PAL_strncpy(entry->u.assigned, value, len);
                            if (StarRec_LL_addLast(m->list, entry) != 0) {
                                internStarRec_PAL_free(entry);
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_addLast);
                            } else
                                nPb++;
                        }
                    }
                } else if (StarRec_PAL_strncmp(str_deviceData, value, StarRec_PAL_strlen(str_deviceData)) == 0) {
                    StarRec_PAL_memset(key, 0, sizeof(key));
                    StarRec_PAL_strncpy(key, value, len);
                    if (ConfigMgr_GetValueStringDef(cfg, key, key_name, key, &value, &len) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_getName);
                    } else if (len > 63) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_nameLen);
                    } else if ((entry = internStarRec_PAL_malloc(sizeof(*entry))) == 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_entryMalloc);
                    } else {
                        StarRec_PAL_memset(entry, 0, sizeof(*entry));
                        StarRec_PAL_strncpy(entry->name, value, len);
                        entry->type = 2;
                        if (ConfigMgr_GetValueStringDef(cfg, key, key_type, str_btPhone, &value, &len) != 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getType);
                        } else if (DataType_fromStr(value, &entry->dataType) == 1) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_badType);
                        } else if (ConfigMgr_GetValueStringDef(cfg, key, key_assignedDevice, str_empty, &value, &len) != 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getAssignedDevice);
                        } else if (len > 63) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_assignedDeviceLong);
                        } else if (len == 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_assignedDeviceEmpty);
                        } else {
                            StarRec_PAL_strncpy(entry->u.assigned, value, len);
                            if (StarRec_LL_addLast(m->list, entry) != 0) {
                                internStarRec_PAL_free(entry);
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_addLast);
                            } else
                                nDd++;
                        }
                    }
                } else if (StarRec_PAL_strncmp(str_sms, value, StarRec_PAL_strlen(str_sms)) == 0) {
                    StarRec_PAL_memset(key, 0, sizeof(key));
                    StarRec_PAL_strncpy(key, value, len);
                    if (ConfigMgr_GetValueStringDef(cfg, key, key_name, key, &value, &len) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_getName);
                    } else if (len > 63) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_nameLen);
                    } else if ((entry = internStarRec_PAL_malloc(sizeof(*entry))) == 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_entryMalloc);
                    } else {
                        StarRec_PAL_memset(entry, 0, sizeof(*entry));
                        StarRec_PAL_strncpy(entry->name, value, len);
                        entry->type = 3;
                        if (ConfigMgr_GetValueStringDef(cfg, key, key_assignedDevice, str_empty, &value, &len) != 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getAssignedDevice);
                        } else if (len > 63) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_assignedDeviceLong);
                        } else if (len == 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_assignedDeviceEmpty);
                        } else {
                            StarRec_PAL_strncpy(entry->u.assigned, value, len);
                            if (StarRec_LL_addLast(m->list, entry) != 0) {
                                internStarRec_PAL_free(entry);
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_addLast);
                            } else
                                nSms++;
                        }
                    }
                } else if (StarRec_PAL_strncmp(str_vcard, value, StarRec_PAL_strlen(str_vcard)) == 0) {
                    StarRec_PAL_memset(key, 0, sizeof(key));
                    StarRec_PAL_strncpy(key, value, len);
                    if (ConfigMgr_GetValueStringDef(cfg, key, key_name, key, &value, &len) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_getName);
                    } else if (len > 63) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_vcardNameLen);
                    } else if ((entry = internStarRec_PAL_malloc(sizeof(*entry))) == 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_entryMalloc);
                    } else {
                        StarRec_PAL_memset(entry, 0, sizeof(*entry));
                        entry->type = 1;
                        entry->u.v.a = -1;
                        entry->u.v.b = 0;
                        StarRec_PAL_strncpy(entry->name, value, len);
                        if (StarRec_LL_addLast(m->list, entry) != 0) {
                            internStarRec_PAL_free(entry);
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_addLast);
                        } else
                            nVc++;
                    }
                }
            }
            if (nPb == 0 && nVc == 0 && nDd == 0 && nSms == 0)
                CDispatcher_SendInfo2Router(m->owner, msg_noInstance);
            else {
                entry = 0;
                if (dynstring_init(&dsPb) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsInit1);
                else if (dynstring_append(dsPb, str_pbHeader) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsAppend1);
                else if (dynstring_init(&dsVc) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsInit2);
                else if (dynstring_append(dsVc, str_vcHeader) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsAppend2);
                else if (dynstring_init(&dsDd) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsInit3);
                else if (dynstring_append(dsDd, str_ddHeader) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                else if (dynstring_init(&dsSms) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsInit3);
                else if (dynstring_append(dsSms, str_smsHeader) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                else if (StarRec_LL_getFirst(m->list, &entry) != 0)
                    CDispatcher_SendError2Router(m->owner, msg_getFirst);
                else {
                    while (entry != 0) {
                        switch (entry->type) {
                        case 0:
                            if (dynstring_append(dsPb, fmt_pb, entry->name, entry->u.assigned) != 0)
                                CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                            break;
                        case 1:
                            if (dynstring_append(dsVc, fmt_vc, entry->name) != 0)
                                CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                            break;
                        case 2:
                            if (dynstring_append(dsDd, fmt_dd, entry->name, entry->u.assigned) != 0)
                                CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                            break;
                        case 3:
                            if (dynstring_append(dsSms, fmt_dd, entry->name, entry->u.assigned) != 0)
                                CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                            break;
                        }
                        entry = 0;
                        StarRec_LL_getNext(m->list, &entry);
                    }
                    CDispatcher_SendInfo2Router(m->owner, dsPb->buf);
                    CDispatcher_SendInfo2Router(m->owner, dsVc->buf);
                    CDispatcher_SendInfo2Router(m->owner, dsDd->buf);
                    CDispatcher_SendInfo2Router(m->owner, dsSms->buf);
                }
                if (dsPb != 0)
                    dynstring_deInit(&dsPb);
                if (dsVc != 0)
                    dynstring_deInit(&dsVc);
                if (dsDd != 0)
                    dynstring_deInit(&dsDd);
                if (dsSms != 0)
                    dynstring_deInit(&dsSms);
            }
            break;
        case 9:
            CDispatcher_SendInfo2Router(m->owner, msg_noConfig);
            break;
        default:
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_getCount);
        }
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_sendDest, str_empty, &value, &len) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_getSendDest);
        } else if (len > 63) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendDestLong);
        } else
            StarRec_PAL_strncpy(m->sendDest, value, len);
    }
    return err;
}

int DataCtrl_Init(struct DataCtrl **pp, void *owner, void *cfg, struct DataCtrlInfo *info)
{
    int ret = 0;
    struct DataCtrl *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct DataCtrl))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct DataCtrl));
        m->info = info;
        m->owner = owner;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (StarRec_LL_init(&m->list) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_llInit);
        } else if (sDataCtrl_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 10, str_msgMgrThread, 3) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
        } else if (DataCtrl_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_regCb);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
        } else
            *pp = m;
        if (ret != 0)
            DataCtrl_DeInit(pp);
    }
    return ret;
}
