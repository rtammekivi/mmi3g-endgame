/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATCmd;

struct ATCmdSet {
    struct ATCmd **list;
    int f4;
    unsigned int f8;
};

struct ATCtx {
    struct ATCmdSet *cmds;
};

struct ATArgs {
    char *buf;
    unsigned int size;
    int count;
};

struct PhonebookInfo {
    const char *service;
    const char *component;
};

struct PhonebookPrio {
    int val;
    const char *name;
};

struct PhonebookSlot {
    int state;
    int f4;
    int valid;
    int id;
    char pad10[0x24 - 0x10];
};

struct PhonebookStorageSlot {
    int state;
    int id;
};

struct Phonebook {
    void *owner;
    struct PhonebookInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    int gcfQueueSize;
    int inQueueSize;
    void *sharedMem;
    char name[64];
    char dataAccess[64];
    int dlTimeout;
    int blockSizeAT;
    int pbLimit;
    int pbLimitMult;
    int caching;
    char pad0b4[0x0cc - 0x0b4];
    void *strArray;
    char pad0d0[0x274 - 0x0d0];
    long prio;
    char region[0x33c - 0x278];
    char profile[64];
    struct {
        void *mutex;
        void *queue;
    } mq;
    int *svcOrder;
    unsigned int svcCount;
    int state1;
    int state2;
    int state3;
    unsigned char matrix[7][13];
    struct PhonebookSlot slotA[13];
    struct PhonebookSlot slotB[13];
    struct PhonebookStorageSlot storages[7];
    void *thread;
    void *threadQueue;
    void *mutex;
    unsigned char filter[4];
    char simuAddr[20];
    int cfgAt[6];
    int cfgIrmc[2];
    int cfgFbus[2];
    int cfgAccAt[2];
    int x828;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned long *len) __asm__("FUN_08048070");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned long *len) __asm__("FUN_08048000");
int ConfigMgr_GetValueString(void *cfg, const char *section, const char *key, const char **value,
                             unsigned long *len) __asm__("FUN_08048054");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out) __asm__("FUN_080484d0");
int Protocol_fromStr(const char *s, int *out) __asm__("FUN_0805c6a4");
int PbStorage_fromStr(const char *s, int *out) __asm__("FUN_0805c4e4");
int PbType_fromStr(const char *s, int *out) __asm__("FUN_0805c554");
int VCardClass_fromStr(const char *s, unsigned int *out) __asm__("FUN_0805c6f8");
int AT_Init(struct ATCtx *at, struct ATCmdSet *cmds) __asm__("FUN_081577c0");
int AT_ArgsInit(struct ATArgs *a, char *buf, unsigned int size) __asm__("FUN_081581d8");
int AT_Parse(struct ATCtx *at, const char *s, unsigned int len, int *cmd, struct ATArgs *args) __asm__("FUN_08157908");
int AT_ParamCount(struct ATArgs *args, unsigned int *count) __asm__("FUN_08158618");
int AT_ParamString(struct ATArgs *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SharedMemAccess_Create(void **pp, unsigned int size, const void *init) __asm__("FUN_0805c7cc");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, int (*func)(struct Phonebook *), void *arg) __asm__("FUN_08048984");
int Phonebook_RegisterCallbacks(struct Phonebook *m) __asm__("FUN_0805c94c");
int Phonebook_BckGrndDwnldWorkerThread(struct Phonebook *pb) __asm__("FUN_080580a0");
int Phonebook_DeInit(struct Phonebook **pp) __asm__("FUN_08051d80");

