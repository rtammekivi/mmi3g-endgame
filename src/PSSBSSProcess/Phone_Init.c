/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneInfo {
    void *dispatcher;
    const char *component;
};

struct sPhoneChan {
    int handle;
    char *data;
    int len;
    int pos;
    int callId;
    int pending;
};

struct sPhoneCb {
    const char *msg;
    const char *a;
    const char *b;
    int (*call)(void *, void *);
    int (*abrt)(void *, void *);
};

struct sPhoneCfg {
    char *providerCodeFile;
    int smsDeliverType;
    int disableAtdSuppServices;
    int ccapType;
    int disableEcNr;
    int disable3WayCalling;
    int disableCli;
    int disableVr;
    int disableRemVol;
    int disableEnhCallStatus;
    int disableEnhCallControl;
    int regionCode;
    int enhancedCharset;
};

struct sPhone {
    void *owner;
    struct sPhoneInfo *info;
    void *thread;
    void *dev;
    void *sema;
    int threadRunning;
    char *buf18;
    const char *addr;
    struct sPhoneChan chan[8];
    int closing;
    int fe4;
    char *bufE8;
    char calls[0xc4c - 0xec];
    int fc4c;
    void *mutex;
    void *respMgr1;
    void *respMgr2;
    const char *lineState;
    const char *lineCause;
    void *codecMgr;
    void *gcfC68;
    void *gcfC6c;
    void *callMgr;
    void *mq;
    void *writeQueue;
    void *writeThread;
    int fc80;
    int fc84;
    int fc88;
    int fc8c;
    int fc90;
    char padc94[0xed8 - 0xc94];
    signed char fed8;
    char paded9[0xedc - 0xed9];
    const char *codecIn;
    const char *codecOut;
    const char *handsfree;
    const char *audio;
    char *name;
    void *msgMgr;
    int fef4;
    void *writeSema;
    int fefc;
    char padf00[0xf3c - 0xf00];
    void *strArray;
    int ff40;
    int ff44;
    int ff48;
    int inkognitoPrefix;
    int inkognitoStatus;
    struct sPhoneCfg cfg;
    int inbandRinging;
    int flags;
    void *eventMgr;
    int callActive;
    int callHeld;
    int ff9c;
    int handsfreeReq;
    int handsfreeSet;
    int handsfreeMode;
    int pbType;
    int pbCount;
    char pbName[40];
    int pbState;
    int privacyMode;
    int cradleState;
    int ffe8;
    int ffec;
    int tempState;
    int powerState;
    int ffff8;
    int dial[4];
    void *timer;
    int f1010;
    int f1014;
    int mobileStandard;
};

struct GPhone;

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def,
                                const char **value, unsigned int *len) __asm__("FUN_08048000");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned int *len) __asm__("FUN_08048070");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AllocateNew(void *arr, unsigned int size, char **out) __asm__("FUN_080467f0");
void sPhone_ResetPeikerFrame(struct sPhone *p) __asm__("FUN_081202f8");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int StarRec_PAL_SemaInit(void **sema, int count) __asm__("FUN_08047120");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int ResponseMgr_Init(void **pp) __asm__("FUN_0813ed8c");
int StarRec_StrCodecMgrInit(void **mgr, void *cfg) __asm__("FUN_08047c48");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int GPhone_Init(struct GPhone *g, void *owner, void (*cb)(void *, void *), struct sPhoneCfg *cfg) __asm__("FUN_08158e7c");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, int (*func)(void *), void *arg) __asm__("FUN_08048984");
int StarRec_PAL_TimerInitializeTiming(void) __asm__("FUN_080482a0");
int StarRec_PAL_TimerInit(void **timer, int ms) __asm__("FUN_08046c88");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b,
                                   int (*cb)(void *, void *), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, int (*cb)(void *, void *),
                                   void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, int (*cb)(void *, void *),
                                      void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, int (*cb)(void *, void *),
                                   void *ctx) __asm__("FUN_080473a4");
void sPhone_Callback(void *handle, void *msg) __asm__("FUN_0812f964");
int sPhone_DummyCallback(void *handle, void *msg) __asm__("FUN_08125f00");
int sPhone_ResponseCallback(void *handle, void *msg) __asm__("FUN_0813ce14");
int sPhone_EventCallback(void *handle, void *msg) __asm__("FUN_0813cc8c");
int sPhone_PeikerWriteThread(void *p) __asm__("FUN_081335c4");
int sPhone_ProcessThread(void *p) __asm__("FUN_0812124c");
int Phone_DeInit(struct sPhone **pp) __asm__("FUN_08120338");
int Phone_Init(struct sPhone **pp, void *owner, void *cfg, struct sPhoneInfo *info) __asm__("FUN_081206a0");

