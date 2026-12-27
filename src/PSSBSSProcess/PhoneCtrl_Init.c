/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct PhoneCtrlInfo {
    const char *service;
    const char *component;
};

struct PCtrlInst {
    int kind;
    char name[64];
    int type;
    int dispos;
    unsigned long atChannels;
    int f50;
    char vendor[32];
    char model[32];
    char version[32];
    char padb4[0x14c - 0xb4];
};

struct CDispatcher;
struct PhoneCtrl {
    struct CDispatcher *owner;
    struct PhoneCtrlInfo *info;
    const void *types;
    int stop;
    void *mutex;
    unsigned int count;
    struct PCtrlInst *inst;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *eventMgr;
    unsigned long timeslice;
    unsigned long initCallId;
    char *sendDest;
    char *dunName;
    unsigned long scoConnectTimeout;
    unsigned long scoDisconnectTimeout;
    unsigned long scoConnectRetry;
    unsigned long scoConnectMode;
    void *thread;
    void *queue;
    int f50;
    int f54;
    int f58;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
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
int GCFStrArray_GetNumOfItems(void *a, unsigned long *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, const char **s) __asm__("FUN_08047334");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_append(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc65c");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, void *(*func)(struct PhoneCtrl *), void *arg) __asm__("FUN_08048984");
int PCtrl_GetPhoneTypeID(const char *s, int *value) __asm__("FUN_081495f8");
int PCtrl_GetPhoneDispositionID(const char *s, int *value) __asm__("FUN_08149630");
int PCtrl_GetModemTypeID(const char *s, int *value) __asm__("FUN_0814979c");
int PCtrl_GetModemDispositionID(const char *s, int *value) __asm__("FUN_081497d4");
int sPCtrl_InitInstData(struct PCtrlInst *inst, int keep) __asm__("FUN_0813f2cc");
int sPCtrl_GetInstanceNames(struct PhoneCtrl *m, void *cfg, const char *service, const char *ident, const char *key, void *list) __asm__("FUN_0813f394");
void *PCtrl_ProcessThread(struct PhoneCtrl *m) __asm__("FUN_0814399c");
int PhoneCtrl_RegisterCallbacks(struct PhoneCtrl *m) __asm__("FUN_08149908");
int PhoneCtrl_DeInit(struct PhoneCtrl **pp) __asm__("FUN_0813f0e0");
int PhoneCtrl_Init(struct PhoneCtrl **pp, void *owner, void *cfg, struct PhoneCtrlInfo *info) __asm__("FUN_0813f644");

extern const char str_revision[] __asm__("s_08334ae8");
extern const char msg_malloc[] __asm__("s_08334b40");
extern const char msg_configMgr[] __asm__("s_08334b80");
extern const char msg_phonesInit[] __asm__("s_08334bbc");
extern const char msg_modemsInit[] __asm__("s_08334c0c");
extern const char msg_dsInit[] __asm__("s_08334c5c");
extern const char key_timeslice[] __asm__("s_08334c9c");
extern const char msg_timeslice[] __asm__("s_08334cb8");
extern const char key_initCallId[] __asm__("s_08334d18");
extern const char msg_initCallId[] __asm__("s_08334d34");
extern const char key_sendDest[] __asm__("s_08334d94");
extern const char str_bssSendData[] __asm__("s_08334da8");
extern const char msg_sendDest[] __asm__("s_08334db8");
extern const char msg_sendDestLen[] __asm__("s_08334e0c");
extern const char msg_calloc[] __asm__("s_08334e6c");
extern const char str_dunGW[] __asm__("s_08334eb0");
extern const char key_name[] __asm__("s_08334eb8");
extern const char msg_dunName[] __asm__("s_08334ec0");
extern const char msg_dunNameLen[] __asm__("s_08334f04");
extern const char key_svcCompNameList[] __asm__("s_08334f54");
extern const char str_phoneService[] __asm__("s_08334f64");
extern const char str_phone[] __asm__("s_08334f74");
extern const char str_modemService[] __asm__("s_08334f7c");
extern const char str_modem[] __asm__("s_08334f8c");
extern const char msg_numPhones[] __asm__("s_08334f94");
extern const char msg_numModems[] __asm__("s_08334ff0");
extern const char msg_noInstance[] __asm__("s_0833504c");
extern const char msg_strArrayGet[] __asm__("s_083350a0");
extern const char msg_phoneConfigMgr[] __asm__("s_083350f0");
extern const char msg_phoneInstData[] __asm__("s_08335130");
extern const char msg_phoneInstName[] __asm__("s_0833516c");
extern const char msg_phoneInitInst[] __asm__("s_083351a8");
extern const char msg_phoneName[] __asm__("s_083351f4");
extern const char msg_phoneNameLen[] __asm__("s_0833523c");
extern const char key_type[] __asm__("s_0833527c");
extern const char str_phoneTypeBt[] __asm__("s_08335284");
extern const char msg_phoneType[] __asm__("s_08335294");
extern const char msg_phoneTypeId[] __asm__("s_083352dc");
extern const char key_dispos[] __asm__("s_08335328");
extern const char str_phoneDisposDynamic[] __asm__("s_08335334");
extern const char msg_phoneDispos[] __asm__("s_0833534c");
extern const char msg_phoneDisposId[] __asm__("s_0833539c");
extern const char key_atChannels[] __asm__("s_083353f0");
extern const char msg_phoneAtChannels[] __asm__("s_083353fc");
extern const char key_driverVendor[] __asm__("s_08335450");
extern const char str_empty[] __asm__("s_08335460");
extern const char msg_phoneVendor[] __asm__("s_08335464");
extern const char msg_phoneVendorLen[] __asm__("s_083354b4");
extern const char key_driverModel[] __asm__("s_083354fc");
extern const char msg_phoneModel[] __asm__("s_08335508");
extern const char msg_phoneModelLen[] __asm__("s_08335558");
extern const char key_driverVersion[] __asm__("s_083355a0");
extern const char str_versionUndefined[] __asm__("s_083355b0");
extern const char msg_phoneVersion[] __asm__("s_083355c8");
extern const char msg_phoneVersionLen[] __asm__("s_08335618");
extern const char msg_phoneProps[] __asm__("s_08335664");
extern const char msg_modemConfigMgr[] __asm__("s_083356b0");
extern const char msg_modemInstData[] __asm__("s_083356f0");
extern const char msg_modemInstName[] __asm__("s_0833572c");
extern const char msg_modemInitInst[] __asm__("s_08335768");
extern const char msg_modemName[] __asm__("s_083357b4");
extern const char msg_modemNameLen[] __asm__("s_083357fc");
extern const char str_modemTypeBt[] __asm__("s_0833583c");
extern const char msg_modemType[] __asm__("s_0833584c");
extern const char msg_modemTypeId[] __asm__("s_083358a4");
extern const char str_modemDisposDynamic[] __asm__("s_083358f0");
extern const char msg_modemDispos[] __asm__("s_08335908");
extern const char msg_modemDisposId[] __asm__("s_08335964");
extern const char msg_modemProps[] __asm__("s_083359b8");
extern const char str_instHeader[] __asm__("s_08335a04");
extern const char msg_dsAppend1[] __asm__("s_08335a3c");
extern const char fmt_phone[] __asm__("s_08335a74");
extern const char msg_dsAppend2[] __asm__("s_08335a84");
extern const char fmt_modem[] __asm__("s_08335abc");
extern const char msg_dsAppend3[] __asm__("s_08335acc");
extern const char key_scoConnectTimeout[] __asm__("s_08335b04");
extern const char msg_scoConnectTimeout[] __asm__("s_08335b18");
extern const char key_scoDisconnectTimeout[] __asm__("s_08335b7c");
extern const char msg_scoDisconnectTimeout[] __asm__("s_08335b94");
extern const char key_scoConnectMode[] __asm__("s_08335bfc");
extern const char msg_scoConnectMode[] __asm__("s_08335c0c");
extern const char key_scoConnectRetry[] __asm__("s_08335c6c");
extern const char msg_scoConnectRetry[] __asm__("s_08335c7c");
extern const char msg_checkDef[] __asm__("s_08335ce0");
extern const char str_msgMgrThread[] __asm__("s_08335d20");
extern const char msg_gcfMsgMgr[] __asm__("s_08335d3c");
extern const char msg_mutexInit[] __asm__("s_08335d78");
extern const char msg_msgQueue[] __asm__("s_08335db8");
extern const char str_processThread[] __asm__("s_08335df0");
extern const char msg_threadInit[] __asm__("s_08335e04");
extern const char msg_threadCreate[] __asm__("s_08335e48");
extern const char msg_sysCallMgr[] __asm__("s_08335e8c");
extern const char msg_eventMgr[] __asm__("s_08335ec8");
extern const char msg_regCb[] __asm__("s_08335f00");
extern const char phoneCtrl_types[] __asm__("s_08335f44");

static __inline__ int sPCtrl_GetPhoneProperties(struct PhoneCtrl *const m, void *const cfg, struct PCtrlInst *const inst,
                            const char *const instName)
{
    int ret = 0;
    const char *value = 0;
    unsigned long len = 0;
    unsigned long channels = 1;

    if (m == 0) {
        ret = 1;
    } else if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_phoneConfigMgr);
    } else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_phoneInstData);
    } else if (instName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_phoneInstName);
    } else if (sPCtrl_InitInstData(inst, 0) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_phoneInitInst);
    } else {
        inst->kind = 0;
        if (ConfigMgr_GetValueStringDef(cfg, instName, key_name, instName, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_phoneName);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_phoneNameLen);
        } else
            StarRec_PAL_strncpy(inst->name, value, len);
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_type, str_phoneTypeBt, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneType);
            } else if (PCtrl_GetPhoneTypeID(value, &inst->type) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneTypeId);
            }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_dispos, str_phoneDisposDynamic, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneDispos);
            } else if (PCtrl_GetPhoneDispositionID(value, &inst->dispos) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneDisposId);
            }
        }
        if (ret == 0) {
            if (Config_GetInt(cfg, instName, key_atChannels, 0, 1, 2, 1, &channels) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneAtChannels);
            } else
                inst->atChannels = channels;
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_driverVendor, str_empty, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneVendor);
            } else if (len > 31) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneVendorLen);
            } else
                StarRec_PAL_strncpy(inst->vendor, value, len);
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_driverModel, str_empty, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneModel);
            } else if (len > 31) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneModelLen);
            } else
                StarRec_PAL_strncpy(inst->model, value, len);
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_driverVersion, str_versionUndefined, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneVersion);
            } else if (len > 31) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_phoneVersionLen);
            } else
                StarRec_PAL_strncpy(inst->version, value, len);
        }
    }
    return ret;
}