extern const char msg_malloc[] __asm__("s_0824ade8");
extern const char str_default[] __asm__("s_0824ae18");
extern const char str_europe[] __asm__("s_0824ae20");
extern const char msg_service[] __asm__("s_0824ae28");
extern const char msg_component[] __asm__("s_0824ae50");
extern const char str_zero[] __asm__("d_0824ae7a+2");
extern const char msg_noConfig[] __asm__("s_0824aebc");
extern const char key_name[] __asm__("s_0824aefc");
extern const char msg_getName[] __asm__("s_0824af04");
extern const char msg_nameLong[] __asm__("s_0824af5c");
extern const char key_dataAccess[] __asm__("s_0824afa8");
extern const char str_empty[] __asm__("d_0824a93d+251");
extern const char msg_getDataAccess[] __asm__("s_0824afb4");
extern const char key_svcOrder[] __asm__("s_0824b010");
extern const char msg_calloc[] __asm__("s_0824b028");
extern const char msg_getSvcOrder[] __asm__("s_0824b070");
extern const char msg_svcOrderEmpty[] __asm__("s_0824b0d8");
extern const char msg_svcType[] __asm__("s_0824b134");
extern const char key_dlTimeout[] __asm__("s_0824b18c");
extern const char msg_dlTimeout[] __asm__("s_0824b1a4");
extern const char key_blockSize[] __asm__("s_0824b210");
extern const char msg_blockSize[] __asm__("s_0824b224");
extern const char key_gcfQueue[] __asm__("s_0824b290");
extern const char msg_gcfQueue[] __asm__("s_0824b2a4");
extern const char key_inQueue[] __asm__("s_0824b310");
extern const char key_pbLimit[] __asm__("s_0824b32c");
extern const char msg_pbLimit[] __asm__("s_0824b33c");
extern const char key_pbLimitMult[] __asm__("s_0824b3a0");
extern const char msg_pbLimitMult[] __asm__("s_0824b3c0");
extern const char key_storages[] __asm__("s_0824b434");
extern const char msg_getStorages[] __asm__("s_0824b440");
extern const char msg_storageLong[] __asm__("s_0824b49c");
extern const struct ATCmdSet storageCmds __asm__("d_0824b4df+1");
extern const char msg_storageEntry[] __asm__("s_0824b4ec");
extern const char msg_atInit[] __asm__("s_0824b564");
extern const char msg_atArgsInit[] __asm__("s_0824b5ac");
extern const char msg_atParse[] __asm__("s_0824b5f8");
extern const char msg_atParamCount[] __asm__("s_0824b640");
extern const char msg_atParamNum[] __asm__("s_0824b694");
extern const char msg_atParam1[] __asm__("s_0824b6d8");
extern const char msg_storageType[] __asm__("s_0824b72c");
extern const char msg_atParam2[] __asm__("s_0824b774");
extern const char msg_pbType[] __asm__("s_0824b7c8");
extern const char key_caching[] __asm__("s_0824b814");
extern const char msg_caching[] __asm__("s_0824b81c");
extern const char key_classFilter[] __asm__("s_0824b87c");
extern const char msg_getClassFilter[] __asm__("s_0824b890");
extern const char msg_classFilterLong[] __asm__("s_0824b8f8");
extern const char msg_vcardClass[] __asm__("s_0824b948");
extern const char key_simuAddr[] __asm__("s_0824b990");
extern const char msg_simuAddr[] __asm__("s_0824b9a0");
extern const char key_cfgAt[] __asm__("s_0824ba04");
extern const char msg_cfgAtCount[] __asm__("s_0824ba0c");
extern const char msg_cfgAt[] __asm__("s_0824ba6c");
extern const char key_cfgIrmc[] __asm__("s_0824bab8");
extern const char msg_cfgIrmcCount[] __asm__("s_0824bac0");
extern const char msg_cfgIrmc[] __asm__("s_0824bb20");
extern const char key_cfgFbus[] __asm__("s_0824bb6c");
extern const char msg_cfgFbusCount[] __asm__("s_0824bb74");
extern const char msg_cfgFbus[] __asm__("s_0824bbd4");
extern const char key_cfgAccAt[] __asm__("s_0824bc20");
extern const char msg_cfgAccAtCount[] __asm__("s_0824bc2c");
extern const char msg_cfgAccAt[] __asm__("s_0824bc90");
extern const char sec_dss[] __asm__("d_0824bcdc");
extern const char key_dlPrio[] __asm__("s_0824bce0");
extern const struct PhonebookPrio prioTab[7] __asm__("d_0824c006+182");
extern const char msg_checkDef[] __asm__("s_0824bcf4");
extern const char str_msgMgrThread[] __asm__("s_0824bd2c");
extern const char msg_gcfMsgMgr[] __asm__("s_0824bd48");
extern const char msg_sharedMem[] __asm__("s_0824bd74");
extern const char msg_sysCallMgr[] __asm__("s_0824bdb4");
extern const char msg_eventMgr[] __asm__("s_0824bdf0");
extern const char msg_mutex[] __asm__("s_0824be28");
extern const char msg_msgQueue[] __asm__("s_0824be68");
extern const char msg_strArray[] __asm__("s_0824bea0");
extern const char msg_msgQueue2[] __asm__("s_0824bedc");
extern const char str_bgDlThread[] __asm__("s_0824bf18");
extern const char msg_threadInit[] __asm__("s_0824bf38");
extern const char msg_threadCreate[] __asm__("s_0824bf7c");
extern const char msg_regCb[] __asm__("s_0824bfc0");

int Phonebook_Init(struct Phonebook **pp, void *owner, void *cfg, struct PhonebookInfo *info) __asm__("FUN_08051f80");

