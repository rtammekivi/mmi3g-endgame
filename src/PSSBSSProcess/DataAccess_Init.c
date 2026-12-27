/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccessInfo {
    const char *service;
    const char *component;
};

struct DataAccess {
    void *owner;
    struct DataAccessInfo *info;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    void *thread;
    void *processSema;
    int wakeup;
    int quit;
    int f2c;
    int f30;
    int f34;
    int f38;
    void *mutex3c;
    void *mutex40;
    void *respMgr;
    void *codecMgr;
    int f4c;
    int f50;
    int f54;
    int f58;
    int parserMode;
    int entryType;
    unsigned char filter[41];
    char pad8d[3];
    void *sysCallMgr;
    void *uniConv;
    char *name;
    void *gcfMsgMgr;
    void *eventMgr;
    int fa4;
    int fa8;
    int fac;
    int fb0;
    int fb4;
    int fb8;
    int fbc;
    int fc0;
    int fc4;
    int fc8;
    int fcc;
    int fd0;
    int fd4;
    int fd8;
    int fdc;
    int fe0;
    int fe4;
    int fe8;
    int fec;
    int ff0;
    int ff4;
    int ff8;
    int ffc;
    int f100;
    int f104;
    int f108;
    int f10c;
    int f110;
    int f114;
    int f118;
    int f11c;
    int f120;
    int f124;
    int f128;
    int f12c;
    int f130;
    int f134;
    int f138;
    int f13c;
    int f140;
    int f144;
    int f148;
    int f14c;
    int f150;
    int f154;
    int f158;
    int f15c;
    int secProcCycleTime;
    int f164;
    int f168;
    int f16c;
    int f170;
    int f174;
    int f178;
    int f17c;
    int f180;
    int f184;
    int f188;
    int f18c[10];
    void *pdiParser;
    int f1b8;
    char f1bc[0xbc];
    int f278;
    enum { DA_ENC_NONE, ENC_B, ENC_C } f27c;
    char f280[28];
    char f29c[24];
    void *buf2b4;
    int f2b8;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned long *len) __asm__("FUN_08048000");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned long *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned long *len) __asm__("FUN_08048070");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int EntryType_fromStr(const char *s, int *out) __asm__("FUN_08062820");
int VCardProperty_fromStr(const char *s, int *out) __asm__("FUN_080627e8");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int ResponseMgr_Init(void **pp) __asm__("FUN_0813ed8c");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int StarRecUniConv_Init(void **conv, const char *name, int a, int b, int c) __asm__("FUN_08047740");
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int sDataAccess_ProtocolInit(struct DataAccess *self) __asm__("FUN_08062954");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int sDataAccess_RegisterCallbacks(struct DataAccess *m) __asm__("FUN_080644cc");
int StarRec_PAL_ThreadCreate(void *thread, int (*func)(void *), void *arg) __asm__("FUN_08048984");
int sDataAccess_ProcessThread(void *arg) __asm__("FUN_0806253c");
int DataAccess_DeInit(struct DataAccess **pp) __asm__("FUN_08061a5c");

extern const void *dataAccess_codecs[] __asm__("d_0839ee78");

