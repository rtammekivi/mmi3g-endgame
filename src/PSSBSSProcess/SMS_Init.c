/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMSInfo {
    const char *service;
    const char *component;
};

struct SMS {
    void *owner;
    struct SMSInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    int gcfQueueSize;
    void *shm;
    char name[64];
    char *dataAccess;
    int dlTimeout;
    int smsLimit;
    char pad68[0x7c - 0x68];
    void *strArray;
    char pad80[0x154 - 0x80];
    void *mutex;
    char pad158[0x16c - 0x158];
    void *oaMgr;
    char pad170[0x1d4 - 0x170];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned long *len) __asm__("FUN_08048000");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int DataAccess_GetBuf(const char *name, void **val) __asm__("FUN_0806b070");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SharedMemAccess_Create(void **pp, unsigned int size, const void *init) __asm__("FUN_0805c7cc");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int SMS_RegisterCallbacks(struct SMS *m) __asm__("FUN_08097c24");
void SMS_EvtObjectAccessOpenedCB(void *pUserData) __asm__("FUN_08094de4");
int ObjectAccessMgr_RegisterOpenedCB(void *mgr, void (*fn)(void *), void *arg) __asm__("FUN_0807a2c0");
int SMS_DeInit(struct SMS **pp) __asm__("FUN_080909e4");

extern const char msg_malloc[] __asm__("s_082a5fa8");
extern const char msg_service[] __asm__("s_082a5fd4");
extern const char msg_component[] __asm__("s_082a5ff8");
extern const char msg_noConfig[] __asm__("s_082a601c");
extern const char key_name[] __asm__("s_082a6054");
extern const char msg_getName[] __asm__("s_082a605c");
extern const char msg_nameLong[] __asm__("s_082a60ac");
extern const char key_database[] __asm__("s_082a60ec");
extern const char str_defOadb[] __asm__("s_082a60f8");
extern const char msg_getDatabase[] __asm__("s_082a6104");
extern const char msg_calloc[] __asm__("s_082a6158");
extern const char key_dlTimeout[] __asm__("s_082a619c");
extern const char msg_dlTimeout[] __asm__("s_082a61b4");
extern const char key_gcfQueue[] __asm__("s_082a621c");
extern const char msg_gcfQueue[] __asm__("s_082a6230");
extern const char key_smsLimit[] __asm__("s_082a6294");
extern const char msg_smsLimit[] __asm__("s_082a62a0");
extern const char msg_checkDef[] __asm__("s_082a62fc");
extern const char msg_dataAccess[] __asm__("s_082a632c");
extern const char str_msgMgrThread[] __asm__("s_082a6374");
extern const char msg_gcfMsgMgr[] __asm__("s_082a6388");
extern const char msg_shm[] __asm__("s_082a63b0");
extern const char msg_sysCallMgr[] __asm__("s_082a63ec");
extern const char msg_eventMgr[] __asm__("s_082a6420");
extern const char msg_mutex[] __asm__("s_082a6454");
extern const char msg_strArray[] __asm__("s_082a6490");
extern const char msg_regCb[] __asm__("s_082a64c8");
extern const char msg_oaCb[] __asm__("s_082a6504");

int SMS_Init(struct SMS **pp, void *owner, void *cfg, struct SMSInfo *info) __asm__("FUN_08090b30");

static __inline__ int sSMS_GetConfigParams(struct SMS *m, void *cfg)
{
    int err = 0;
    const char *value;
    unsigned long len;
    int dlTimeout;
    int queueSize;

    value = 0;
    len = 0;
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
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_database, str_defOadb, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getDatabase);
            } else if ((m->dataAccess = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                StarRec_PAL_memset(m->dataAccess, 0, 4);
                StarRec_PAL_strncpy(m->dataAccess, value, len);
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
            if (Config_GetInt(cfg, m->info->component, key_gcfQueue, 0, 1, 0x1000, 64, &queueSize) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfQueue);
            } else
                m->gcfQueueSize = queueSize;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_smsLimit, 0, 1, 10000, 10000, &m->smsLimit) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_smsLimit);
            }
        }
    }
    return err;
}

int SMS_Init(struct SMS **pp, void *owner, void *cfg, struct SMSInfo *info)
{
    int ret = 0;
    struct SMS *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct SMS))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct SMS));
        m->info = info;
        m->owner = owner;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sSMS_GetConfigParams(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (DataAccess_GetBuf(m->dataAccess, &m->oaMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_dataAccess);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->gcfQueueSize, str_msgMgrThread, 3) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
        } else if (SharedMemAccess_Create(&m->shm, 4, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_shm);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
        } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_eventMgr);
        } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_mutex);
        } else if (GCFStrArray_Init(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (SMS_RegisterCallbacks(m) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_regCb);
        } else if (ObjectAccessMgr_RegisterOpenedCB(m->oaMgr, SMS_EvtObjectAccessOpenedCB, m) != 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_oaCb);
        } else
            *pp = m;
        if (ret != 0)
            SMS_DeInit(pp);
    }
    return ret;
}
