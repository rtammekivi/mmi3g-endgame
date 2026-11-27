/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ModemInfo {
    const char *service;
    const char *component;
};

struct Modem {
    void *owner;
    struct ModemInfo *info;
    char name[64];
    void *strArray;
    const char *codecName;
    void *codecMgr;
    char pad54[0x98];
    void *thread;
    char padf0[4];
    void *sema;
    char padf8[0x1c];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_SemaInit(void *sema, int value) __asm__("FUN_08047120");
int StarRec_StrCodecMgrInit(void **mgr, void *codecs) __asm__("FUN_08047c48");
int Modem_RegisterCallbacks(struct Modem *m) __asm__("FUN_08164f00");
int Modem_DeInit(struct Modem **pp) __asm__("FUN_0815ec70");
int Modem_Init(struct Modem **pp, void *owner, void *cfg, struct ModemInfo *info) __asm__("FUN_0815ed2c");

extern const char msg_malloc[] __asm__("s_08350f4c");
extern const char str_codecHex[] __asm__("s_08350f00");
extern const char msg_service[] __asm__("s_08350f78");
extern const char msg_component[] __asm__("s_08350f9c");
extern const char msg_configMgr[] __asm__("s_08350fc4");
extern const char str_name[] __asm__("s_08351000");
extern const char msg_getName[] __asm__("s_08351008");
extern const char msg_nameLen[] __asm__("s_0835104c");
extern const char msg_checkDef[] __asm__("s_08351090");
extern const char msg_strArray[] __asm__("s_083510c0");
extern const char str_chatThread[] __asm__("s_083510f8");
extern const char msg_thread[] __asm__("s_08351104");
extern const char msg_sema[] __asm__("s_08351144");
extern const char msg_codec[] __asm__("s_08351180");
extern const char msg_callbacks[] __asm__("s_083511bc");
extern char d_083a0907[] __asm__("d_083a0907");

static __inline__ int sModem_CheckDefValues(struct Modem *m, void *cfg, const char *component)
{
    int ret = 0;
    char *value;
    unsigned int len = 0;

    value = 0;
    if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else if (ConfigMgr_GetValueStringDef(cfg, component, str_name, component, &value, &len) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getName);
    } else if (len > 63) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_nameLen);
    } else
        StarRec_PAL_strncpy(m->name, value, len);
    return ret;
}

int Modem_Init(struct Modem **pp, void *owner, void *cfg, struct ModemInfo *info)
{
    int ret = 0;
    struct Modem *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct Modem))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct Modem));
        m->info = info;
        m->codecName = str_codecHex;
        m->owner = owner;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sModem_CheckDefValues(m, cfg, info->component) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFStrArray_Init(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (StarRec_PAL_ThreadInit(&m->thread, str_chatThread, 3) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_thread);
        } else if (StarRec_PAL_SemaInit(&m->sema, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sema);
        } else if (StarRec_StrCodecMgrInit(&m->codecMgr, d_083a0907 + 0x1114d) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_codec);
        } else if (Modem_RegisterCallbacks(m) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_callbacks);
        } else
            *pp = m;
        if (ret == 1)
            Modem_DeInit(pp);
    }
    return ret;
}