extern const char msg_config[] __asm__("s_08262cc0");
extern const char key_name[] __asm__("s_08262d00");
extern const char msg_name[] __asm__("s_08262d08");
extern const char msg_calloc[] __asm__("s_08262d58");
extern const char msg_strcpy[] __asm__("s_08262d9c");
extern const char key_listSize[] __asm__("s_08262de8");
extern const char msg_listSize[] __asm__("s_08262df8");
extern const char key_cycleTime[] __asm__("s_08262e4c");
extern const char msg_cycleTime[] __asm__("s_08262e60");
extern const char key_parserBehavior[] __asm__("s_08262ebc");
extern const char str_deviceDataEntry[] __asm__("s_08262ecc");
extern const char msg_parserBehavior[] __asm__("s_08262ee0");
extern const char msg_parserBehaviorId[] __asm__("s_08262f38");
extern const char key_parserMode[] __asm__("s_08262f8c");
extern const char msg_parserMode[] __asm__("s_08262f98");
extern const char str_empty[] __asm__("s_08262fec");
extern const char key_propertyFilter[] __asm__("s_0826302c");
extern const char msg_propertyFilter[] __asm__("s_0826303c");
extern const char msg_propertyFilterElem[] __asm__("s_08263090");
extern const char msg_propertyFilterEmpty[] __asm__("s_082630e8");
extern const char msg_checkDef[] __asm__("s_08263130");
extern const char msg_mutex[] __asm__("s_0826316c");
extern const char msg_sysCallMgr[] __asm__("s_082631a8");
extern const char msg_eventMgr[] __asm__("s_082631e0");
extern const char msg_respMgr[] __asm__("s_08263214");
extern const char msg_codec[] __asm__("s_0826324c");
extern const char str_iso[] __asm__("s_0826328c");
extern const char msg_uniConv[] __asm__("s_08263298");
extern const char msg_sema[] __asm__("s_082632d4");
extern const char msg_protocol[] __asm__("s_08263310");
extern const char str_processThread[] __asm__("s_08263350");
extern const char msg_threadInit[] __asm__("s_0826336c");
extern const char str_msgMgrThread[] __asm__("s_082633ac");
extern const char msg_gcfMsgMgr[] __asm__("s_082633c8");
extern const char msg_regCb[] __asm__("s_08263404");
extern const char msg_threadCreate[] __asm__("s_08263448");

int DataAccess_Init(struct DataAccess **pp, void *owner, void *cfg, struct DataAccessInfo *info) __asm__("FUN_08061e24");

static __inline__ int sDataAccess_CheckDefValues(struct DataAccess *const m, void *const cfg)
{
    int err = 0;
    char buf[64];
    const char *value;
    unsigned long len;
    int val;
    const char *str;
    unsigned long slen;
    int type;
    unsigned long count;
    int id;
    unsigned char *filter;
    unsigned int i;

    val = 0;
    value = 0;
    len = 0;
    str = 0;
    slen = 0;
    if (m == 0 || m->owner == 0)
        err = 1;
    else if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_config);
    }
    if (err != 1) {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_name, m->info->component, &value, &len) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_name);
        } else if ((m->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_calloc);
        } else if (StarRec_PAL_strcpy(m->name, value) == 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_strcpy);
        }
    }
    if (err != 1) {
        if (Config_GetInt(cfg, m->info->component, key_listSize, 0, 1, 1000, 30, &val) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_listSize);
        }
    }
    if (err != 1) {
        if (Config_GetInt(cfg, m->info->component, key_cycleTime, 0, 10, 100, 20, &m->secProcCycleTime) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_cycleTime);
        }
    }
    if (err != 1) {
        type = 1;
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_parserBehavior, str_deviceDataEntry, &str, &slen) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_parserBehavior);
        } else if (EntryType_fromStr(str, &type) == 1) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_parserBehaviorId);
        } else {
            m->entryType = type;
            str = 0;
            slen = 0;
        }
    }
    if (err != 1) {
        if (Config_GetInt(cfg, m->info->component, key_parserMode, 0, 0, 1, 1, &m->parserMode) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_parserMode);
        } else {
            str = 0;
            slen = 0;
        }
    }
    if (err != 1) {
        count = 0;
        buf[0] = str_empty[0];
        memset(buf + 1, 0, 63);
        i = 0;
        id = 0;
        filter = m->filter;
        StarRec_PAL_memset(filter, 0, sizeof(m->filter));
        switch (ConfigMgr_GetArrayCount(cfg, m->info->component, key_propertyFilter, &count)) {
        case 9:
            StarRec_PAL_memset(filter, 1, sizeof(m->filter));
            break;
        default:
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_propertyFilter);
            break;
        case 0:
            for (; (err != 1) & (count > i); i++) {
                if (ConfigMgr_GetValueStringElem(cfg, m->info->component, key_propertyFilter, i, &str, &slen) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_propertyFilterElem);
                } else if (slen == 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_propertyFilterEmpty);
                } else {
                    StarRec_PAL_memset(buf, 0, sizeof(buf));
                    StarRec_PAL_strncpy(buf, str, slen);
                    if (VCardProperty_fromStr(buf, &id) != 1)
                        filter[id] = 1;
                }
            }
            filter[0] = 1;
            filter[1] = 1;
            filter[38] = 1;
            filter[39] = 1;
            filter[40] = 1;
            break;
        }
        str = 0;
        slen = 0;
    }
    return err;
}

