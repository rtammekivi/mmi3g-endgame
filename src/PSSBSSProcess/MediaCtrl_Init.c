/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct MediaCtrlInfo {
    const char *service;
    const char *component;
};

struct MediaCtrlInst {
    int used;
    char name[0x40];
    int type;
    int dispos;
    unsigned long codecType;
    char codecFeature[0x40];
    char audioConf[0x40];
    unsigned long autoConnect;
    char padd4[0x154 - 0xd4];
    int a2dpState;
    int a2dpStreaming;
    int avrcpState;
    int f160;
    int f164;
    int f168;
    int f16c;
    int f170;
    char pad174[0x180 - 0x174];
    int a2dpSupported;
    int avrcpSupported;
    int f188;
    char addr[0x1a0 - 0x18c];
};

struct CDispatcher;
struct MediaCtrl {
    struct CDispatcher *owner;
    void *info;
    int closing;
    void *mutex;
    unsigned int count;
    struct MediaCtrlInst *inst;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    unsigned long timeslice;
    unsigned long initCallId;
    char *sendDest;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned long *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s, unsigned long *len) __asm__("FUN_08048070");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value, unsigned long *len) __asm__("FUN_08048000");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, unsigned long *out) __asm__("FUN_080484d0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_GetNumOfItems(void *a, unsigned long *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_append(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc65c");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int MCtrl_GetMediaTypeID(const char *s, int *out) __asm__("FUN_081fb908");
int MCtrl_GetMediaDispositionID(const char *s, int *out) __asm__("FUN_081fb978");
int MCtrl_RegisterCallbacks(struct MediaCtrl *m) __asm__("FUN_081fba90");
int MediaCtrl_DeInit(struct MediaCtrl **pp) __asm__("FUN_081faae4");
int MediaCtrl_Init(struct MediaCtrl **pp, void *owner, void *cfg, struct MediaCtrlInfo *info) __asm__("FUN_081fac3c");

extern const char str_revision[] __asm__("s_083870d0");
extern const char msg_malloc[] __asm__("s_08387114");
extern const char msg_configMgr[] __asm__("s_08387154");
extern const char msg_strArrayInit[] __asm__("s_08387190");
extern const char msg_dsInit[] __asm__("s_083871e0");
extern const char key_timeslice[] __asm__("s_08387220");
extern const char msg_timeslice[] __asm__("s_0838723c");
extern const char key_initCallId[] __asm__("s_0838729c");
extern const char msg_initCallId[] __asm__("s_083872b8");
extern const char key_sendDest[] __asm__("s_08387318");
extern const char str_bssSendData[] __asm__("s_0838732c");
extern const char msg_sendDest[] __asm__("s_0838733c");
extern const char msg_sendDestLen[] __asm__("s_08387390");
extern const char msg_calloc[] __asm__("s_083873f0");
extern const char msg_namesConfigMgr[] __asm__("s_083874b4");
extern const char msg_namesList[] __asm__("s_083874f0");
extern const char str_mediaService[] __asm__("s_08387530");
extern const char key_svcCompNameList[] __asm__("s_08387540");
extern const char fmt_notFound[] __asm__("s_08387550");
extern const char fmt_getCount[] __asm__("s_08387590");
extern const char fmt_getElem[] __asm__("s_083875e4");
extern const char fmt_nameLong[] __asm__("s_0838763c");
extern const char str_media[] __asm__("s_08387694");
extern const char msg_strArrayAdd[] __asm__("s_0838769c");
extern const char msg_numItems[] __asm__("s_083876e0");
extern const char msg_noPlayer[] __asm__("s_0838773c");
extern const char msg_strArrayGet[] __asm__("s_0838778c");
extern const char msg_propConfigMgr[] __asm__("s_083877dc");
extern const char msg_propInstData[] __asm__("s_0838781c");
extern const char msg_propInstName[] __asm__("s_08387858");
extern const char key_name[] __asm__("s_08387894");
extern const char msg_propName[] __asm__("s_0838789c");
extern const char msg_propNameLen[] __asm__("s_083878e4");
extern const char key_type[] __asm__("s_08387924");
extern const char str_btPlayer[] __asm__("s_0838792c");
extern const char msg_propType[] __asm__("s_08387944");
extern const char msg_propTypeId[] __asm__("s_0838798c");
extern const char msg_propTypeUnknown[] __asm__("s_083879d8");
extern const char key_dispos[] __asm__("s_08387a04");
extern const char str_disposDynamic[] __asm__("s_08387a10");
extern const char msg_propDispos[] __asm__("s_08387a28");
extern const char msg_propDisposId[] __asm__("s_08387a78");
extern const char key_codecType[] __asm__("s_08387acc");
extern const char msg_propCodecType[] __asm__("s_08387ad8");
extern const char key_autoConnect[] __asm__("s_08387b24");
extern const char msg_propAutoConnect[] __asm__("s_08387b3c");
extern const char key_codecFeature[] __asm__("s_08387b94");
extern const char str_codecFeature[] __asm__("s_08387ba4");
extern const char msg_propCodecFeature[] __asm__("s_08387bb0");
extern const char msg_propCodecFeatureLen[] __asm__("s_08387c00");
extern const char key_audioConfig[] __asm__("s_08387c4c");
extern const char str_audioConfigDefault[] __asm__("s_08387c58");
extern const char msg_propAudioConfig[] __asm__("s_08387c6c");
extern const char msg_propAudioConfigLen[] __asm__("s_08387cbc");
extern const char msg_props[] __asm__("s_08387d08");
extern const char str_instHeader[] __asm__("s_08387d54");
extern const char msg_dsAppend1[] __asm__("s_08387d8c");
extern const char fmt_inst[] __asm__("s_08387dc4");
extern const char msg_dsAppend2[] __asm__("s_08387dd4");
extern const char msg_checkDef[] __asm__("s_08387e0c");
extern const char str_msgMgrThread[] __asm__("s_08387e4c");
extern const char msg_gcfMsgMgr[] __asm__("s_08387e68");
extern const char msg_mutexInit[] __asm__("s_08387ea4");
extern const char msg_sysCallMgr[] __asm__("s_08387ee4");
extern const char msg_eventMgr[] __asm__("s_08387f20");
extern const char msg_regCb[] __asm__("s_08387f58");

