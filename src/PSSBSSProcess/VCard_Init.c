/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardInfo {
    const char *service;
    const char *component;
};

struct VCard {
    void *owner;
    struct VCardInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    int queueSize;
    void *eventMgr;
    char name[64];
    char dataAccess[64];
    char handOver[64];
    int handOverSet;
    char padDc[0xf4 - 0xdc];
    void *strArray;
    char padF8[0xfc - 0xf8];
    void *oppList;
    char pad100[0x110 - 0x100];
    void *thread;
    void *msgQueue;
    int f118;
    void *mutex;
    char pad120[0x130 - 0x120];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value,
                                unsigned int *len) __asm__("FUN_08048000");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int StarRec_LL_init(void *list) __asm__("FUN_0804801c");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, void (*func)(void *), void *arg) __asm__("FUN_08048984");
void sVCard_ProcessThread(void *arg) __asm__("FUN_0804d7cc");
int VCard_RegisterCallbacks(struct VCard *m) __asm__("FUN_0804ff5c");
int VCard_DeInit(struct VCard **pp) __asm__("FUN_0804c65c");

extern const char msg_malloc[] __asm__("s_08242488");
extern const char msg_service[] __asm__("s_082424b4");
extern const char msg_component[] __asm__("s_082424d8");
extern const char msg_configMgr[] __asm__("s_08242500");
extern const char key_name[] __asm__("s_0824253c");
extern const char msg_getName[] __asm__("s_08242544");
extern const char msg_nameLen[] __asm__("s_08242588");
extern const char key_dataAccess[] __asm__("s_082425cc");
extern const char str_empty[] __asm__("d_082425d7+1");
extern const char msg_getDataAccess[] __asm__("s_082425dc");
extern const char msg_dataAccessLen[] __asm__("s_08242628");
extern const char key_handOver[] __asm__("s_0824267c");
extern const char msg_getHandOver[] __asm__("s_08242690");
extern const char msg_handOverLen[] __asm__("s_082426e4");
extern const char key_queueSize[] __asm__("s_08242738");
extern const char msg_getQueueSize[] __asm__("s_0824274c");
extern const char msg_checkDef[] __asm__("s_082427a4");
extern const char str_msgMgrThread[] __asm__("s_082427d8");
extern const char msg_gcfMsgMgr[] __asm__("s_082427f0");
extern const char msg_sysCallMgr[] __asm__("s_08242818");
extern const char msg_eventMgr[] __asm__("s_08242850");
extern const char msg_strArray[] __asm__("s_08242884");
extern const char msg_llInit[] __asm__("s_082428bc");
extern const char msg_mutexInit[] __asm__("s_082428f4");
extern const char msg_msgQueue[] __asm__("s_08242930");
extern const char str_processThread[] __asm__("s_08242964");
extern const char msg_threadInit[] __asm__("s_0824297c");
extern const char msg_threadCreate[] __asm__("s_082429bc");
extern const char msg_callbacks[] __asm__("s_082429fc");

int VCard_Init(struct VCard **pp, void *owner, void *cfg, struct VCardInfo *info) __asm__("FUN_0804c854");

static __inline__ int sVCard_CheckDefValues(struct VCard *m, void *cfg)
{
    int ret = 0;
    char *value;
    unsigned int len;
    int val;

    len = 0;
    value = 0;
    val = 0;
    if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_name, m->info->component, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getName);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameLen);
        } else
            StarRec_PAL_strncpy(m->name, value, len);
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_dataAccess, str_empty, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getDataAccess);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_dataAccessLen);
        } else
            StarRec_PAL_strncpy(m->dataAccess, value, len);
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_handOver, str_empty, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getHandOver);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_handOverLen);
        } else if (len != 0) {
            StarRec_PAL_strncpy(m->handOver, value, len);
            m->handOverSet = 1;
        }
        if (Config_GetInt(cfg, m->info->component, key_queueSize, 0, 1, 0x1000, 64, &val) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getQueueSize);
        } else
            m->queueSize = val;
    }
    return ret;
}

int VCard_Init(struct VCard **pp, void *owner, void *cfg, struct VCardInfo *info)
{
    int ret = 0;
    struct VCard *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct VCard))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct VCard));
        m->info = info;
        m->f118 = 0x1000;
        m->owner = owner;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sVCard_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->queueSize, str_msgMgrThread, 3) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
        } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_eventMgr);
        } else if (GCFStrArray_Init(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (StarRec_LL_init(&m->oppList) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_llInit);
        } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_mutexInit);
        } else if (MsgQueue_Init(&m->msgQueue, 0x1000) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_msgQueue);
        } else if (StarRec_PAL_ThreadInit(&m->thread, str_processThread, 3) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_threadInit);
        } else if (StarRec_PAL_ThreadCreate(m->thread, sVCard_ProcessThread, m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_threadCreate);
        } else if (VCard_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_callbacks);
        } else
            *pp = m;
        if (ret != 0)
            VCard_DeInit(pp);
    }
    return ret;
}