int DataAccess_Init(struct DataAccess **pp, void *owner, void *cfg, struct DataAccessInfo *info)
{
    int ret = 0;
    struct DataAccess *m = 0;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_calloc(1, sizeof(struct DataAccess))) == 0)
        ret = 1;
    else {
        m->owner = owner;
        m->info = info;
        m->f8 = 0;
        m->f10 = 0;
        m->fc = 0;
        m->thread = 0;
        m->processSema = 0;
        m->wakeup = 0;
        m->quit = 0;
        m->f2c = 0;
        m->f30 = 0;
        m->f34 = 0;
        m->f38 = 0;
        m->respMgr = 0;
        m->codecMgr = 0;
        m->sysCallMgr = 0;
        m->eventMgr = 0;
        m->f4c = 0;
        m->f50 = 0;
        m->f54 = 0;
        m->f58 = 0;
        m->uniConv = 0;
        m->name = 0;
        m->gcfMsgMgr = 0;
        m->f14 = 0;
        m->f18 = 0;
        m->fa4 = 0;
        m->fa8 = 0;
        m->fac = 0;
        m->fb0 = 0;
        m->fb4 = 0;
        m->fb8 = 0;
        m->fbc = 3;
        m->fc0 = 7;
        m->fc4 = 9;
        m->fcc = 0;
        m->fc8 = 10;
        m->fd0 = 0;
        m->fdc = -1;
        m->fd4 = 0;
        m->fd8 = 0;
        m->fe0 = 0;
        m->fe4 = 0;
        m->fe8 = 0;
        m->fec = 0;
        m->ff0 = 0;
        m->ff4 = 0;
        m->ff8 = 0;
        m->ffc = 0;
        m->f100 = 0;
        m->f104 = 0;
        m->f108 = 0;
        m->f10c = 0;
        m->f114 = 0;
        m->f118 = 0;
        m->f11c = 0;
        m->f120 = 0;
        m->f124 = 0;
        m->f128 = 0;
        m->f12c = 0;
        m->f130 = 0;
        m->f134 = 0;
        m->f138 = 0;
        m->f13c = 0;
        m->f140 = 0;
        m->f148 = 0;
        m->f14c = 0;
        m->secProcCycleTime = 20;
        m->f150 = 0;
        m->f154 = 0;
        m->f158 = 0;
        m->f15c = 0;
        StarRec_PAL_memset(m->f18c, 0, sizeof(m->f18c));
        m->pdiParser = 0;
        StarRec_PAL_memset(&m->f1b8, 0, sizeof(m->f1b8));
        StarRec_PAL_memset(m->f1bc, 0, sizeof(m->f1bc));
        m->f278 = 3;
        m->f27c = 2;
        StarRec_PAL_memset(m->f280, 0, sizeof(m->f280));
        StarRec_PAL_memset(m->f29c, 0, sizeof(m->f29c));
        m->buf2b4 = 0;
        if (sDataAccess_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_checkDef);
        } else if (StarRec_PAL_MutexInit(&m->mutex3c) != 0 || StarRec_PAL_MutexInit(&m->mutex40) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mutex);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sysCallMgr);
        } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_eventMgr);
        } else if (ResponseMgr_Init(&m->respMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_respMgr);
        } else if (StarRec_StrCodecMgrInit(&m->codecMgr, dataAccess_codecs) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_codec);
        } else if (StarRecUniConv_Init(&m->uniConv, str_iso, 0, 0, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_uniConv);
        } else if (StarRec_PAL_SemaInit(&m->processSema, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sema);
        } else {
            if (sDataAccess_ProtocolInit(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_protocol);
            }
            if (StarRec_PAL_ThreadInit(&m->thread, str_processThread, 1) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_threadInit);
            } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 16, str_msgMgrThread, 1) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
            } else if (sDataAccess_RegisterCallbacks(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_regCb);
            } else if (StarRec_PAL_ThreadCreate(m->thread, sDataAccess_ProcessThread, m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_threadCreate);
            } else {
                m->wakeup = 0;
                m->quit = 0;
                *pp = m;
            }
        }
        if (ret != 0)
            DataAccess_DeInit(&m);
    }
    return ret;
}