static __inline__ int sPCtrl_GetModemProperties(struct PhoneCtrl *const m, void *const cfg, struct PCtrlInst *const inst,
                            const char *const instName)
{
    int ret = 0;
    const char *value = 0;
    unsigned long len = 0;

    if (m == 0) {
        ret = 1;
    } else if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_modemConfigMgr);
    } else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_modemInstData);
    } else if (instName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_modemInstName);
    } else if (sPCtrl_InitInstData(inst, 1) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_modemInitInst);
    } else {
        inst->kind = 1;
        if (ConfigMgr_GetValueStringDef(cfg, instName, key_name, instName, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_modemName);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_modemNameLen);
        } else
            StarRec_PAL_strncpy(inst->name, value, len);
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_type, str_modemTypeBt, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_modemType);
            } else if (PCtrl_GetModemTypeID(value, &inst->type) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_modemTypeId);
            }
        }
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, instName, key_dispos, str_modemDisposDynamic, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_modemDispos);
            } else if (PCtrl_GetModemDispositionID(value, &inst->dispos) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_modemDisposId);
            }
        }
    }
    return ret;
}

static __inline__ int sPCtrl_CheckDefValues(struct PhoneCtrl *const m, void *const cfg)
{
    int err = 0;
    void *phones;
    void *modems;
    dynstring_t *ds;
    unsigned long val;
    const char *value;
    unsigned long len;
    unsigned long numPhones;
    unsigned long numModems;
    unsigned int i;
    unsigned int k;

    value = 0;
    len = 0;
    val = 0;
    ds = 0;
    phones = 0;
    modems = 0;
    numPhones = 0;
    numModems = 0;
    k = 0;
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else if (GCFStrArray_Init(&phones) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_phonesInit);
    } else if (GCFStrArray_Init(&modems) != 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_modemsInit);
    } else if (dynstring_init(&ds) != 0)
        CDispatcher_SendError2Router(m->owner, msg_dsInit);
    else {
        if (Config_GetInt(cfg, m->info->component, key_timeslice, 0, 50, 5000, 1000, &val) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_timeslice);
        } else
            m->timeslice = val;
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_initCallId, 0, 1, 0x7fffffff, 500, &m->initCallId) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_initCallId);
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_sendDest, str_bssSendData, &value, &len) != 0) {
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
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, str_dunGW, key_name, str_dunGW, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dunName);
            } else if (len == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dunNameLen);
            } else if ((m->dunName = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                StarRec_PAL_memset(m->dunName, 0, len + 1);
                StarRec_PAL_strncpy(m->dunName, value, len);
            }
        }
        if (err == 0)
            err = sPCtrl_GetInstanceNames(m, cfg, str_phoneService, str_phone, key_svcCompNameList, phones);
        if (err == 0)
            err = sPCtrl_GetInstanceNames(m, cfg, str_modemService, str_modem, key_svcCompNameList, modems);
        if (err == 0) {
            if (GCFStrArray_GetNumOfItems(phones, &numPhones) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_numPhones);
            } else if (GCFStrArray_GetNumOfItems(modems, &numModems) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_numModems);
            } else if (numPhones + numModems == 0)
                CDispatcher_SendInfo2Router(m->owner, msg_noInstance);
            else if ((m->inst = internStarRec_PAL_calloc(numPhones + numModems, sizeof(struct PCtrlInst))) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                m->count = numPhones + numModems;
                StarRec_PAL_memset(m->inst, 0, (numPhones + numModems) * sizeof(struct PCtrlInst));
            }
        }
        if (err == 0) {
            for (i = 0; i < numPhones; i++) {
                if (GCFStrArray_Get(phones, i, &value) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_strArrayGet);
                } else if (sPCtrl_GetPhoneProperties(m, cfg, &m->inst[k], value) == 1) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_phoneProps);
                } else
                    k++;
            }
        }
        if (err == 0) {
            for (i = 0; i < numModems; i++) {
                if (GCFStrArray_Get(modems, i, &value) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_strArrayGet);
                } else if (sPCtrl_GetModemProperties(m, cfg, &m->inst[k], value) == 1) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_modemProps);
                } else
                    k++;
            }
        }
        if (dynstring_append(ds, str_instHeader) != 0)
            CDispatcher_SendError2Router(m->owner, msg_dsAppend1);
        else {
            for (i = 0; i < m->count; i++) {
                switch (m->inst[i].kind) {
                case 0:
                    if (dynstring_append(ds, fmt_phone, m->inst[i].name) != 0) {
                        i = numPhones;
                        CDispatcher_SendError2Router(m->owner, msg_dsAppend2);
                    }
                    break;
                case 1:
                    if (dynstring_append(ds, fmt_modem, m->inst[i].name) != 0) {
                        i = numPhones;
                        CDispatcher_SendError2Router(m->owner, msg_dsAppend3);
                    }
                    break;
                }
            }
            CDispatcher_SendInfo2Router(m->owner, ds->buf);
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_scoConnectTimeout, 0, 0, 3000, 15, &m->scoConnectTimeout) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_scoConnectTimeout);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_scoDisconnectTimeout, 0, 0, 3000, 15, &m->scoDisconnectTimeout) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_scoDisconnectTimeout);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_scoConnectMode, 0, 0, 2, 1, &m->scoConnectMode) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_scoConnectMode);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_scoConnectRetry, 0, 1, 100, 2, &m->scoConnectRetry) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_scoConnectRetry);
            }
        }
    }
    if (ds != 0)
        dynstring_deInit(&ds);
    if (phones != 0)
        GCFStrArray_DeInit(&phones);
    if (modems != 0)
        GCFStrArray_DeInit(&modems);
    return err;
}

