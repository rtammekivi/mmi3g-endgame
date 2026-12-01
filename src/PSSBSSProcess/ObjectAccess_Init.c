/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessInfo {
    const char *service;
    const char *component;
};

struct ObjectAccess {
    void *owner;
    struct ObjectAccessInfo *info;
    void *gcfMsgMgr;
    void *eventMgr;
    void *mutex;
    void *core;
    void *container;
    int queueSize;
    char *name;
    char *fileName;
    int busyTimeout;
    int initCompress;
    int initSync;
    char *traceFile;
    int trace;
    char pad3c[4];
    void *strArray;
    int f44;
    char pad48[4];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int DataAccess_AllocBuf(unsigned int n) __asm__("FUN_0806aeac");
int ObjectAccessCore_Create(void **pp) __asm__("FUN_08079e20");
int ObjectAccessCore_SetCallback(void *db, void *cb, void *ctx) __asm__("FUN_0807a470");
void DataAccess_Trace(void **owner, int type, const char *msg) __asm__("FUN_0806ae70");
int DataAccess_AddBuf(const char *name, void *val) __asm__("FUN_0806af30");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int dsdk_NewList(void **pp) __asm__("FUN_080904a0");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int ObjectAccess_Open(struct ObjectAccess *m) __asm__("FUN_0806bd44");
int ObjectAccess_RegisterCallbacks(struct ObjectAccess *m) __asm__("FUN_0806b4d8");
int ObjectAccess_DeInit(struct ObjectAccess **pp) __asm__("FUN_0806a7d0");

extern const char msg_revision[] __asm__("s_0826f730");
extern const char str_empty[] __asm__("d_0826f799+3");
extern const char fmt_dbVersion[] __asm__("s_0826f81c");
extern const char msg_malloc[] __asm__("s_0826f868");
extern const char msg_service[] __asm__("s_0826f89c");
extern const char msg_component[] __asm__("s_0826f8c8");
extern const char msg_configMgr[] __asm__("s_0826f8f8");
extern const char key_database[] __asm__("s_0826f93c");
extern const char def_database[] __asm__("s_0826f948");
extern const char msg_getDatabase[] __asm__("s_0826f954");
extern const char msg_calloc[] __asm__("s_0826f9b4");
extern const char key_filename[] __asm__("s_0826fa00");
extern const char str_empty2[] __asm__("d_0826fa09+3");
extern const char msg_getFilename[] __asm__("s_0826fa10");
extern const char key_busyTimeout[] __asm__("s_0826fa70");
extern const char msg_busyTimeout[] __asm__("s_0826fa7c");
extern const char key_initCompress[] __asm__("s_0826fae4");
extern const char msg_initCompress[] __asm__("s_0826faf4");
extern const char key_traceFilename[] __asm__("s_0826fb5c");
extern const char key_initSync[] __asm__("s_0826fb6c");
extern const char msg_initSync[] __asm__("s_0826fb78");
extern const char msg_getConfig[] __asm__("s_0826fbdc");
extern const char msg_strArray[] __asm__("s_0826fc28");
extern const char msg_mgrInit[] __asm__("s_0826fc68");
extern const char msg_coreInit[] __asm__("s_0826fcac");
extern const char msg_setLogInfo[] __asm__("s_0826fcf0");
extern const char msg_mgrAdd[] __asm__("s_0826fd3c");
extern const char str_msgMgrThread[] __asm__("s_0826fd80");
extern const char msg_gcfMsgMgr[] __asm__("s_0826fda0");
extern const char msg_container[] __asm__("s_0826fddc");
extern const char msg_mutexInit[] __asm__("s_0826fe20");
extern const char msg_eventMgr[] __asm__("s_0826fe64");

int ObjectAccess_Init(struct ObjectAccess **pp, void *owner, void *cfg, struct ObjectAccessInfo *info)
    __asm__("FUN_0806a948");

static __inline__ int sObjectAccess_GetConfigParams(struct ObjectAccess *m, void *cfg)
{
    int ret = 0;
    char *value;
    unsigned int len;

    len = 0;
    value = 0;
    if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_database, def_database, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getDatabase);
        } else if ((m->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_calloc);
        } else
            StarRec_PAL_strncpy(m->name, value, len);
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_filename, str_empty2, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_getFilename);
            } else if ((m->fileName = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else
                StarRec_PAL_strncpy(m->fileName, value, len);
        }
        if (ret == 0) {
            if (Config_GetInt(cfg, m->info->component, key_busyTimeout, 0, 0, 0x7fffffff, 60000, &m->busyTimeout)
                != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_busyTimeout);
            }
        }
        if (ret == 0) {
            if (Config_GetInt(cfg, m->info->component, key_initCompress, 0, 0, 1, 1, &m->initCompress) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initCompress);
            }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_traceFilename, str_empty2, &value, &len)
                != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_getFilename);
            } else if (len != 0) {
                if ((m->traceFile = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc);
                } else {
                    StarRec_PAL_strncpy(m->traceFile, value, len);
                    m->trace = 1;
                }
            } else
                m->trace = 0;
        }
        if (ret == 0) {
            if (Config_GetInt(cfg, m->info->component, key_initSync, 0, 0, 1, 1, &m->initSync) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initSync);
            }
        }
    }
    return ret;
}

int ObjectAccess_Init(struct ObjectAccess **pp, void *owner, void *cfg, struct ObjectAccessInfo *info)
{
    int ret = 0;
    struct ObjectAccess *m;
    char version[128];

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else {
        CDispatcher_SendInfo2Router(owner, msg_revision);
        version[0] = str_empty[0];
        memset(version + 1, 0, sizeof(version) - 1);
        StarRec_PAL_sprintf(version, fmt_dbVersion, 4, 0, 0);
        CDispatcher_SendInfo2Router(owner, version);
        if ((m = internStarRec_PAL_malloc(sizeof(struct ObjectAccess))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_malloc);
        } else {
            StarRec_PAL_memset(m, 0, sizeof(struct ObjectAccess));
            m->queueSize = 4;
            m->f44 = 1;
            m->info = info;
            m->owner = owner;
            if (info->service == 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_service);
            } else if (info->component == 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_component);
            } else if (sObjectAccess_GetConfigParams(m, cfg) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_getConfig);
            } else if (GCFStrArray_Init(&m->strArray) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_strArray);
            } else if (DataAccess_AllocBuf(4) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_mgrInit);
            } else if (ObjectAccessCore_Create(&m->core) != 1) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_coreInit);
            } else if (ObjectAccessCore_SetCallback(m->core, DataAccess_Trace, m) != 1) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_setLogInfo);
            } else if (DataAccess_AddBuf(m->name, m->core) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_mgrAdd);
            } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->queueSize, str_msgMgrThread, 1) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
            } else if (dsdk_NewList(&m->container) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_container);
            } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_mutexInit);
            } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_eventMgr);
            } else {
                if (m->initSync != 0 && ObjectAccess_Open(m) != 1)
                    ret = 1;
                if (ret == 0)
                    ret = ObjectAccess_RegisterCallbacks(m);
            }
            *pp = m;
            if (ret != 0)
                ObjectAccess_DeInit(pp);
        }
    }
    return ret;
}
