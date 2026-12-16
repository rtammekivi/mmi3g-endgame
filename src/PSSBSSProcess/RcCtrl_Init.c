/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct RcInfo {
    const char *service;
    const char *component;
};

struct RcBits3 {
    unsigned int a : 1;
    unsigned int b : 1;
    unsigned int c : 1;
};

struct RcBits1 {
    unsigned int a : 1;
};

struct RcEntry {
    char name[0x40];
    int disp;
    char vendor[0x20];
    char model[0x20];
    int f84;
    int f88;
    struct RcBits3 f8c;
    struct RcBits3 f90;
    struct RcBits3 f94;
    struct RcBits3 f98;
    struct RcBits1 f9c;
    int fa0;
    int fa4;
    int fa8;
    int fac;
    int fb0;
    char padb4[0xf0 - 0xb4];
};

struct RcCtrl {
    void *owner;
    struct RcInfo *info;
    int f8;
    void *mutex;
    unsigned int count;
    struct RcEntry *rcs;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    int timeslice;
    int initCallId;
    char *sendDest;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned int *len) __asm__("FUN_08048070");
int Config_GetInt(void *cfg, const char *sec, const char *key, int flags, int min, int max, int def, void *out) __asm__("FUN_080484d0");
int EventMgr_Init(void **mgr, void *owner) __asm__("FUN_0804759c");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int RcCtrl_CreateRcSysCallNames(struct RcCtrl *m) __asm__("FUN_081038b8");
int RcCtrl_DeInit(struct RcCtrl **pp) __asm__("FUN_08101e80");
int RcCtrl_RegisterCallbacks(struct RcCtrl *m) __asm__("FUN_08102cac");
int RcCtrl_SwdlInit(struct RcEntry *rc) __asm__("FUN_081048d8");
int RcDispos_FromString(const char *s, int *out) __asm__("FUN_08102bb0");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int sprintf(char *s, const char *fmt, ...) __asm__("FUN_08049298");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_append(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc65c");

extern const char fmt_version[] __asm__("s_082effdc");
extern const char str_date[] __asm__("s_082effd0");
extern const char msg_malloc[] __asm__("s_082f0014");
extern const char msg_noCfg[] __asm__("s_082f0080");
extern const char key_timeslice[] __asm__("s_082f00bc");
extern const char msg_timeslice[] __asm__("s_082f00d4");
extern const char key_initCallId[] __asm__("s_082f0130");
extern const char msg_initCallId[] __asm__("s_082f0148");
extern const char key_sendDest[] __asm__("s_082f01a4");
extern const char def_sendDest[] __asm__("s_082f01b8");
extern const char msg_getSendDest[] __asm__("s_082f01c8");
extern const char msg_sendDestLen[] __asm__("s_082f021c");
extern const char msg_sendDestCalloc[] __asm__("s_082f027c");
extern const char key_svcList[] __asm__("s_082f02c4");
extern const char msg_noList[] __asm__("s_082f02d4");
extern const char msg_getCount[] __asm__("s_082f0324");
extern const char msg_getElem[] __asm__("s_082f0374");
extern const char msg_elemEmpty[] __asm__("s_082f03c4");
extern const char msg_noRc[] __asm__("s_082f041c");
extern const char msg_rcsCalloc[] __asm__("s_082f0460");
extern const char msg_nameLong[] __asm__("s_082f0498");
extern const char msg_initRc[] __asm__("s_082f04e4");
extern const char key_name[] __asm__("s_082f051c");
extern const char msg_getName[] __asm__("s_082f0524");
extern const char key_disp[] __asm__("s_082f0568");
extern const char def_disp[] __asm__("s_082f0574");
extern const char msg_getDisp[] __asm__("s_082f0588");
extern const char msg_dispType[] __asm__("s_082f05cc");
extern const char key_vendor[] __asm__("s_082f0614");
extern const char str_empty[] __asm__("s_082f0624");
extern const char msg_getVendor[] __asm__("s_082f0628");
extern const char msg_vendorLong[] __asm__("s_082f0674");
extern const char key_model[] __asm__("s_082f06c0");
extern const char msg_getModel[] __asm__("s_082f06cc");
extern const char msg_modelLong[] __asm__("s_082f0718");
extern const char key_version[] __asm__("s_082f0764");
extern const char msg_getVersion[] __asm__("s_082f0774");
extern const char msg_unique[] __asm__("s_082f07c4");
extern const char msg_dsInit[] __asm__("s_082f0808");
extern const char str_header[] __asm__("s_082f083c");
extern const char msg_dsAppend1[] __asm__("s_082f0874");
extern const char fmt_item[] __asm__("s_082f08ac");
extern const char msg_dsAppend2[] __asm__("s_082f08b4");
extern const char msg_dsDeInit[] __asm__("s_082f08ec");
extern const char msg_checkDef[] __asm__("s_082f0924");
extern const char str_thread[] __asm__("s_082f0954");
extern const char msg_gcfMsgMgr[] __asm__("s_082f0960");
extern const char msg_mutex[] __asm__("s_082f0988");
extern const char msg_sysCallNames[] __asm__("s_082f09b8");
extern const char msg_regCb[] __asm__("s_082f09f0");
extern const char msg_sysCallMgr[] __asm__("s_082f0a24");
extern const char msg_eventMgr[] __asm__("s_082f0a50");

int RcCtrl_Init(struct RcCtrl **pp, void *owner, void *cfg, struct RcInfo *info) __asm__("FUN_08102038");

static __inline__ int sRcCtrl_InitRc(struct RcEntry *rc)
{
    int ret = 0;

    if (rc == 0) {
        ret = 1;
    } else {
        StarRec_PAL_memset(rc->name, 0, 0x40);
        rc->disp = 0;
        StarRec_PAL_memset(rc->vendor, 0, 0x20);
        StarRec_PAL_memset(rc->model, 0, 0x20);
        rc->fa4 = -1;
        rc->f9c.a = 0;
        rc->fa0 = -1;
        rc->f84 = 0;
        rc->f88 = 0;
        rc->f8c.b = 0;
        rc->f8c.a = 0;
        rc->f8c.c = 0;
        rc->fa8 = 0;
        rc->fac = 0;
        rc->fb0 = 0;
        rc->f90.b = 0;
        rc->f90.a = 0;
        rc->f90.c = 0;
        rc->f94.b = 0;
        rc->f94.a = 0;
        rc->f94.c = 0;
        rc->f98.b = 0;
        rc->f98.a = 0;
        rc->f98.c = 0;
        RcCtrl_SwdlInit(rc);
    }
    return ret;
}

static __inline__ int sRcCtrl_CheckDefValues(struct RcCtrl *m, void *cfg)
{
    int err = 0;
    int tmp;
    const char *value = 0;
    char key[64] = "";
    unsigned int len;
    unsigned int count;
    unsigned int i;
    unsigned int nrc;
    unsigned int j;
    dynstring_t *ds;
    int r;

    nrc = 0;
    count = 0;
    len = 0;
    tmp = 0;
    ds = 0;
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCfg);
    } else if (err == 0) {
        if (Config_GetInt(cfg, m->info->component, key_timeslice, 0, 50, 5000, 1000, &tmp) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_timeslice);
        } else
            m->timeslice = tmp;
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_initCallId, 0, 1, 0x7fffffff, 500, &m->initCallId) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_initCallId);
            }
            if (err == 0) {
                if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_sendDest, def_sendDest, &value, &len) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_getSendDest);
                } else if (len == 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_sendDestLen);
                } else if ((m->sendDest = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_sendDestCalloc);
                } else {
                    StarRec_PAL_memset(m->sendDest, 0, len + 1);
                    StarRec_PAL_strncpy(m->sendDest, value, len);
                }
                if (err == 0) {
                    r = ConfigMgr_GetArrayCount(cfg, m->info->service, key_svcList, &count);
                    if (r != 0) {
                        if (r == 9)
                            CDispatcher_SendInfo2Router(m->owner, msg_noList);
                        else {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getCount);
                        }
                    }
                    for (i = 0; i < count; i++) {
                        if (ConfigMgr_GetValueStringElem(cfg, m->info->service, key_svcList, i, &value, &len) != 0) {
                            err = 1;
                            nrc = 0;
                            i = count;
                            CDispatcher_SendError2Router(m->owner, msg_getElem);
                        } else if (len == 0) {
                            err = 1;
                            nrc = 0;
                            i = count;
                            CDispatcher_SendError2Router(m->owner, msg_elemEmpty);
                        } else if (StarRec_PAL_strncmp(m->info->component, value, len) != 0)
                            nrc++;
                    }
                    if (nrc == 0)
                        CDispatcher_SendInfo2Router(m->owner, msg_noRc);
                    else if ((m->rcs = internStarRec_PAL_calloc(nrc, sizeof(struct RcEntry))) == 0) {
                        err = 1;
                        CDispatcher_SendError2Router(m->owner, msg_rcsCalloc);
                    } else {
                        StarRec_PAL_memset(m->rcs, 0, nrc * sizeof(struct RcEntry));
                        m->count = nrc;
                        j = 0;
                        for (i = 0; i < count; i++) {
                            if (ConfigMgr_GetValueStringElem(cfg, m->info->service, key_svcList, i, &value, &len) != 0) {
                                err = 1;
                                i = count;
                                CDispatcher_SendError2Router(m->owner, msg_getElem);
                            } else if (StarRec_PAL_strncmp(m->info->component, value, len) != 0) {
                                if (len > 0x3f) {
                                    err = 1;
                                    i = count;
                                    CDispatcher_SendError2Router(m->owner, msg_nameLong);
                                } else {
                                    StarRec_PAL_memset(key, 0, 0x40);
                                    StarRec_PAL_strncpy(key, value, len);
                                    if (sRcCtrl_InitRc(&m->rcs[j]) != 0) {
                                        err = 1;
                                        i = count;
                                        CDispatcher_SendError2Router(m->owner, msg_initRc);
                                    } else if (ConfigMgr_GetValueStringDef(cfg, key, key_name, key, &value, &len) != 0) {
                                        err = 1;
                                        i = count;
                                        CDispatcher_SendError2Router(m->owner, msg_getName);
                                    } else
                                        StarRec_PAL_strncpy(m->rcs[j].name, value, len);
                                    if (err == 0) {
                                        if (ConfigMgr_GetValueStringDef(cfg, key, key_disp, def_disp, &value, &len) != 0) {
                                            err = 1;
                                            i = count;
                                            CDispatcher_SendError2Router(m->owner, msg_getDisp);
                                        } else if (RcDispos_FromString(value, &m->rcs[j].disp) != 0) {
                                            err = 1;
                                            i = count;
                                            CDispatcher_SendError2Router(m->owner, msg_dispType);
                                        }
                                        if (err == 0) {
                                            if (ConfigMgr_GetValueStringDef(cfg, key, key_vendor, str_empty, &value, &len) != 0) {
                                                err = 1;
                                                i = count;
                                                CDispatcher_SendError2Router(m->owner, msg_getVendor);
                                            } else if (len > 0x1f) {
                                                err = 1;
                                                i = count;
                                                CDispatcher_SendError2Router(m->owner, msg_vendorLong);
                                            } else
                                                StarRec_PAL_strncpy(m->rcs[j].vendor, value, len);
                                            if (err == 0) {
                                                if (ConfigMgr_GetValueStringDef(cfg, key, key_model, str_empty, &value, &len) != 0) {
                                                    err = 1;
                                                    i = count;
                                                    CDispatcher_SendError2Router(m->owner, msg_getModel);
                                                } else if (len > 0x1f) {
                                                    err = 1;
                                                    i = count;
                                                    CDispatcher_SendError2Router(m->owner, msg_modelLong);
                                                } else
                                                    StarRec_PAL_strncpy(m->rcs[j].model, value, len);
                                                if (err == 0 &&
                                                    Config_GetInt(cfg, key, key_version, 0, 0, 0x7fffffff, 0, &m->rcs[j].f84) != 0) {
                                                    err = 1;
                                                    i = count;
                                                    CDispatcher_SendError2Router(m->owner, msg_getVersion);
                                                }
                                            }
                                        }
                                    }
                                    j++;
                                }
                            }
                        }
                        for (i = 0; i < nrc; i++) {
                            for (j = i + 1; j < nrc; j++) {
                                if (StarRec_PAL_strcmp(m->rcs[j].name, m->rcs[i].name) == 0) {
                                    err = 1;
                                    i = nrc;
                                    j = nrc;
                                    CDispatcher_SendError2Router(m->owner, msg_unique);
                                }
                            }
                        }
                        if (dynstring_init(&ds) != 0)
                            CDispatcher_SendError2Router(m->owner, msg_dsInit);
                        else {
                            if (dynstring_append(ds, str_header) != 0)
                                CDispatcher_SendError2Router(m->owner, msg_dsAppend1);
                            else {
                                for (i = 0; i < nrc; i++) {
                                    if (dynstring_append(ds, fmt_item, m->rcs[i].name) != 0) {
                                        i = nrc;
                                        CDispatcher_SendError2Router(m->owner, msg_dsAppend2);
                                    }
                                }
                                CDispatcher_SendInfo2Router(m->owner, ds->buf);
                            }
                            if (dynstring_deInit(&ds) != 0)
                                CDispatcher_SendError2Router(m->owner, msg_dsDeInit);
                        }
                    }
                }
            }
        }
    }
    return err;
}