static __inline__ int sMCtrl_IsNumber(const char *p, unsigned int len)
{
    int ok = 1;
    unsigned int i = 0;

    if (p == 0)
        ok = 0;
    else if (len == 0)
        ok = 0;
    else
        while ((i < len) & (ok == 1)) {
            ok = p[i] >= '0' && p[i] <= '9';
            i++;
        }
    return ok;
}

static __inline__ int sMCtrl_GetInstanceNames(struct MediaCtrl *const m, void *const cfg, void *list)
{
    int ret = 0;
    const char *value = 0;
    unsigned long count = 0;
    unsigned long len = 0;
    unsigned int i;
    unsigned int n;
    char buf[128] = "";
    char name[64] = "";

    if (m == 0)
        ret = 1;
    else if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_namesConfigMgr);
    } else if (list == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_namesList);
    } else {
        switch (ConfigMgr_GetArrayCount(cfg, str_mediaService, key_svcCompNameList, &count)) {
        case 0:
            break;
        case 9:
            StarRec_PAL_sprintf(buf, fmt_notFound, str_mediaService, key_svcCompNameList);
            CDispatcher_SendInfo2Router(m->owner, buf);
            break;
        default:
            ret = 1;
            StarRec_PAL_sprintf(buf, fmt_getCount, str_mediaService, key_svcCompNameList);
            CDispatcher_SendInfo2Router(m->owner, buf);
        }
        if (ret == 0) {
            for (i = 0; (i < count) & (ret == 0); i++) {
                if (ConfigMgr_GetValueStringElem(cfg, str_mediaService, key_svcCompNameList, i, &value, &len) != 0) {
                    ret = 1;
                    StarRec_PAL_sprintf(buf, fmt_getElem, str_mediaService, key_svcCompNameList);
                    CDispatcher_SendError2Router(m->owner, buf);
                } else if (len > 63) {
                    StarRec_PAL_sprintf(buf, fmt_nameLong, str_mediaService, key_svcCompNameList);
                    CDispatcher_SendError2Router(m->owner, buf);
                } else {
                    n = StarRec_PAL_strlen(str_media);
                    StarRec_PAL_memset(name, 0, sizeof(name));
                    StarRec_PAL_strncpy(name, value, len);
                    if (StarRec_PAL_strncmp(name, str_media, n) == 0
                        && sMCtrl_IsNumber(name + n, len - n) == 1
                        && GCFStrArray_Add(list, name) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_strArrayAdd);
                    }
                }
            }
        }
    }
    return ret;
}

static __inline__ int sMCtrl_GetMediaProperties(struct MediaCtrl *const m, void *const cfg, struct MediaCtrlInst *inst,
                                                const char *instName)
{
    int ret = 0;
    const char *value;
    unsigned long len;

    value = 0;
    len = 0;
    if (m == 0)
        ret = 1;
    else if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_propConfigMgr);
    } else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_propInstData);
    } else if (instName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_propInstName);
    } else {
        StarRec_PAL_memset(inst->name, 0, sizeof(inst->name));
        inst->type = 0;
        inst->dispos = 0;
        inst->a2dpSupported = 0;
        inst->avrcpSupported = 0;
        inst->f16c = -1;
        inst->f170 = -1;
        inst->f164 = -1;
        inst->f168 = -1;
        inst->f188 = 0;
        inst->f160 = 0;
        inst->a2dpState = 0;
        inst->a2dpStreaming = 0;
        inst->avrcpState = 0;
        inst->used = ret == 1;
        if (ConfigMgr_GetValueStringDef(cfg, instName, key_name, instName, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_propName);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_propNameLen);
        } else
            StarRec_PAL_strncpy(inst->name, value, len);
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_type, str_btPlayer, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propType);
            } else if (MCtrl_GetMediaTypeID(value, &inst->type) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propTypeId);
            } else
                switch (inst->type) {
                case 0:
                    inst->a2dpSupported = 0;
                    inst->avrcpSupported = 0;
                    break;
                case 1:
                    inst->a2dpSupported = 1;
                    inst->avrcpSupported = 1;
                    break;
                default:
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_propTypeUnknown);
                }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_dispos, str_disposDynamic, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propDispos);
            } else if (MCtrl_GetMediaDispositionID(value, &inst->dispos) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propDisposId);
            }
        }
        if (ret == 0) {
            if (Config_GetInt(cfg, instName, key_codecType, 0, 0, 0x100, 0, &inst->codecType) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propCodecType);
            }
        }
        if (ret == 0) {
            if (Config_GetInt(cfg, instName, key_autoConnect, 0, 0, 1, 1, &inst->autoConnect) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propAutoConnect);
            }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_codecFeature, str_codecFeature, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propCodecFeature);
            } else if (len > 63) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propCodecFeatureLen);
            } else
                StarRec_PAL_strncpy(inst->codecFeature, value, len);
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_audioConfig, str_audioConfigDefault, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propAudioConfig);
            } else if (len > 63) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propAudioConfigLen);
            } else
                StarRec_PAL_strncpy(inst->audioConf, value, len);
        }
    }
    return ret;
}

