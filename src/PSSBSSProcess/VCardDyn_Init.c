/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDynInfo {
    const char *service;
    const char *component;
};

struct PdiParserInfo {
    char pad00[0x14];
    int (*getPropertyId)(const char *name, int *id);
};

struct VCardDyn {
    void *owner;
    struct VCardDynInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    void *strArray;
    void *oaMgr;
    void *msgQueue;
    struct PdiParserInfo *pdi;
    void *strCodecMgr;
    char pad28[0x54 - 0x28];
    int f54;
    char pad58[0x74 - 0x58];
    char *dataBase;
    int vCardLimit;
    char dataAccess[64];
    char name[64];
    int gcfQueueSize;
    int importStep;
    int exportStep;
    unsigned int flowContinue;
    unsigned int flowStop;
    int assignedSet;
    char assignedDevice[64];
    unsigned char filter[47];
    int ignoreDuplicates;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned long *len) __asm__("FUN_08048000");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned long *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned long *len) __asm__("FUN_08048070");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int sVCardDyn_ParserInit(struct VCardDyn *vc) __asm__("FUN_0809d4b4");
int sVCardDyn_ParserDeInit(struct VCardDyn *vc) __asm__("FUN_0809bb4c");
int DataAccess_GetBuf(const char *name, void **val) __asm__("FUN_0806b070");
int ObjectAccessMgr_RegisterOpenedCB(void *mgr, void (*fn)(void *), void *arg) __asm__("FUN_0807a2c0");
void VCardDyn_EvtObjectAccessOpenedCB(void *pUserData) __asm__("FUN_0809d450");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int VCardDyn_RegisterCallbacks(struct VCardDyn *m) __asm__("FUN_080a0afc");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int VCardDyn_DeInit(struct VCardDyn **pp) __asm__("FUN_0809adc4");

extern const void *vcardDyn_codecs[] __asm__("d_0839ee9c+8");


extern const char msg_malloc[] __asm__("s_082b3b30");
extern const char msg_service[] __asm__("s_082b3b6c");
extern const char msg_component[] __asm__("s_082b3b98");
extern const char msg_noConfig[] __asm__("s_082b3bd0");
extern const char key_name[] __asm__("s_082b3c10");
extern const char msg_getName[] __asm__("s_082b3c18");
extern const char msg_nameLong[] __asm__("s_082b3c60");
extern const char key_database[] __asm__("s_082b3ca8");
extern const char str_defOadb[] __asm__("s_082b3cb4");
extern const char msg_getDatabase[] __asm__("s_082b3cc0");
extern const char msg_calloc[] __asm__("s_082b3d1c");
extern const char key_dataAccess[] __asm__("s_082b3d64");
extern const char str_empty[] __asm__("s_082b3d70");
extern const char msg_getDataAccess[] __asm__("s_082b3d74");
extern const char msg_dataAccessLong[] __asm__("s_082b3dc4");
extern const char key_gcfQueue[] __asm__("s_082b3e1c");
extern const char msg_gcfQueue[] __asm__("s_082b3e2c");
extern const char key_vCardLimit[] __asm__("s_082b3e84");
extern const char msg_vCardLimit[] __asm__("s_082b3e90");
extern const char key_importStep[] __asm__("s_082b3ef0");
extern const char msg_importStep[] __asm__("s_082b3f04");
extern const char key_exportStep[] __asm__("s_082b3f6c");
extern const char msg_exportStep[] __asm__("s_082b3f80");
extern const char key_flowContinue[] __asm__("s_082b3fe8");
extern const char msg_flowContinue[] __asm__("s_082b4004");
extern const char key_flowStop[] __asm__("s_082b4078");
extern const char msg_flowStop[] __asm__("s_082b4090");
extern const char key_assignedDevice[] __asm__("s_082b4100");
extern const char msg_getAssignedDevice[] __asm__("s_082b4110");
extern const char str_empty2[] __asm__("s_082b4164");
extern const char key_propertyFilter[] __asm__("s_082b41a4");
extern const char msg_propertyFilter[] __asm__("s_082b41b4");
extern const char msg_parserInit[] __asm__("s_082b4204");
extern const char msg_propertyFilterElem[] __asm__("s_082b4240");
extern const char msg_propertyFilterEmpty[] __asm__("s_082b4294");
extern const char str_NAME[] __asm__("s_082b42ec");
extern const char msg_propertyId[] __asm__("s_082b42f4");
extern const char msg_parserDeInit[] __asm__("s_082b4334");
extern const char key_ignoreDuplicates[] __asm__("s_082b4374");
extern const char msg_ignoreDuplicates[] __asm__("s_082b4388");
extern const char msg_getConfig[] __asm__("s_082b43e8");
extern const char msg_dataAccessBuf[] __asm__("s_082b442c");
extern const char msg_oaCb[] __asm__("s_082b447c");
extern const char msg_msgQueue[] __asm__("s_082b44d0");
extern const char str_msgMgrThread[] __asm__("s_082b4508");
extern const char msg_gcfMsgMgr[] __asm__("s_082b4524");
extern const char msg_sysCallMgr[] __asm__("s_082b455c");
extern const char msg_eventMgr[] __asm__("s_082b4598");
extern const char msg_strArray[] __asm__("s_082b45d0");
extern const char msg_regCb[] __asm__("s_082b460c");
extern const char msg_codec[] __asm__("s_082b4650");