extern char d_083b0c54[] __asm__("d_083b0c54");
extern struct sPhoneCb sPhone_callbacks[] __asm__("d_083b0c78");
extern const char str_empty[] __asm__("s_0830d8e4");
extern const char str_result[] __asm__("s_0830d768");
extern const char str_codecHex[] __asm__("s_0830d680");
extern const char str_lineFree[] __asm__("s_08317964");
extern const char str_causeNormal[] __asm__("s_0831797c");
extern const char str_hfOff[] __asm__("s_0831799c");
extern const char str_audioOff[] __asm__("s_083179b0");
extern const char msg_noMem[] __asm__("s_08317940");
extern const char msg_strArray[] __asm__("s_083179c0");
extern const char msg_cdvParam[] __asm__("s_083179ec");
extern const char key_stringListSize[] __asm__("s_08317a18");
extern const char key_inkognitoPrefix[] __asm__("s_08317a28");
extern const char key_ccapType[] __asm__("s_08317a38");
extern const char sec_handsfree[] __asm__("s_08317a44");
extern const char key_disableEcNr[] __asm__("s_08317a50");
extern const char key_disable3Way[] __asm__("s_08317a60");
extern const char key_disableCli[] __asm__("s_08317a78");
extern const char key_disableVr[] __asm__("s_08317a84");
extern const char key_disableRemVol[] __asm__("s_08317a90");
extern const char key_disableEnhStatus[] __asm__("s_08317aa0");
extern const char key_disableEnhControl[] __asm__("s_08317ab8");
extern const char msg_cdvInt[] __asm__("s_08317ad4");
extern const char key_smsDeliverType[] __asm__("s_08317b18");
extern const char msg_cdvSmsDeliver[] __asm__("s_08317b28");
extern const char key_disableAtdSs[] __asm__("s_08317b7c");
extern const char msg_cdvAtdSs[] __asm__("s_08317b98");
extern const char key_regionCode[] __asm__("s_08317bec");
extern const char msg_cdvRegion[] __asm__("s_08317bf8");
extern const char key_enhancedCharset[] __asm__("s_08317c48");
extern const char msg_cdvCharset[] __asm__("s_08317c58");
extern const char key_name[] __asm__("s_08317cac");
extern const char msg_cdvString[] __asm__("s_08317cb4");
extern const char msg_cdvCalloc[] __asm__("s_08317cf4");
extern const char msg_cdvStrcpy[] __asm__("s_08317d2c");
extern const char key_providerCodeFile[] __asm__("s_08317d64");
extern const char key_emergencyNumbers[] __asm__("s_08317d78");
extern const char str_112[] __asm__("s_08317d8c");
extern const char msg_cdvAdd[] __asm__("s_08317d90");
extern const char msg_cdvElem[] __asm__("s_08317dc4");
extern const char msg_cdvAllocNew[] __asm__("s_08317e04");
extern const char msg_cdvStrncpy[] __asm__("s_08317e40");
extern const char key_inkognitoStatus[] __asm__("s_08317e78");
extern const char str_no[] __asm__("s_08317e88");
extern const char str_off[] __asm__("s_08317e8c");
extern const char str_on[] __asm__("s_08317e90");
extern const char msg_checkDef[] __asm__("s_08317e94");
extern const char msg_mutex[] __asm__("s_08317ec4");
extern const char str_msgMgrThread[] __asm__("s_08317ef4");
extern const char msg_gcfMsgMgr[] __asm__("s_08317f0c");
extern const char msg_sysCallMgr[] __asm__("s_08317f34");
extern const char msg_eventMgr[] __asm__("s_08317f5c");
extern const char msg_respMgr[] __asm__("s_08317f84");
extern const char msg_codecMgr[] __asm__("s_08317fb0");
extern const char msg_msgQueue[] __asm__("s_08317fe0");
extern const char msg_sema[] __asm__("s_08318008");
extern const char msg_calloc[] __asm__("s_08318038");
extern const char msg_gphone[] __asm__("s_08318064");
extern const char str_processThread[] __asm__("s_08318088");
extern const char str_writeThread[] __asm__("s_08318098");
extern const char msg_threadInit[] __asm__("s_083180ac");
extern const char msg_rcCall[] __asm__("s_083180dc");
extern const char msg_rcCalloc[] __asm__("s_08318124");
extern const char str_underscore[] __asm__("s_08318160");
extern const char msg_rcAbrt[] __asm__("s_08318164");
extern const char msg_rcResp[] __asm__("s_083181ac");
extern const char msg_rcEvnt[] __asm__("s_083181f4");
extern const char msg_regCb[] __asm__("s_08318234");
extern const char msg_timing[] __asm__("s_08318268");
extern const char msg_timer[] __asm__("s_083182a4");
extern const char msg_threadCreate[] __asm__("s_083182d4");

