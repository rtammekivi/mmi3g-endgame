/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct SimServiceInfo {
    void *service;
    const char *component;
};

struct SimService_Mutex {
    void *handle;
    int count;
};

struct SimService {
    void *owner;
    struct SimServiceInfo *info;
    void *procThread;
    void *timerThread;
    void *procSema;
    void *procSema2;
    void *timerSema;
    int procRunning;
    int timerRunning;
    void *buf24;
    void *buf28;
    void *buf2c;
    void *buf30;
    void *buf34;
    void *buf38;
    void *buf3c;
    void *buf40;
    void *buf44;
    void *buf48;
    void *buf4c;
    int f50;
    int f54;
    struct SimService_Mutex mutex58;
    int f60;
    struct SimService_Mutex mutex64;
    int f6c;
    void *gcf70;
    void *gcf74;
    void *buf78;
    void *buf7c;
    void *codecMgr;
    const char *codec;
    char *name;
    char pad8c[0x6f8 - 0x8c];
    void *f6f8;
    int f6fc;
    struct EventMgr *eventMgr;
};

struct SimService_Call {
    const char *name;
    const char *a;
    const char *b;
    void (*cb)(void);
};

extern const char msg_calloc[] __asm__("s_0834d2a0");
extern const char codec_hex[] __asm__("s_0834ce50");
extern const char msg_cdParam[] __asm__("s_0834d2d4");
extern const char key_stringListSize[] __asm__("s_0834d308");
extern const char msg_cdGetInt[] __asm__("s_0834d318");
extern const char key_name[] __asm__("s_0834d364");
extern const char msg_cdGetString[] __asm__("s_0834d36c");
extern const char msg_cdCalloc[] __asm__("s_0834d3b4");
extern const char msg_cdStrcpy[] __asm__("s_0834d3f0");
extern const char msg_checkDef[] __asm__("s_0834d42c");
extern const char msg_eventMgr[] __asm__("s_0834d470");
extern const char msg_codecMgr[] __asm__("s_0834d4a8");
extern const char msg_mutexInit[] __asm__("s_0834d4ec");
extern const char msg_semaInit[] __asm__("s_0834d52c");
extern const char str_timerThread[] __asm__("s_0834d56c");
extern const char str_procThread[] __asm__("s_0834d578");
extern const char msg_threadInit[] __asm__("s_0834d590");
extern const char msg_rcCallListener[] __asm__("s_0834d5d0");
extern const char msg_rcCalloc[] __asm__("s_0834d618");
extern const char str_separator[] __asm__("s_0834d654");
extern const char msg_rcRespListener[] __asm__("s_0834d658");
extern const char msg_rcEvntListener[] __asm__("s_0834d6a4");
extern const char msg_regCallbacks[] __asm__("s_0834d6ec");
extern const char msg_threadCreate[] __asm__("s_0834d734");
extern const char str_dummyA[] __asm__("s_0834d0dc");
extern const char str_dummyB[] __asm__("s_0834cf50");
extern const void *simService_codecs[] __asm__("d_083b1910");
extern const struct SimService_Call simService_calls[] __asm__("d_083b1934");

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out) __asm__("FUN_080484d0");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int EventMgr_Init(struct EventMgr **m, void *owner) __asm__("FUN_0804759c");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int StarRec_PAL_MutexInit(struct SimService_Mutex *m) __asm__("FUN_08048380");
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int StarRec_PAL_ThreadInit(void **t, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, void (*func)(void), void *arg) __asm__("FUN_08048984");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
void sSimService_DummyCallback(void) __asm__("FUN_081562ac");
void sSimService_ResponseCallbck(void) __asm__("FUN_08156f60");
void sSimService_EventCallback(void) __asm__("FUN_08156d80");
void sSimService_TimerThread(void) __asm__("FUN_08154dc8");
void sSimService_SIMClntProcThrd(void) __asm__("FUN_08154d20");
int SimService_DeInit(struct SimService **pp) __asm__("FUN_08154634");

static __inline__ int sSimService_CheckDefValues(struct SimService *const s, void *const cfg)
{
    int ret = 0;
    int size = 0;
    char *value = 0;
    unsigned int len = 0;

    if (cfg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_cdParam);
        ret = 1;
    } else if (Config_GetInt(cfg, s->info->component, key_stringListSize, 0, 1, 1000, 30, &size) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_cdGetInt);
        ret = 1;
    } else if (ConfigMgr_GetValueStringDef(cfg, s->info->component, key_name, s->info->component, &value, &len) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_cdGetString);
        ret = 1;
    } else if ((s->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_cdCalloc);
        ret = 1;
    } else if (StarRec_PAL_strcpy(s->name, value) == 0) {
        CDispatcher_SendError2Router(s->owner, msg_cdStrcpy);
        ret = 1;
    }
    return ret;
}