static __inline__ int sPhonebook_SetStorageMatrix(struct Phonebook *const m, const char *s)
{
    int err = 0;
    struct ATCmdSet cmds = storageCmds;
    struct ATArgs args;
    char argBuf[512];
    char str[32];
    struct ATCtx at;
    int cmd;
    unsigned int n;
    unsigned int outLen;
    int storage;
    int type;
    unsigned int i;

    cmd = 0;
    n = 0;
    outLen = 0;
    storage = 0;
    type = 0;
    if (m == 0)
        err = 1;
    else if (StarRec_PAL_strlen(s) == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_storageEntry);
    } else if (AT_Init(&at, &cmds) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_atInit);
    } else if (AT_ArgsInit(&args, argBuf, sizeof(argBuf)) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_atArgsInit);
    } else if (AT_Parse(&at, s, StarRec_PAL_strlen(s), &cmd, &args) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_atParse);
    } else if (AT_ParamCount(&args, &n) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_atParamCount);
    } else if (n < 2) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_atParamNum);
    } else if (AT_ParamString(&args, 0, str, sizeof(str), &outLen) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_atParam1);
    } else if (PbStorage_fromStr(str, &storage) == 1) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_storageType);
    } else {
        for (i = 1; (i < n) & !err; i++) {
            if (AT_ParamString(&args, i, str, sizeof(str), &outLen) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_atParam2);
            } else if (PbType_fromStr(str, &type) == 1) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_pbType);
            } else
                m->matrix[storage][type] = 1;
        }
    }
    return err;
}

static __inline__ int sPhonebook_CheckDefValues(struct Phonebook *const m, void *cfg)
{
    int err = 0;
    char key[64];
    char buf[128];
    const char *value;
    unsigned long len;
    int proto;
    int dlTimeout;
    int queueSize;
    unsigned int storageCount;
    int caching;
    unsigned int filterCount;
    unsigned int cls;
    unsigned int i;

    proto = 0;
    value = 0;
    len = 0;
    key[0] = str_zero[0];
    memset(key + 1, 0, sizeof(key) - 1);
    dlTimeout = 0;
    queueSize = 0;
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_noConfig);
    } else {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_name, m->info->component, &value, &len) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_getName);
        } else if (len > 63) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameLong);
        } else
            StarRec_PAL_strncpy(m->name, value, len);
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_dataAccess, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getDataAccess);
            } else
                StarRec_PAL_strncpy(m->dataAccess, value, len);
        }
        if (err == 0) {
            switch (ConfigMgr_GetArrayCount(cfg, m->info->component, key_svcOrder, &m->svcCount)) {
            case 9:
                m->svcCount = 1;
                if ((m->svcOrder = internStarRec_PAL_calloc(1, sizeof(int))) == 0) {
                    m->svcCount = 0;
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc);
                } else
                    m->svcOrder[0] = 1;
                break;
            case 0:
                if ((m->svcOrder = internStarRec_PAL_calloc(m->svcCount, sizeof(int))) == 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc);
                } else {
                    for (i = 0; (i < m->svcCount) & !err; i++) {
                        if (ConfigMgr_GetValueStringElem(cfg, m->info->component, key_svcOrder, i, &value, &len) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getSvcOrder);
                        } else if (len == 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_svcOrderEmpty);
                        } else {
                            StarRec_PAL_memset(key, 0, sizeof(key));
                            StarRec_PAL_strncpy(key, value, len);
                            if (Protocol_fromStr(key, &proto) == 1) {
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_svcType);
                            } else
                                m->svcOrder[i] = proto;
                        }
                    }
                    if (err == 1)
                        m->svcOrder[0] = m->svcCount = 1;
                }
                break;
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_dlTimeout, 0, 1, 0x7fffffff, 100, &dlTimeout) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dlTimeout);
            } else
                m->dlTimeout = dlTimeout;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_blockSize, 0, 1, 0x400, 10, &m->blockSizeAT) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_blockSize);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_gcfQueue, 0, 1, 0x1000, 64, &queueSize) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfQueue);
            } else
                m->gcfQueueSize = queueSize;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_inQueue, 0, 1, 0x1000, 0x100, &queueSize) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfQueue);
            } else
                m->inQueueSize = queueSize;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_pbLimit, 0, 1, 10000, 10000, &m->pbLimit) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_pbLimit);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_pbLimitMult, 0, 1, 10, 4, &m->pbLimitMult) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_pbLimitMult);
            }
        }
        if (err == 0) {
            storageCount = 0;
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_storages, &storageCount) == 0) {
                for (i = 0; (i < storageCount) & !err; i++) {
                    if (ConfigMgr_GetValueStringElem(cfg, m->info->component, key_storages, i, &value, &len) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_getStorages);
                    } else if (len > 127) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_storageLong);
                    } else {
                        StarRec_PAL_memset(buf, 0, sizeof(buf));
                        StarRec_PAL_strncpy(buf, value, len);
                        err = sPhonebook_SetStorageMatrix(m, buf);
                    }
                }
            }
        }
        if (err == 0) {
            caching = 0;
            if (Config_GetInt(cfg, m->info->component, key_caching, 0, 0, 1, 0, &caching) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_caching);
            } else
                m->caching = caching == 1;
        }
        if (err == 0) {
            filterCount = 0;
            cls = 0;
            switch (ConfigMgr_GetArrayCount(cfg, m->info->component, key_classFilter, &filterCount)) {
            case 9:
                for (cls = 0; cls < 4; cls++)
                    m->filter[cls] = 1;
                break;
            case 0:
                for (i = 0; (i < filterCount) & !err; i++) {
                    if (ConfigMgr_GetValueStringElem(cfg, m->info->component, key_classFilter, i, &value, &len) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_getClassFilter);
                    } else if (len > 127) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_classFilterLong);
                    } else {
                        StarRec_PAL_memset(buf, 0, sizeof(buf));
                        StarRec_PAL_strncpy(buf, value, len);
                        if (VCardClass_fromStr(buf, &cls) == 1) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_vcardClass);
                        } else
                            m->filter[cls] = 1;
                    }
                }
                break;
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_simuAddr, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_simuAddr);
            } else
                StarRec_PAL_strncpy(m->simuAddr, value, len);
        }
        if (err == 0) {
            unsigned int n;
            int v[6];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgAt, &n) == 0) {
                if (n != 6) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgAtCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgAt, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgAt);
                        }
                    if (err == 0) {
                        m->cfgAt[0] = v[0];
                        m->cfgAt[1] = v[1];
                        m->cfgAt[2] = v[2];
                        m->cfgAt[3] = v[3];
                        m->cfgAt[4] = v[4];
                        m->cfgAt[5] = v[5];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgIrmc, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgIrmcCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgIrmc, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgIrmc);
                        }
                    if (err == 0) {
                        m->cfgIrmc[0] = v[0];
                        m->cfgIrmc[1] = v[1];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgFbus, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgFbusCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgFbus, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgFbus);
                        }
                    if (err == 0) {
                        m->cfgFbus[0] = v[0];
                        m->cfgFbus[1] = v[1];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgAccAt, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgAccAtCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgAccAt, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgAccAt);
                        }
                    if (err == 0) {
                        m->cfgAccAt[0] = v[0];
                        m->cfgAccAt[1] = v[1];
                    }
                }
            }
        }
        if (err != 1) {
            const char *prio;
            unsigned long prioLen;

            if (ConfigMgr_GetValueString(cfg, sec_dss, key_dlPrio, &prio, &prioLen) == 0)
                for (i = 0; i < 7; i++)
                    if (prioLen == StarRec_PAL_strlen(prioTab[i].name)
                        && StarRec_PAL_memcmp(prio, prioTab[i].name, prioLen) == 0) {
                        m->prio = prioTab[i].val;
                        break;
                    }
        }
    }
    return err;
}