static __inline__ int sPhone_CheckDefValues(struct sPhone *const p, void *cfg)
{
    int err;
    int stringListSize;
    const char *name;
    unsigned int nameLen;
    const char *pcf;
    unsigned int pcfLen;
    unsigned int count;
    const char *elem;
    unsigned int elemLen;
    char *num;
    const char *status;
    unsigned int statusLen;
    unsigned int i;

    err = 0;
    stringListSize = 0;
    name = 0;
    nameLen = 0;
    elem = 0;
    num = 0;
    elemLen = 0;
    status = 0;
    statusLen = 0;
    pcf = 0;
    pcfLen = 0;
    if (p == 0)
        err = 1;
    else if (cfg == 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvParam);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_stringListSize, 0, 1, 1000, 30, &stringListSize) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_inkognitoPrefix, 0, 0, 1, 0, &p->inkognitoPrefix) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_ccapType, 0, 0, 1, 0, &p->cfg.ccapType) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disableEcNr, 0, 0, 1, 0, &p->cfg.disableEcNr) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disable3Way, 0, 0, 1, 0, &p->cfg.disable3WayCalling) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disableCli, 0, 0, 1, 0, &p->cfg.disableCli) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disableVr, 0, 0, 1, 0, &p->cfg.disableVr) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disableRemVol, 0, 0, 1, 0, &p->cfg.disableRemVol) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disableEnhStatus, 0, 0, 1, 0, &p->cfg.disableEnhCallStatus) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, sec_handsfree, key_disableEnhControl, 0, 0, 1, 0, &p->cfg.disableEnhCallControl) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvInt);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_smsDeliverType, 0, 0, 3, 1, &p->cfg.smsDeliverType) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvSmsDeliver);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_disableAtdSs, 0, 0, 1, 0,
                             &p->cfg.disableAtdSuppServices) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvAtdSs);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_regionCode, 0, 0, 4, 0, &p->cfg.regionCode) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvRegion);
        err = 1;
    } else if (Config_GetInt(cfg, p->info->component, key_enhancedCharset, 0, 0, 1, 0, &p->cfg.enhancedCharset) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvCharset);
        err = 1;
    } else if (ConfigMgr_GetValueStringDef(cfg, p->info->component, key_name, p->info->component, &name,
                                           &nameLen) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvString);
        err = 1;
    } else if ((p->name = internStarRec_PAL_calloc(nameLen + 1, 1)) == 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvCalloc);
        err = 1;
    } else if (StarRec_PAL_strcpy(p->name, name) == 0) {
        CDispatcher_SendError2Router(p->owner, msg_cdvStrcpy);
        err = 1;
    }
    if (err == 0) {
        if (ConfigMgr_GetValueStringDef(cfg, p->info->component, key_providerCodeFile, str_empty, &pcf,
                                        &pcfLen) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_cdvString);
            err = 1;
        } else if (pcfLen != 0) {
            if ((p->cfg.providerCodeFile = internStarRec_PAL_calloc(pcfLen + 1, 1)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_cdvCalloc);
                err = 1;
            } else if (StarRec_PAL_strcpy(p->cfg.providerCodeFile, pcf) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_cdvStrcpy);
                err = 1;
            }
        }
    }
    if (err == 0) {
        if (ConfigMgr_GetArrayCount(cfg, p->info->component, key_emergencyNumbers, &count) != 0)
            count = 0;
        if (count == 0) {
            if (GCFStrArray_Add(p->strArray, str_112) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_cdvAdd);
            }
        } else
            for (i = 0; i < count && err == 0; i++) {
                if (ConfigMgr_GetValueStringElem(cfg, p->info->component, key_emergencyNumbers, i, &elem,
                                                 &elemLen) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_cdvElem);
                    err = 1;
                } else if (GCFStrArray_AllocateNew(p->strArray, elemLen + 1, &num) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_cdvAllocNew);
                    err = 1;
                } else if (StarRec_PAL_strncpy(num, elem, elemLen) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_cdvStrncpy);
                    err = 1;
                } else
                    num[elemLen] = 0;
            }
    }
    if (err == 0 && p->inkognitoPrefix != 0) {
        if (ConfigMgr_GetValueStringDef(cfg, p->info->component, key_inkognitoStatus, str_no, &status,
                                        &statusLen) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_cdvString);
        } else if (StarRec_PAL_strcmp(status, str_off) == 0)
            p->inkognitoStatus = 1;
        else if (StarRec_PAL_strcmp(status, str_on) == 0)
            p->inkognitoStatus = 2;
        else
            p->inkognitoStatus = 0;
    }
    return err;
}