static __inline__ int sSimService_RegCallbacks(struct SimService *s)
{
    int ret = 0;
    const struct SimService_Call *call;
    char *name;

    if (s == 0)
        ret = 1;
    else if (CDispatcher_AddCallMsgListener(s->owner, s->info->service, s->name, str_dummyA, str_dummyB, sSimService_DummyCallback, s) != 0) {
        CDispatcher_SendError2Router(s->owner, msg_rcCallListener);
        ret = 1;
    } else {
        call = simService_calls;
        while ((call->name != 0) & (ret == 0)) {
            if ((name = internStarRec_PAL_calloc(StarRec_PAL_strlen(s->name) + StarRec_PAL_strlen(call->name) + 2, 1)) == 0) {
                CDispatcher_SendError2Router(s->owner, msg_rcCalloc);
                ret = 1;
            } else {
                StarRec_PAL_strcpy(name, s->name);
                StarRec_PAL_strcat(name, str_separator);
                StarRec_PAL_strcat(name, call->name);
                if (CDispatcher_AddCallMsgListener(s->owner, s->info->service, name, call->a, call->b, call->cb, s) != 0) {
                    CDispatcher_SendError2Router(s->owner, msg_rcCallListener);
                    ret = 1;
                }
                internStarRec_PAL_free(name);
            }
            call++;
        }
    }
    if (ret == 0) {
        if (CDispatcher_AddRespMsgListenerSrc(s->owner, s->info->service, s->name, sSimService_ResponseCallbck, s) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcRespListener);
            ret = 1;
        }
    }
    if (ret == 0) {
        if (CDispatcher_AddEvntMsgListener(s->owner, s->info->service, s->name, sSimService_EventCallback, s) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_rcEvntListener);
            ret = 1;
        }
    }
    return ret;
}

int SimService_Init(struct SimService **pp, void *owner, void *cfg, struct SimServiceInfo *info) __asm__("FUN_08154834");

int SimService_Init(struct SimService **pp, void *owner, void *cfg, struct SimServiceInfo *info)
{
    int ret = 0;
    struct SimService *s = 0;
    struct SimService *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((s = internStarRec_PAL_calloc(1, sizeof(struct SimService)), m = s, s) == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc);
        ret = 1;
    } else {
        s->owner = owner;
        s->info = info;
        s->procThread = 0;
        s->timerThread = 0;
        s->procSema = 0;
        s->procSema2 = 0;
        s->timerSema = 0;
        s->procRunning = 0;
        s->timerRunning = 0;
        s->buf38 = 0;
        s->buf34 = 0;
        s->buf30 = 0;
        s->buf2c = 0;
        s->buf3c = 0;
        s->buf24 = 0;
        s->buf28 = 0;
        s->buf40 = 0;
        s->buf44 = 0;
        s->buf48 = 0;
        s->buf4c = 0;
        s->f50 = 0;
        s->f54 = 0;
        s->mutex58.count = 0;
        s->f60 = 1;
        s->mutex64.count = 0;
        s->f6c = 0;
        s->gcf70 = 0;
        s->gcf74 = 0;
        s->buf78 = 0;
        s->buf7c = 0;
        s->codecMgr = 0;
        s->codec = codec_hex;
        s->name = 0;
        s->f6fc = 0;
        s->f6f8 = 0;
        s->eventMgr = 0;
        if (sSimService_CheckDefValues(s, cfg) != 0) {
            CDispatcher_SendError2Router(owner, msg_checkDef);
            ret = 1;
        } else if (EventMgr_Init(&s->eventMgr, s->owner) != 0) {
            CDispatcher_SendError2Router(owner, msg_eventMgr);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit(&s->codecMgr, simService_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codecMgr);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&s->mutex58) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutexInit);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&s->mutex64) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutexInit);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&s->procSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_semaInit);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&s->procSema2, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_semaInit);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&s->timerSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_semaInit);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&s->timerThread, str_timerThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&s->procThread, str_procThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (sSimService_RegCallbacks(s) != 0) {
            CDispatcher_SendError2Router(owner, msg_regCallbacks);
            ret = 1;
        } else if (StarRec_PAL_ThreadCreate(s->timerThread, sSimService_TimerThread, s) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadCreate);
            ret = 1;
        } else {
            s->timerRunning = 1;
            if (StarRec_PAL_ThreadCreate(s->procThread, sSimService_SIMClntProcThrd, s) != 0) {
                CDispatcher_SendError2Router(owner, msg_threadCreate);
                ret = 1;
            } else {
                s->procRunning = 1;
                *pp = s;
            }
        }
        if (ret != 0)
            SimService_DeInit(&s);
    }
    return ret;
}
