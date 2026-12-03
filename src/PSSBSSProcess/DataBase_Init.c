/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DB_plugin {
    int id;
    int (*fpInitFunc)(void *params);
    int (*fpDeInitFunc)(void);
    int f0c;
};

struct DataBaseInfo {
    const char *service;
    const char *component;
    struct DB_plugin *plugins;
};

struct DataBase {
    int persistent;
    char *filename;
    void *owner;
    struct DataBaseInfo *info;
    void *gcfMsgMgr;
    int opened;
    int prio;
};

struct DataBasePrio {
    int val;
    const char *name;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_remove(const char *path) __asm__("FUN_08048888");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned long *len) __asm__("FUN_08048000");
int ConfigMgr_GetValueString(void *cfg, const char *section, const char *key, const char **value,
                             unsigned long *len) __asm__("FUN_08048054");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, long *out)
    __asm__("FUN_080484d0");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int DataBase_RegisterCallbacks(struct DataBase *db) __asm__("FUN_080a58f0");
int DataBase_Open(void *args) __asm__("FUN_080a6284");
int DataBase_Exec(int cmd, void *in, void *out) __asm__("FUN_080a63d8");
int sDataBase_CloseDB(struct DataBase *db) __asm__("FUN_080a5228");
int DataBase_DeInit(struct DataBase **pdb) __asm__("FUN_080a527c");

extern const char msg_revision[] __asm__("s_082c41c4");
extern const char msg_malloc[] __asm__("s_082c4200");
extern const char msg_noConfig[] __asm__("s_082c4230");
extern const char key_persistent[] __asm__("s_082c426c");
extern const char msg_persistent[] __asm__("s_082c4278");
extern const char key_filename[] __asm__("s_082c42cc");
extern const char str_defFilename[] __asm__("s_082c42d8");
extern const char msg_filename[] __asm__("s_082c42e8");
extern const char msg_calloc[] __asm__("s_082c4334");
extern const char sec_dss[] __asm__("s_082c436c");
extern const char key_dlPrio[] __asm__("s_082c4370");
extern const struct DataBasePrio prioTab[7] __asm__("d_082c47be+2");
extern const char msg_checkDef[] __asm__("s_082c4384");
extern const char str_msgMgrThread[] __asm__("s_082c43c8");
extern const char msg_gcfMsgMgr[] __asm__("s_082c43dc");
extern const char msg_strArray[] __asm__("s_082c4414");
extern const char msg_regCb[] __asm__("s_082c4440");
extern const char msg_initParams[] __asm__("s_082c4478");
extern const char msg_results[] __asm__("s_082c44b8");
extern const char msg_addInt[] __asm__("s_082c44f4");
extern const char msg_add[] __asm__("s_082c452c");
extern const char msg_baseInit[] __asm__("s_082c455c");
extern const char msg_removeAll[] __asm__("s_082c4588");
extern const char msg_vacuum[] __asm__("s_082c45bc");
extern const char msg_openDB[] __asm__("s_082c45f4");
extern const char msg_notOpened[] __asm__("s_082c4630");
extern const char str_empty[] __asm__("d_082c465f+1");
extern const char fmt_pluginInit[] __asm__("s_082c46e0");
extern const char msg_closeDB[] __asm__("s_082c4720");
extern const char msg_delete[] __asm__("s_082c475c");
extern const char msg_deleteFaulty[] __asm__("s_082c4790");

int DataBase_Init(struct DataBase **pp, void *owner, void *cfg, struct DataBaseInfo *info) __asm__("FUN_080a5340");