static __inline__ int sPhone_RegisterCallbacks(struct sPhone *const p)
{
    int fail = 0;
    struct sPhoneCb *cb;
    char *buf;

    if (p == 0)
        fail = 1;
    else if (CDispatcher_AddCallMsgListener(p->owner, p->info->dispatcher, p->name, str_empty, str_result,
                                            sPhone_DummyCallback, p) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rcCall);
        fail = 1;
    } else
        for (cb = sPhone_callbacks; (cb->msg != 0) & !fail; cb++) {
            buf = internStarRec_PAL_calloc(StarRec_PAL_strlen(p->name) + StarRec_PAL_strlen(cb->msg) + 2, 1);
            if (buf == 0) {
                CDispatcher_SendError2Router(p->owner, msg_rcCalloc);
                fail = 1;
            } else {
                StarRec_PAL_strcpy(buf, p->name);
                StarRec_PAL_strcat(buf, str_underscore);
                StarRec_PAL_strcat(buf, cb->msg);
                if (CDispatcher_AddCallMsgListener(p->owner, p->info->dispatcher, buf, cb->a, cb->b, cb->call,
                                                   p) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rcCall);
                    fail = 1;
                }
                if (cb->abrt != 0
                    && CDispatcher_AddAbrtMsgListener(p->owner, p->info->dispatcher, buf, cb->abrt, p) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rcAbrt);
                    fail = 1;
                }
                internStarRec_PAL_free(buf);
            }
        }
    if (fail == 0
        && CDispatcher_AddRespMsgListenerSrc(p->owner, p->info->dispatcher, p->name, sPhone_ResponseCallback,
                                             p) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rcResp);
        fail = 1;
    }
    if (fail == 0
        && CDispatcher_AddEvntMsgListener(p->owner, p->info->dispatcher, p->name, sPhone_EventCallback, p) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rcEvnt);
        fail = 1;
    }
    return fail;
}

