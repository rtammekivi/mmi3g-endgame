/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRmInfo {
    const char *service;
    const char *component;
};

struct MediaRm {
    void *owner;
    struct MediaRmInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    int queueSize;
    void *eventMgr;
    char name[0x80];
    char mediaName[0x80];
    char deviceName[0x80];
    char devicePath[0x80];
    char pad218[0x218 - 0x198 - 0x80];
    int f218;
    int f21c;
    char pad220[4];
    void *strArray;
    int prio;
    char pad22c[4];
    int ringIdx;
    char pad234[0x244 - 0x234];
    int writer;
    char pad248[0x278 - 0x248];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value, unsigned int *len) __asm__("FUN_08048000");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out) __asm__("FUN_080484d0");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int MediaRm_RegisterCallbacks(struct MediaRm *m) __asm__("FUN_081ffda8");
int MediaRm_ResMgr_Init(struct MediaRm *m) __asm__("FUN_081ffa94");
int MediaRm_DeInit(struct MediaRm **pp) __asm__("FUN_081fe6c4");
int MediaRm_Init(struct MediaRm **pp, void *owner, void *cfg, struct MediaRmInfo *info) __asm__("FUN_081fe7dc");

extern const char msg_malloc[] __asm__("s_0838dfbc");
extern const char msg_service[] __asm__("s_0838dfec");
extern const char msg_component[] __asm__("s_0838e014");
extern const char msg_configMgr[] __asm__("s_0838e03c");
extern const char key_name[] __asm__("s_0838e078");
extern const char msg_getName[] __asm__("s_0838e080");
extern const char msg_nameLen[] __asm__("s_0838e0c8");
extern const char key_mediaName[] __asm__("s_0838e0f4");
extern const char msg_getMediaName[] __asm__("s_0838e100");
extern const char msg_mediaNameLen[] __asm__("s_0838e14c");
extern const char str_btPlayer[] __asm__("s_0838e17c");
extern const char key_type[] __asm__("s_0838e194");
extern const char msg_getType[] __asm__("s_0838e19c");
extern const char key_deviceName[] __asm__("s_0838e1e4");
extern const char msg_getDeviceName[] __asm__("s_0838e1f0");
extern const char msg_deviceNameLen[] __asm__("s_0838e23c");
extern const char key_devicePath[] __asm__("s_0838e26c");
extern const char str_devWms[] __asm__("s_0838e278");
extern const char msg_getDevicePath[] __asm__("s_0838e284");
extern const char msg_devicePathLen[] __asm__("s_0838e2d0");
extern const char key_streamingDevice[] __asm__("s_0838e300");
extern const char msg_getStreamingDevice[] __asm__("s_0838e310");
extern const char key_queueSize[] __asm__("s_0838e368");
extern const char msg_getQueueSize[] __asm__("s_0838e37c");
extern const char msg_checkDef[] __asm__("s_0838e3d8");
extern const char str_msgMgrThread[] __asm__("s_0838e40c");
extern const char msg_gcfMsgMgr[] __asm__("s_0838e424");
extern const char msg_sysCallMgr[] __asm__("s_0838e450");
extern const char msg_eventMgr[] __asm__("s_0838e488");
extern const char msg_strArray[] __asm__("s_0838e4c0");
extern const char msg_callbacks[] __asm__("s_0838e4fc");
extern const char msg_resMgr[] __asm__("s_0838e530");

static __inline__ int sMediaRm_CheckDefValues(struct MediaRm *m, void *cfg)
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
        } else if (len > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameLen);
        } else
            StarRec_PAL_strncpy(m->name, value, len);
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_mediaName, m->info->component, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getMediaName);
        } else if (len > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mediaNameLen);
        } else
            StarRec_PAL_strncpy(m->mediaName, value, len);
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_type, str_btPlayer, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getType);
        } else if (StarRec_PAL_strcmp(value, str_btPlayer) == 0)
            m->writer = 0;
        else
            m->writer = 1;
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_deviceName, m->info->component, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getDeviceName);
        } else if (len > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deviceNameLen);
        } else
            StarRec_PAL_strncpy(m->deviceName, value, len);
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_devicePath, str_devWms, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getDevicePath);
        } else if (len > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_devicePathLen);
        } else
            StarRec_PAL_strncpy(m->devicePath, value, len);
        if (Config_GetInt(cfg, m->info->component, key_streamingDevice, 0, 0, 15, 0, &val) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getStreamingDevice);
        } else
            m->ringIdx = val;
        if (Config_GetInt(cfg, m->info->component, key_queueSize, 0, 1, 0x1000, 64, &val) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getQueueSize);
        } else
            m->queueSize = val;
    }
    return ret;
}

int MediaRm_Init(struct MediaRm **pp, void *owner, void *cfg, struct MediaRmInfo *info)
{
    int ret = 0;
    struct MediaRm *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct MediaRm))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct MediaRm));
        m->info = info;
        m->owner = owner;
        m->prio = 3;
        m->f21c = 0;
        m->f218 = 0;
        if (info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sMediaRm_CheckDefValues(m, cfg) != 0) {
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
        } else if (MediaRm_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_callbacks);
        } else if (MediaRm_ResMgr_Init(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_resMgr);
        } else
            *pp = m;
        if (ret != 0)
            MediaRm_DeInit(pp);
    }
    return ret;
}
