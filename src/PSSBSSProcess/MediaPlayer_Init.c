/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayerInfo {
    const char *service;
    const char *component;
};

struct MediaPlayer {
    void *owner;
    struct MediaPlayerInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    int queueSize;
    void *eventMgr;
    char name[0x58 - 0x18];
    int type;
    char pad5c[0x100 - 0x5c];
    void *strArray;
    char pad104[0x218 - 0x104];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out) __asm__("FUN_080484d0");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int MPlayer_MediaType_fromStr(const char *s, int *out) __asm__("FUN_081fd320");
int MediaPlayer_RegisterCallbacks(struct MediaPlayer *m) __asm__("FUN_081fd358");
int MediaPlayer_DeInit(struct MediaPlayer **pp) __asm__("FUN_081fcd5c");
int MediaPlayer_Init(struct MediaPlayer **pp, void *owner, void *cfg, struct MediaPlayerInfo *info) __asm__("FUN_081fce50");

extern const char msg_malloc[] __asm__("s_0838abc4");
extern const char msg_service[] __asm__("s_0838abf8");
extern const char msg_component[] __asm__("s_0838ac24");
extern const char msg_configMgr[] __asm__("s_0838ac50");
extern const char key_name[] __asm__("s_0838ac90");
extern const char msg_getName[] __asm__("s_0838ac98");
extern const char msg_nameLen[] __asm__("s_0838ace4");
extern const char key_type[] __asm__("s_0838ad34");
extern const char str_btPlayer[] __asm__("s_0838ad3c");
extern const char msg_getType[] __asm__("s_0838ad54");
extern const char msg_typeId[] __asm__("s_0838ada0");
extern const char key_queueSize[] __asm__("s_0838adf4");
extern const char msg_getQueueSize[] __asm__("s_0838ae08");
extern const char msg_checkDef[] __asm__("s_0838ae68");
extern const char str_msgMgrThread[] __asm__("s_0838aea0");
extern const char msg_gcfMsgMgr[] __asm__("s_0838aebc");
extern const char msg_sysCallMgr[] __asm__("s_0838aeec");
extern const char msg_eventMgr[] __asm__("s_0838af28");
extern const char msg_strArray[] __asm__("s_0838af64");
extern const char msg_callbacks[] __asm__("s_0838afa4");

static __inline__ int sMediaPlayer_CheckDefValues(struct MediaPlayer *m, void *cfg)
{
    int ret = 0;
    char *value;
    unsigned int len;
    int val;

    len = 0;
    value = 0;
    val = 0;
    if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_name, m->info->component, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getName);
        } else if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameLen);
        } else
            StarRec_PAL_strncpy(m->name, value, len);
        if (ret == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_type, str_btPlayer, &value, &len) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_getType);
            } else if (MPlayer_MediaType_fromStr(value, &m->type) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_typeId);
            }
        }
        if (Config_GetInt(cfg, m->info->component, key_queueSize, 0, 1, 0x1000, 64, &val) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getQueueSize);
        } else
            m->queueSize = val;
    }
    return ret;
}

int MediaPlayer_Init(struct MediaPlayer **pp, void *owner, void *cfg, struct MediaPlayerInfo *info)
{
    int ret = 0;
    struct MediaPlayer *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct MediaPlayer))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct MediaPlayer));
        m->info = info;
        m->owner = owner;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sMediaPlayer_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->queueSize, str_msgMgrThread, 3) != 0) {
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
        } else if (MediaPlayer_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_callbacks);
        } else
            *pp = m;
        if (ret != 0)
            MediaPlayer_DeInit(pp);
    }
    return ret;
}