int Phone_Init(struct sPhone **pp, void *owner, void *cfg, struct sPhoneInfo *info)
{
    int ret = 0;
    struct sPhone *p = 0;
    int i;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((p = internStarRec_PAL_calloc(1, sizeof(struct sPhone))) == 0) {
        CDispatcher_SendError2Router(owner, msg_noMem);
        ret = 1;
    } else {
        p->info = info;
        p->owner = owner;
        p->dev = 0;
        p->thread = 0;
        p->closing = 2;
        p->fe4 = 0;
        p->bufE8 = 0;
        p->threadRunning = 0;
        p->sema = 0;
        p->fc4c = 1;
        p->respMgr1 = 0;
        p->lineState = str_lineFree;
        p->respMgr2 = 0;
        p->lineCause = str_causeNormal;
        p->codecMgr = 0;
        p->gcfC68 = 0;
        p->gcfC6c = 0;
        p->callMgr = 0;
        p->writeQueue = 0;
        p->mq = 0;
        p->buf18 = 0;
        p->addr = 0;
        p->writeThread = 0;
        p->fc80 = 0;
        p->fc88 = 0;
        p->fc8c = 0;
        p->fc90 = 0;
        p->fed8 = -1;
        p->codecIn = str_codecHex;
        p->codecOut = str_codecHex;
        p->handsfree = str_hfOff;
        p->audio = str_audioOff;
        p->name = 0;
        p->ff40 = 0;
        p->ff44 = 0;
        p->ff48 = 0;
        p->strArray = 0;
        p->inkognitoPrefix = 0;
        p->inkognitoStatus = 0;
        p->inbandRinging = 0;
        p->eventMgr = 0;
        p->cradleState = 0;
        StarRec_PAL_memset(&p->msgMgr, 0, 76);
        p->fef4 = 0;
        p->fefc = 0;
        p->callActive = 0;
        p->callHeld = 0;
        p->ff9c = 0;
        p->handsfreeReq = 0;
        p->handsfreeSet = 0;
        p->handsfreeMode = 0;
        p->privacyMode = 0;
        p->pbType = 0;
        p->pbCount = 12;
        StarRec_PAL_memset(p->pbName, 0, sizeof(p->pbName));
        p->f1014 = 0;
        p->pbState = -1;
        p->ffe8 = 0;
        p->tempState = 0;
        p->powerState = 0;
        p->ffec = 0;
        p->ffff8 = 0;
        for (i = 0; i < 8; i++) {
            p->chan[i].handle = 0;
            p->chan[i].data = 0;
            p->chan[i].len = 0;
            p->chan[i].pos = 0;
            p->chan[i].callId = 0;
            p->chan[i].pending = 0;
        }
        sPhone_ResetPeikerFrame(p);
        StarRec_PAL_memset(p->calls, 0, sizeof(p->calls));
        StarRec_PAL_memset(&p->cfg, 0, sizeof(p->cfg));
        StarRec_PAL_memset(p->dial, 0, sizeof(p->dial));
        if (GCFStrArray_Init(&p->strArray) != 0) {
            CDispatcher_SendError2Router(owner, msg_strArray);
            ret = 1;
        } else if (sPhone_CheckDefValues(p, cfg) != 0) {
            CDispatcher_SendError2Router(owner, msg_checkDef);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&p->mutex) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutex);
            ret = 1;
        } else if (GCFMsgMgr_Init(&p->msgMgr, 4, str_msgMgrThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&p->writeSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if (SysCallMgr_Init(&p->callMgr, owner, 4, 1000, 1) != 0) {
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
            ret = 1;
        } else if (EventMgr_Init(&p->eventMgr, p->owner) != 0) {
            CDispatcher_SendError2Router(owner, msg_eventMgr);
            ret = 1;
        } else if (ResponseMgr_Init(&p->respMgr1) != 0 || ResponseMgr_Init(&p->respMgr2) != 0) {
            CDispatcher_SendError2Router(owner, msg_respMgr);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&p->codecMgr, d_083b0c54) != 0) {
            CDispatcher_SendError2Router(owner, msg_codecMgr);
            ret = 1;
        } else if (MsgQueue_Init(&p->mq, 20) != 0 || MsgQueue_Init(&p->writeQueue, 20) != 0) {
            CDispatcher_SendError2Router(owner, msg_msgQueue);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&p->sema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if ((p->dev = internStarRec_PAL_calloc(1, 0x512c)) == 0) {
            CDispatcher_SendError2Router(owner, msg_calloc);
            ret = 1;
        } else if (GPhone_Init(p->dev, p, sPhone_Callback, &p->cfg) != 0) {
            CDispatcher_SendError2Router(owner, msg_gphone);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&p->thread, str_processThread, 3) != 0
                   || StarRec_PAL_ThreadInit(&p->writeThread, str_writeThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (sPhone_RegisterCallbacks(p) != 0) {
            CDispatcher_SendError2Router(owner, msg_regCb);
            ret = 1;
        } else if (StarRec_PAL_TimerInitializeTiming() != 0) {
            CDispatcher_SendError2Router(owner, msg_timing);
            ret = 1;
        } else if (StarRec_PAL_TimerInit(&p->timer, 250) != 0) {
            CDispatcher_SendError2Router(owner, msg_timer);
            ret = 1;
        } else if (StarRec_PAL_ThreadCreate(p->writeThread, sPhone_PeikerWriteThread, p) != 0
                   || StarRec_PAL_ThreadCreate(p->thread, sPhone_ProcessThread, p) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadCreate);
            ret = 1;
        } else {
            p->threadRunning = 1;
            *pp = p;
        }
        if (ret != 0)
            Phone_DeInit(&p);
    }
    return ret;
}
