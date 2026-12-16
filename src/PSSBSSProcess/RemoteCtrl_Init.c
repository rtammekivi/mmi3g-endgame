/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcInfo {
    const char *service;
    const char *component;
};

struct RcCall {
    const char *name;
    const char *a;
    const char *b;
    void (*fn)(void);
};

struct GcfSrv {
    void *owner;
    struct RcInfo *info;
    void *processThread;
    void *processSema;
    int processRunning;
    void *timerThread;
    int timerRunning;
    void *timerSema;
    void *sema20;
    char *name;
    char pad28[0x3c - 0x28];
    void *mutex;
    char pad40[0x50 - 0x40];
    char readQueue[0x7c - 0x50];
    char readBuf[0xb0 - 0x7c];
    int state;
    void *codecMgr;
    const char *codecName;
    void *uniConv;
    void *grc;
    void *grcMutex;
    char padC8[0xcc - 0xc8];
    void *mq;
    char padD0[0xd8 - 0xd0];
    void *writeMutex;
    char padDc[0xec - 0xdc];
    char queue[0x118 - 0xec];
    char queueBuf[0x348 - 0x118];
    char dnlQueue[0x374 - 0x348];
    char dnlBuf[0x5d4 - 0x374];
    char *testService;
    char *testAddr;
    char *testPasskey;
};

extern struct RcCall rc_calls[] __asm__("d_083a0a1c");
extern void *codec_tab[] __asm__("d_083a09f8");

extern const char str_codecHex[] __asm__("s_082eb37c");
extern const char msg_srvQueue[] __asm__("s_082ebfcc");
extern const char msg_dnlQueue[] __asm__("s_082ebef4");
extern const char msg_writeMutex[] __asm__("s_082ebf30");
extern const char msg_msgQueue[] __asm__("s_082ebf68");
extern const char msg_readMutex[] __asm__("s_082ebf94");
extern const char msg_wrQueue[] __asm__("s_082ebeb8");
extern const char msg_srvMutex[] __asm__("s_082ec008");
extern const char msg_invalid[] __asm__("s_082ec040");
extern const char key_listSize[] __asm__("s_082ec074");
extern const char msg_getInt[] __asm__("s_082ec084");
extern const char key_name[] __asm__("s_082ec0d0");
extern const char msg_getName[] __asm__("s_082ec0d8");
extern const char msg_calloc[] __asm__("s_082ec11c");
extern const char msg_strcpyName[] __asm__("s_082ec158");
extern const char key_suiteConnect[] __asm__("s_082ec194");
extern const char str_empty[] __asm__("s_082eb580");
extern const char msg_getSuiteConnect[] __asm__("s_082ec1ac");
extern const char msg_strcpyConnect[] __asm__("s_082ec210");
extern const char key_suiteAddr[] __asm__("s_082ec25c");
extern const char msg_getSuiteAddr[] __asm__("s_082ec270");
extern const char msg_strcpyAddr[] __asm__("s_082ec2d4");
extern const char key_suiteKey[] __asm__("s_082ec320");
extern const char def_suiteKey[] __asm__("s_082ec338");
extern const char msg_getSuiteKey[] __asm__("s_082ec340");
extern const char msg_strcpyKey[] __asm__("s_082ec3a4");
extern const char msg_checkDef[] __asm__("s_082ec3f0");
extern const char msg_codecMgr[] __asm__("s_082ec428");
extern const char str_iso[] __asm__("s_082ec45c");
extern const char msg_uniConv[] __asm__("s_082ec468");
extern const char msg_semaTim[] __asm__("s_082ec498");
extern const char msg_semaShut[] __asm__("s_082ec4e0");
extern const char msg_semaProc[] __asm__("s_082ec520");
extern const char msg_callocGrc[] __asm__("s_082ec55c");
extern const char msg_grcInit[] __asm__("s_082ec58c");
extern const char str_timerThread[] __asm__("s_082ec5b4");
extern const char msg_timerInit[] __asm__("s_082ec5c0");
extern const char str_procThread[] __asm__("s_082ec600");
extern const char msg_procInit[] __asm__("s_082ec610");
extern const char str_result[] __asm__("s_082eb3e8");
extern const char msg_addCall[] __asm__("s_082ec650");
extern const char msg_callocName[] __asm__("s_082ec69c");
extern const char msg_addResp[] __asm__("s_082ec6dc");
extern const char msg_addEvnt[] __asm__("s_082ec72c");
extern const char msg_regCb[] __asm__("s_082ec778");
extern const char msg_timerCreate[] __asm__("s_082ec7b4");
extern const char msg_procCreate[] __asm__("s_082ec7fc");
extern const char fmt_finished[] __asm__("s_082ec840");