int Phonebook_Init(struct Phonebook **pp, void *owner, void *cfg, struct PhonebookInfo *info)
{
    int ret = 0;
    struct Phonebook *m;
    unsigned int i;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct Phonebook))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct Phonebook));
        m->info = info;
        m->owner = owner;
        StarRec_PAL_strcpy(m->profile, str_default);
        m->state1 = 1;
        m->state2 = 2;
        m->prio = 3;
        m->state3 = 3;
        StarRec_PAL_strcpy(m->region, str_europe);
        m->x828 = 0;
        for (i = 0; i < 7; i++) {
            m->storages[i].state = m->state3;
            m->storages[i].id = -1;
        }
        for (i = 0; i < 13; i++) {
            m->slotA[i].state = m->state1;
            m->slotA[i].id = -1;
            m->slotA[i].valid = 1;
            m->slotB[i].state = m->state1;
            m->slotB[i].id = -1;
            m->slotB[i].valid = 1;
        }
        m->slotA[6].valid = m->slotB[6].valid = 0;
        if (m->info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (m->info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sPhonebook_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->gcfQueueSize, str_msgMgrThread, m->prio) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
        } else if (SharedMemAccess_Create(&m->sharedMem, 4, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sharedMem);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
        } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_eventMgr);
        } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_mutex);
        } else if (MsgQueue_Init(&m->mq.queue, m->inQueueSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_msgQueue);
        } else if (GCFStrArray_Init(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (MsgQueue_Init(&m->threadQueue, 4) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_msgQueue2);
        } else if (StarRec_PAL_ThreadInit(&m->thread, str_bgDlThread, m->prio) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_threadInit);
        } else if (StarRec_PAL_ThreadCreate(m->thread, Phonebook_BckGrndDwnldWorkerThread, m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_threadCreate);
        } else if (Phonebook_RegisterCallbacks(m) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_regCb);
        } else
            *pp = m;
        if (ret != 0)
            Phonebook_DeInit(pp);
    }
    return ret;
}
