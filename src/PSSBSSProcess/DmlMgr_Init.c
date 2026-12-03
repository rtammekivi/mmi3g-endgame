/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlMgrInfo {
    const char *service;
    const char *component;
};

struct DmlMgrSeEntry {
    char data[658];
};

struct DmlMgr {
    void *owner;
    struct DmlMgrInfo *info;
    struct DmlMgrDeviceList *devList;
    struct DmlMgrSeEntry *seEntries;
    void *sysCallMgr;
    void *gcfMsgMgr;
    char seAddr[18];
    char pad2a[0x2c - 0x2a];
    unsigned int seCount;
    char *path;
    unsigned int maxEntries;
    int sysMgrInitCallId;
    unsigned int seMax;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, void *out)
    __asm__("FUN_080484d0");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int DmlMgr_RegisterCallbacks(struct DmlMgr *m) __asm__("FUN_0804b9cc");
int DmlMgr_DeInit(struct DmlMgr **pp) __asm__("FUN_08049830");

extern struct DmlMgrDevice dml_unknownDevice __asm__("d_083d37b0");

extern const char msg_malloc[] __asm__("s_0823f17c");
extern const char str_empty[] __asm__("d_0823f1a8");
extern const char str_undefined[] __asm__("s_0823f1ac");
extern const char str_vendor[] __asm__("s_0823f1b8");
extern const char str_model[] __asm__("s_0823f1d0");
extern const char str_version[] __asm__("s_0823f1e4");
extern const char msg_service[] __asm__("s_0823f1fc");
extern const char msg_component[] __asm__("s_0823f224");
extern const char msg_configMgr[] __asm__("s_0823f24c");
extern const char key_maxEntries[] __asm__("s_0823f288");
extern const char msg_getMaxEntries[] __asm__("s_0823f29c");
extern const char key_filename[] __asm__("s_0823f300");
extern const char str_defFilename[] __asm__("s_0823f314");
extern const char msg_getFilename[] __asm__("s_0823f31c");
extern const char key_initCallId[] __asm__("s_0823f378");
extern const char msg_getInitCallId[] __asm__("s_0823f394");
extern const char key_retry[] __asm__("s_0823f3fc");
extern const char msg_getRetry[] __asm__("s_0823f418");
extern const char msg_checkDef[] __asm__("s_0823f47c");
extern const char str_msgMgrThread[] __asm__("s_0823f4b0");
extern const char msg_gcfMsgMgr[] __asm__("s_0823f4c8");
extern const char msg_callbacks[] __asm__("s_0823f4f4");
extern const char msg_sysCallMgr[] __asm__("s_0823f52c");
extern const char msg_listCreate[] __asm__("s_0823f568");
extern const char msg_listLoad[] __asm__("s_0823f5a0");
extern const char msg_calloc[] __asm__("s_0823f5e4");

int DmlMgr_Init(struct DmlMgr **pp, void *owner, void *cfg, struct DmlMgrInfo *info) __asm__("FUN_08049924");

static __inline__ int sDmlMgr_CheckDefValues(struct DmlMgr *m, void *cfg)
{
    int ret = 0;
    int maxEntries;
    char *value;
    unsigned int len;
    int retry;

    value = 0;
    maxEntries = 0;
    len = 0;
    retry = 0;
    if (cfg == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_configMgr);
    } else {
        if (Config_GetInt(cfg, m->info->component, key_maxEntries, 0, 1, 0x200, 16, &maxEntries) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getMaxEntries);
        } else
            m->maxEntries = maxEntries;
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_filename, str_defFilename, &value, &len) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getFilename);
        } else
            m->path = value;
        if (Config_GetInt(cfg, m->info->component, key_initCallId, 0, 1, 0x7fffffff, 500, &m->sysMgrInitCallId)
            != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getInitCallId);
        }
        if (Config_GetInt(cfg, m->info->component, key_retry, 0, 0, 0x7fffffff, 0, &retry) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getRetry);
        } else
            m->seMax = retry;
    }
    return ret;
}

int DmlMgr_Init(struct DmlMgr **pp, void *owner, void *cfg, struct DmlMgrInfo *info)
{
    int ret = 0;
    struct DmlMgr *m;
    unsigned int i;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_malloc(sizeof(struct DmlMgr))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        StarRec_PAL_memset(m, 0, sizeof(struct DmlMgr));
        m->info = info;
        m->owner = owner;
        m->devList = 0;
        m->seEntries = 0;
        m->path = 0;
        m->sysMgrInitCallId = 0;
        m->seCount = 0;
        StarRec_PAL_strcpy(m->seAddr, str_empty);
        dml_unknownDevice.addr[0] = 0;
        dml_unknownDevice.age = -1;
        dml_unknownDevice.nModels = 1;
        StarRec_PAL_strcpy(dml_unknownDevice.models[0].name, str_undefined);
        StarRec_PAL_strcpy(dml_unknownDevice.models[0].info.vendor, str_vendor);
        StarRec_PAL_strcpy(dml_unknownDevice.models[0].info.model, str_model);
        StarRec_PAL_strcpy(dml_unknownDevice.models[0].info.version, str_version);
        dml_unknownDevice.nServices = 0;
        if (m->info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (m->info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sDmlMgr_CheckDefValues(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_checkDef);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, 10, str_msgMgrThread, 3) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr);
        } else if (DmlMgr_RegisterCallbacks(m) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_callbacks);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, m->sysMgrInitCallId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
        } else if (DmlMgrDeviceList_Create(&m->devList, m->maxEntries) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_listCreate);
        } else if (DmlMgrDeviceList_Load(m->devList, m->path) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_listLoad);
        } else if ((m->seEntries = internStarRec_PAL_calloc(m->maxEntries, sizeof(struct DmlMgrSeEntry))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_calloc);
        } else {
            for (i = 0; i < m->maxEntries; i++)
                StarRec_PAL_memset(&m->seEntries[i], 0, sizeof(struct DmlMgrSeEntry));
            *pp = m;
        }
        if (ret != 0)
            DmlMgr_DeInit(pp);
    }
    return ret;
}