int CDispatcher_AddCallMsgListener(void *owner, const char *service, const char *name, const char *a, const char *b, void (*fn)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddEvntMsgListener(void *owner, const char *service, const char *name, void (*fn)(void), void *ctx) __asm__("FUN_080473a4");
int CDispatcher_AddRespMsgListenerSrc(void *owner, const char *service, const char *name, void (*fn)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int Config_GetInt(void *cfg, const char *sec, const char *key, int flags, int min, int max, int def, void *out) __asm__("FUN_080484d0");
int GRemoteCtrl_Init(void *grc, void *m) __asm__("FUN_08107088");
int MsgQ_Init(void *q, int count, int size, void *buf) __asm__("FUN_08159474");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int RemoteCtrl_DeInit(struct GcfSrv **pc) __asm__("FUN_080fcf18");
int StarRecUniConv_Init(void **conv, const char *name, int a, int b, int c) __asm__("FUN_08047740");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_SemaInit(void **sema, int value) __asm__("FUN_08047120");
int StarRec_PAL_ThreadCreate(void *thread, int (*func)(void *), void *arg) __asm__("FUN_08048984");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrInit(void **mgr, void **tab) __asm__("FUN_08047c48");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sprintf(char *s, const char *fmt, ...) __asm__("FUN_08049298");

void sRemoteCtrl_CallbackDefault(void) __asm__("FUN_080feee8");
void sRemoteCtrl_ResponseCallback(void) __asm__("FUN_080ff544");
void sRemoteCtrl_EventCallback(void) __asm__("FUN_080ff9dc");
int sRemoteCtrl_ProcessThread(void *c) __asm__("FUN_080fe9f8");
int sRemoteCtrl_TimerThread(void *c) __asm__("FUN_080fdd44");

static __inline__ int sRemoteCtrl_CheckDefValues(struct GcfSrv *m, void *cfg)
{
    int fail = 0;
    int tmp;
    const char *value;
    unsigned int len;
    const char *value2;
    unsigned int len2;

    tmp = 0;
    value = 0;
    len = 0;
    value2 = 0;
    len2 = 0;
    if (m == 0) {
        fail = 1;
    } else if (cfg == 0) {
        CDispatcher_SendError2Router(m->owner, msg_invalid);
        fail = 1;
    } else if (Config_GetInt(cfg, m->info->component, key_listSize, 0, 1, 1000, 30, &tmp) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_getInt);
        fail = 1;
    } else if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_name, m->info->component, &value, &len) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_getName);
        fail = 1;
    } else if ((m->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
        CDispatcher_SendError2Router(m->owner, msg_calloc);
        fail = 1;
    } else if (StarRec_PAL_strcpy(m->name, value) == 0) {
        CDispatcher_SendError2Router(m->owner, msg_strcpyName);
        fail = 1;
    }

    if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_suiteConnect, str_empty, &value2, &len2) != 0) {
        if (m != 0)
            CDispatcher_SendError2Router(m->owner, msg_getSuiteConnect);
        fail = 1;
    } else if (len2 != 0) {
        if ((m->testService = internStarRec_PAL_calloc(len2 + 1, 1)) == 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            fail = 1;
        } else if (StarRec_PAL_strcpy(m->testService, value2) == 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_strcpyConnect);
            fail = 1;
        }
    }

    if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_suiteAddr, str_empty, &value2, &len2) != 0) {
        if (m != 0)
            CDispatcher_SendError2Router(m->owner, msg_getSuiteAddr);
        fail = 1;
    } else if (len2 != 0) {
        if ((m->testAddr = internStarRec_PAL_calloc(len2 + 1, 1)) == 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            fail = 1;
        } else if (StarRec_PAL_strcpy(m->testAddr, value2) == 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_strcpyAddr);
            fail = 1;
        }
    }

    if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_suiteKey, def_suiteKey, &value2, &len2) != 0) {
        if (m != 0)
            CDispatcher_SendError2Router(m->owner, msg_getSuiteKey);
        fail = 1;
    } else if (len2 != 0) {
        if ((m->testPasskey = internStarRec_PAL_calloc(len2 + 1, 1)) == 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            fail = 1;
        } else if (StarRec_PAL_strcpy(m->testPasskey, value2) == 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_strcpyKey);
            fail = 1;
        }
    }
    return fail;
}