int VCardDyn_Init(struct VCardDyn **pp, void *owner, void *cfg, struct VCardDynInfo *info) __asm__("FUN_0809aefc");

static __inline__ int sVCardDyn_GetConfigParams(struct VCardDyn *const m, void *const cfg)
{
    int err = 0;
    char buf[64];
    unsigned long len;
    const char *value;
    int val;
    unsigned long count;
    int id;
    unsigned char *filter;
    unsigned int i;
    int r;

    {
        const char **pv = &value;
        len = 0;
        *pv = 0;
    }
    val = 0;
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
            } else if ((m->dataBase = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                StarRec_PAL_memset(m->dataBase, 0, 4);
                StarRec_PAL_strncpy(m->dataBase, value, len);
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_dataAccess, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getDataAccess);
            } else if (len > 63) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dataAccessLong);
            } else
                StarRec_PAL_strncpy(m->dataAccess, value, len);
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_gcfQueue, 0, 1, 0x1000, 0x400, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfQueue);
            } else
                m->gcfQueueSize = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_vCardLimit, 0, 1, 10000, 10000, &m->vCardLimit) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_vCardLimit);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_importStep, 0, 0, 0x7fffffff, 1, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_importStep);
            } else
                m->importStep = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_exportStep, 0, 0, 0x7fffffff, 1, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_exportStep);
            } else
                m->exportStep = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_flowContinue, 0, 0, 100, 80, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_flowContinue);
            } else
                m->flowContinue = (unsigned int)(val * m->gcfQueueSize) / 100;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_flowStop, 0, 0, 100, 90, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_flowStop);
            } else
                m->flowStop = (unsigned int)(val * m->gcfQueueSize) / 100;
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_assignedDevice, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getAssignedDevice);
            } else if (len > 63) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dataAccessLong);
            } else if (len != 0) {
                StarRec_PAL_strncpy(m->assignedDevice, value, len);
                m->assignedSet = 1;
            }
        }
        if (err == 0) {
            filter = m->filter;
            if (StarRec_PAL_strcmp(str_empty, m->dataAccess) != 0) {
                count = 0;
                buf[0] = str_empty2[0];
                memset(buf + 1, 0, 63);
                StarRec_PAL_memset(filter, 0, sizeof(m->filter));
                r = ConfigMgr_GetArrayCount(cfg, m->dataAccess, key_propertyFilter, &count);
                switch (r) {
                case 9:
                    StarRec_PAL_memset(filter, 1, sizeof(m->filter));
                    break;
                default:
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_propertyFilter);
                    break;
                case 0:
                    if (sVCardDyn_ParserInit(m) != 1) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_parserInit);
                    } else {
                        for (i = 0; (err != 1) & (count > i); i++) {
                            if (ConfigMgr_GetValueStringElem(cfg, m->dataAccess, key_propertyFilter, i, &value, &len) != 0) {
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_propertyFilterElem);
                            } else if (len == 0) {
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_propertyFilterEmpty);
                            } else {
                                StarRec_PAL_memset(buf, 0, sizeof(buf));
                                StarRec_PAL_strncpy(buf, value, len);
                                if (StarRec_PAL_strcmp(buf, str_NAME) == 0)
                                    filter[6] = 1;
                                else if (m->pdi->getPropertyId(buf, &id) != 0) {
                                    err = 1;
                                    CDispatcher_SendError2Router(m->owner, msg_propertyId);
                                } else
                                    filter[id] = 1;
                            }
                        }
                        filter[0] = 1;
                        filter[1] = 1;
                        filter[45] = 1;
                        filter[46] = 1;
                        if (sVCardDyn_ParserDeInit(m) != 1) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_parserDeInit);
                        }
                    }
                    break;
                }
                value = 0;
                len = 0;
            } else
                StarRec_PAL_memset(filter, 1, sizeof(m->filter));
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_ignoreDuplicates, 0, 0, 1, 0, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_ignoreDuplicates);
            } else
                m->ignoreDuplicates = val;
        }
    }
    return err;
}

int VCardDyn_Init(struct VCardDyn **pp, void *owner, void *cfg, struct VCardDynInfo *info)
{
    int ret = 0;
    struct VCardDyn *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct VCardDyn))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct VCardDyn));
        m->owner = owner;
        m->info = info;
        m->f54 = 0;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sVCardDyn_GetConfigParams(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_getConfig);
        } else if (DataAccess_GetBuf(m->dataBase, &m->oaMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_dataAccessBuf);
        } else if (ObjectAccessMgr_RegisterOpenedCB(m->oaMgr, VCardDyn_EvtObjectAccessOpenedCB, m) != 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_oaCb);
        } else if (MsgQueue_Init(&m->msgQueue, 16) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_msgQueue);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->gcfQueueSize, str_msgMgrThread, 3) != 0) {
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
        } else if (VCardDyn_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_regCb);
        } else if (StarRec_StrCodecMgrInit(&m->strCodecMgr, vcardDyn_codecs) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_codec);
        } else {
            m->pdi = 0;
            *pp = m;
        }
        if (ret != 0)
            VCardDyn_DeInit(pp);
    }
    return ret;
}