int RcCtrl_Init(struct RcCtrl **pp, void *owner, void *cfg, struct RcInfo *info)
{
    int ret = 0;
    struct RcCtrl *m;
    char buf[200];

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else {
        sprintf(buf, fmt_version, 26, str_date);
        CDispatcher_SendInfo2Router(owner, buf);
        m = internStarRec_PAL_malloc(sizeof(struct RcCtrl));
        if (m == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_malloc);
        } else {
            StarRec_PAL_memset(m, 0, sizeof(struct RcCtrl));
            m->info = info;
            m->owner = owner;
            m->timeslice = 5000;
            m->sysCallMgr = 0;
            m->rcs = 0;
            m->count = 0;
            m->initCallId = 0;
            m->mutex = 0;
            m->f8 = 0;
            if (sRcCtrl_CheckDefValues(m, cfg) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_checkDef);
            } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 10, str_thread, 3) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
            } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_mutex);
            } else if (RcCtrl_CreateRcSysCallNames(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_sysCallNames);
            } else if (RcCtrl_RegisterCallbacks(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_regCb);
            } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, m->timeslice, m->initCallId) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_sysCallMgr);
            } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_eventMgr);
            } else
                *pp = m;
            if (ret != 0)
                RcCtrl_DeInit(pp);
        }
    }
    return ret;
}