static __inline__ int sRemoteCtrl_RegisterCallbacks(struct GcfSrv *m)
{
    int fail = 0;
    struct RcCall *e;
    char *n;

    if (m == 0) {
        fail = 1;
    } else if (CDispatcher_AddCallMsgListener(m->owner, m->info->service, m->name, str_empty, str_result,
                                              sRemoteCtrl_CallbackDefault, m) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_addCall);
        fail = 1;
    } else {
        e = rc_calls;
        while (!(e->name == 0 && e->fn == 0) && !fail) {
            if (e->name != 0 && e->fn != 0) {
                n = internStarRec_PAL_calloc(StarRec_PAL_strlen(m->name) + StarRec_PAL_strlen(e->name) + 1, 1);
                if (n == 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callocName);
                    e++;
                    continue;
                }
                StarRec_PAL_strcpy(n, m->name);
                StarRec_PAL_strcat(n, e->name);
                if (CDispatcher_AddCallMsgListener(m->owner, m->info->service, n, e->a, e->b, e->fn, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_addCall);
                }
                internStarRec_PAL_free(n);
            }
            e++;
        }
    }
    if (fail == 0) {
        if (CDispatcher_AddRespMsgListenerSrc(m->owner, m->info->service, m->name,
                                              sRemoteCtrl_ResponseCallback, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_addResp);
        }
    }
    if (fail == 0) {
        if (CDispatcher_AddEvntMsgListener(m->owner, m->info->service, m->name,
                                           sRemoteCtrl_EventCallback, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_addEvnt);
        }
    }
    return fail;
}

int RemoteCtrl_Init(struct GcfSrv **pc, void *owner, void *cfg, struct RcInfo *info) __asm__("FUN_080fd574");

int RemoteCtrl_Init(struct GcfSrv **pc, void *owner, void *cfg, struct RcInfo *info)
{
    int ret = 0;
    struct GcfSrv *m = 0;
    char buf[200];

    if (pc == 0 || owner == 0 || cfg == 0 || info == 0 || (m = internStarRec_PAL_calloc(1, 0x5e4)) == 0) {
        ret = 1;
    } else {
        StarRec_PAL_memset(m, 0, 0x5e4);
        m->state = 2;
        m->codecName = str_codecHex;
        m->owner = owner;
        m->info = info;
        if (MsgQ_Init(m->queue, 0x46, 8, m->queueBuf) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_wrQueue);
            ret = 1;
        }
        if (MsgQ_Init(m->dnlQueue, 0x46, 8, m->dnlBuf) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_dnlQueue);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->writeMutex) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_writeMutex);
            ret = 1;
        } else if (MsgQueue_Init(&m->mq, 0x23) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_msgQueue);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->grcMutex) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_readMutex);
            ret = 1;
        }
        if (MsgQ_Init(m->readQueue, 10, 4, m->readBuf) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_srvQueue);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_srvMutex);
            ret = 1;
        } else if (sRemoteCtrl_CheckDefValues(m, cfg) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_checkDef);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&m->codecMgr, codec_tab) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_codecMgr);
            ret = 1;
        } else if (StarRecUniConv_Init(&m->uniConv, str_iso, 0, 0, 0) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_uniConv);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->processSema, 0) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_semaTim);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->timerSema, 0) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_semaShut);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->sema20, 0) != 0) {
            if (m != 0)
                CDispatcher_SendError2Router(m->owner, msg_semaProc);
            ret = 1;
        } else {
            if ((m->grc = internStarRec_PAL_calloc(1, 0x94a4)) == 0) {
                if (m != 0)
                    CDispatcher_SendError2Router(m->owner, msg_callocGrc);
                ret = 1;
            } else if (GRemoteCtrl_Init(m->grc, m) != 0) {
                if (m != 0)
                    CDispatcher_SendError2Router(m->owner, msg_grcInit);
                ret = 1;
            } else if (StarRec_PAL_ThreadInit(&m->processThread, str_timerThread, 3) != 0) {
                if (m != 0)
                    CDispatcher_SendError2Router(m->owner, msg_timerInit);
                ret = 1;
            } else if (StarRec_PAL_ThreadInit(&m->timerThread, str_procThread, 3) != 0) {
                if (m != 0)
                    CDispatcher_SendError2Router(m->owner, msg_procInit);
                ret = 1;
            } else if (sRemoteCtrl_RegisterCallbacks(m) != 0) {
                if (m != 0)
                    CDispatcher_SendError2Router(m->owner, msg_regCb);
                ret = 1;
            } else if (StarRec_PAL_ThreadCreate(m->processThread, sRemoteCtrl_ProcessThread, m) != 0) {
                if (m != 0)
                    CDispatcher_SendError2Router(m->owner, msg_timerCreate);
                ret = 1;
            } else {
                m->processRunning = 1;
            }
            if (ret == 0) {
                if (StarRec_PAL_ThreadCreate(m->timerThread, sRemoteCtrl_TimerThread, m) != 0) {
                    if (m != 0)
                        CDispatcher_SendError2Router(m->owner, msg_procCreate);
                    ret = 1;
                } else {
                    m->timerRunning = 1;
                }
                if (ret == 0)
                    *pc = m;
            }
        }
        if (ret != 0)
            RemoteCtrl_DeInit(&m);
    }
    sprintf(buf, fmt_finished, m->name);
    if (m != 0)
        CDispatcher_SendInfo2Router(m->owner, buf);
    return ret;
}
