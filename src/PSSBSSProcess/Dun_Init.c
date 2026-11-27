/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DunInfo {
    const char *service;
    const char *component;
};

struct Dun {
    void *owner;
    struct DunInfo *info;
    char name[64];
    void *strArray;
    const char *codecName;
    void *codecMgr;
    char pad54[0x140];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int StarRec_StrCodecMgrInit(void **mgr, void *codecs) __asm__("FUN_08047c48");
int Dun_RegisterCallbacks(struct Dun *m) __asm__("FUN_08166640");
int Dun_DeInit(struct Dun **pp) __asm__("FUN_0815ef2c");
int Dun_Init(struct Dun **pp, void *owner, void *cfg, struct DunInfo *info) __asm__("FUN_0815ef8c");

extern const char msg_malloc[] __asm__("s_08351244");
extern const char str_codecHex[] __asm__("s_083511f8");
extern const char msg_service[] __asm__("s_08351270");
extern const char msg_component[] __asm__("s_08351294");
extern const char msg_configMgr[] __asm__("s_083512b8");
extern const char str_name[] __asm__("s_083512f0");
extern const char msg_getName[] __asm__("s_083512f8");
extern const char msg_nameLen[] __asm__("s_0835133c");
extern const char msg_checkDef[] __asm__("s_0835137c");
extern const char msg_strArray[] __asm__("s_083513a8");
extern const char msg_codec[] __asm__("s_083513e0");
extern const char msg_callbacks[] __asm__("s_08351418");
extern char d_083a0907[] __asm__("d_083a0907");

static __inline__ int sDun_CheckDefValues(struct Dun *m, void *cfg, const char *component)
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

int Dun_Init(struct Dun **pp, void *owner, void *cfg, struct DunInfo *info)
{
    int ret = 0;
    struct Dun *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct Dun))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct Dun));
        m->info = info;
        m->codecName = str_codecHex;
        m->owner = owner;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sDun_CheckDefValues(m, cfg, info->component) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFStrArray_Init(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (StarRec_StrCodecMgrInit(&m->codecMgr, d_083a0907 + 0x11171) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_codec);
        } else if (Dun_RegisterCallbacks(m) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_callbacks);
        } else
            *pp = m;
        if (ret == 1)
            Dun_DeInit(pp);
    }
    return ret;
}