int PhoneCtrl_Init(struct PhoneCtrl **pp, void *owner, void *cfg, struct PhoneCtrlInfo *info)
{
    int ret = 0;
    struct PhoneCtrl *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else {
        CDispatcher_SendInfo2Router(owner, str_revision);
        if ((m = internStarRec_PAL_malloc(sizeof(struct PhoneCtrl))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_malloc);
        } else {
            StarRec_PAL_memset(m, 0, sizeof(struct PhoneCtrl));
            m->types = phoneCtrl_types;
            m->timeslice = 5000;
            m->owner = owner;
            m->info = info;
            m->f58 = 0;
            m->f50 = 0;
            m->f54 = 0;
            m->stop = 0;
            if (sPCtrl_CheckDefValues(m, cfg) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_checkDef);
            } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 10, str_msgMgrThread, 3) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
            } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_mutexInit);
            } else if (MsgQueue_Init(&m->queue, 256) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_msgQueue);
            } else if (StarRec_PAL_ThreadInit(&m->thread, str_processThread, 3) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_threadInit);
            } else if (StarRec_PAL_ThreadCreate(m->thread, PCtrl_ProcessThread, m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_threadCreate);
            } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, m->timeslice, m->initCallId) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_sysCallMgr);
            } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_eventMgr);
            } else if (PhoneCtrl_RegisterCallbacks(m) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(owner, msg_regCb);
            } else
                *pp = m;
            if (ret != 0)
                PhoneCtrl_DeInit(pp);
        }
    }
    return ret;
}