static __inline__ int sMCtrl_CheckDefValues(struct MediaCtrl *const m, void *const cfg)
{
    int err = 0;
    void *list;
    dynstring_t *ds;
    unsigned long val;
    const char *value;
    unsigned long len;
    unsigned long num;
    unsigned int i;
    unsigned int k;

    ds = 0;
    list = 0;
    value = 0;
    len = 0;
    val = 0;
    num = 0;
    k = 0;
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else if (GCFStrArray_Init(&list) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_strArrayInit);
    } else if (dynstring_init(&ds) != 0)
        CDispatcher_SendError2Router(m->owner, msg_dsInit);
    else {
        if (Config_GetInt(cfg, ((struct MediaCtrlInfo *)m->info)->component, key_timeslice, 0, 50, 5000, 1000, &val) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_timeslice);
        } else
            m->timeslice = val;
        if (err == 0) {
            if (Config_GetInt(cfg, ((struct MediaCtrlInfo *)m->info)->component, key_initCallId, 0, 1, 0x7fffffff, 500, &m->initCallId) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_initCallId);
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, ((struct MediaCtrlInfo *)m->info)->component, key_sendDest, str_bssSendData, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendDest);
            } else if (len == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendDestLen);
            } else if ((m->sendDest = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                StarRec_PAL_memset(m->sendDest, 0, len + 1);
                StarRec_PAL_strncpy(m->sendDest, value, len);
            }
        }
        if (err == 0)
            err = sMCtrl_GetInstanceNames(m, cfg, list);
        if (err == 0) {
            if (GCFStrArray_GetNumOfItems(list, &num) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_numItems);
            } else if (num == 0)
                CDispatcher_SendInfo2Router(m->owner, msg_noPlayer);
            else if ((m->inst = internStarRec_PAL_calloc(num, sizeof(struct MediaCtrlInst))) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                m->count = num;
                StarRec_PAL_memset(m->inst, 0, num * sizeof(struct MediaCtrlInst));
            }
        }
        if (err == 0) {
            for (i = 0; i < num; i++) {
                if (GCFStrArray_Get(list, i, (char **)&value) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_strArrayGet);
                } else if (sMCtrl_GetMediaProperties(m, cfg, &m->inst[k], value) == 1) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_props);
                } else
                    k++;
            }
        }
        if (dynstring_append(ds, str_instHeader) != 0)
            CDispatcher_SendError2Router(m->owner, msg_dsAppend1);
        else {
            for (i = 0; i < m->count; i++) {
                if (m->inst[i].used == 0 && dynstring_append(ds, fmt_inst, m->inst[i].name) != 0) {
                    i = num;
                    CDispatcher_SendError2Router(m->owner, msg_dsAppend2);
                }
            }
            CDispatcher_SendInfo2Router(m->owner, ds->buf);
        }
    }
    if (ds != 0)
        dynstring_deInit(&ds);
    if (list != 0)
        GCFStrArray_DeInit(&list);
    return err;
}

int MediaCtrl_Init(struct MediaCtrl **pp, void *owner, void *cfg, struct MediaCtrlInfo *info)
{
    int ret = 0;
    struct MediaCtrl *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else {
        CDispatcher_SendInfo2Router(owner, str_revision);
        if ((m = internStarRec_PAL_malloc(sizeof(struct MediaCtrl))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_malloc);
        } else {
            StarRec_PAL_memset(m, 0, sizeof(struct MediaCtrl));
            m->timeslice = 5000;
            m->owner = owner;
            m->info = info;
            m->closing = 0;
            if (sMCtrl_CheckDefValues(m, cfg) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_checkDef);
            } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 10, str_msgMgrThread, 3) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
            } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_mutexInit);
            } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, m->timeslice, m->initCallId) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_sysCallMgr);
            } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_eventMgr);
            } else if (MCtrl_RegisterCallbacks(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_regCb);
            } else
                *pp = m;
            if (ret != 0)
                MediaCtrl_DeInit(pp);
        }
    }
    return ret;
}