static __inline__ int sDataBase_CheckDefValues(struct DataBase *m, void *cfg)
{
    int err = 0;
    long val;
    const char *value;
    unsigned long len;
    unsigned int i;

    val = 0;
    value = 0;
    len = 0;
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_noConfig);
    } else {
        if (Config_GetInt(cfg, m->info->component, key_persistent, 0, 0, !err, 0, &val) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_persistent);
        } else
            m->persistent = val;
        if (err == 0 && m->persistent != 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_filename, str_defFilename, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_filename);
            } else if ((m->filename = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else
                StarRec_PAL_strncpy(m->filename, value, len);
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

static __inline__ int sDataBase_OpenDB(struct DataBase *db)
{
    int fail = 0;
    void *initParams;
    void *results;

    initParams = 0;
    results = 0;
    if (db == 0)
        fail = 1;
    else if (GCFStrArray_Init(&initParams) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(db->owner, msg_initParams);
    } else if (GCFStrArray_Init(&results) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(db->owner, msg_results);
    } else if (GCFStrArray_AddByInteger(initParams, db->persistent) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(db->owner, msg_addInt);
    } else if (db->persistent == 1 && GCFStrArray_Add(initParams, db->filename) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(db->owner, msg_add);
    }
    if (fail == 0) {
        if (DataBase_Open(initParams) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(db->owner, msg_baseInit);
        } else {
            db->opened = 1;
            if (db->persistent == 1) {
                if (GCFStrArray_RemoveAll(initParams) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(db->owner, msg_removeAll);
                } else if (DataBase_Exec(0, initParams, results) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(db->owner, msg_vacuum);
                }
            }
        }
    }
    if (initParams != 0)
        GCFStrArray_DeInit(&initParams);
    if (results != 0)
        GCFStrArray_DeInit(&results);
    return fail;
}

int DataBase_Init(struct DataBase **pp, void *owner, void *cfg, struct DataBaseInfo *info)
{
    int ret = 0;
    unsigned int tries;
    void *strArray;
    struct DataBase *m;
    struct DB_plugin *p;
    char buf[128];

    strArray = 0;
    tries = 0;
    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        return 0;
    CDispatcher_SendInfo2Router(owner, msg_revision);
    if ((m = internStarRec_PAL_malloc(sizeof(struct DataBase))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct DataBase));
        m->prio = 3;
        m->info = info;
        m->owner = owner;
        if (sDataBase_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 10, str_msgMgrThread, m->prio) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
        } else if (GCFStrArray_Init(&strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (DataBase_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_regCb);
        } else
            while (tries < 2) {
                if (sDataBase_OpenDB(m) != 0) {
                    tries = 2;
                    ret = 1;
                    CDispatcher_SendError2Router(owner, msg_openDB);
                } else if (m->opened == 0) {
                    tries = 2;
                    CDispatcher_SendInfo2Router(owner, msg_notOpened);
                } else {
                    for (p = m->info->plugins; p != 0;)
                        if (p->fpInitFunc != 0) {
                            if (p->fpInitFunc(strArray) != 0) {
                                buf[0] = str_empty[0];
                                memset(buf + 1, 0, 127);
                                StarRec_PAL_sprintf(buf, fmt_pluginInit, p->id);
                                p = 0;
                                ret = 1;
                                CDispatcher_SendError2Router(owner, buf);
                            } else
                                p++;
                        } else
                            p = 0;
                    if (ret == 1) {
                        for (p = m->info->plugins; p != 0;)
                            if (p->fpInitFunc != 0) {
                                p->fpDeInitFunc();
                                p++;
                            } else
                                p = 0;
                        if (sDataBase_CloseDB(m) != 0) {
                            tries = 2;
                            ret = 1;
                            CDispatcher_SendError2Router(owner, msg_closeDB);
                        } else if (StarRec_PAL_remove(m->filename) != 0) {
                            tries = 2;
                            ret = 1;
                            CDispatcher_SendError2Router(owner, msg_delete);
                        } else {
                            CDispatcher_SendInfo2Router(owner, msg_deleteFaulty);
                            ret = 0;
                            tries++;
                        }
                    } else
                        tries = 2;
                }
            }
    }
    *pp = m;
    if (ret != 0)
        DataBase_DeInit(pp);
    if (strArray != 0)
        GCFStrArray_DeInit(&strArray);
    return 0;
}
