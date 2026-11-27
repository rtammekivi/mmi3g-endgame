/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdevInfo {
    const char *service;
    const char *component;
};

struct TTYdev {
    void *owner;
    struct TTYdevInfo *info;
    void *thread;
    char pad0c[8];
    int f14;
    char pad18[0x90];
    void *sysCallMgr;
    void *codecMgr;
    void *phoneCtrl;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int CDispatcher_AddMsgSource(void *owner, const char *service, const char *component) __asm__("FUN_08048b98");
int CDispatcher_AddRespMsgListenerSrc(void *owner, const char *service, const char *component, void *cb, void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddEvntMsgListener(void *owner, const char *service, const char *component, void *cb, void *ctx) __asm__("FUN_080473a4");
int StarRec_StrCodecMgrInit(void **mgr, void *codecs) __asm__("FUN_08047c48");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int TTYdev_PhoneCtrlInit(void **pc, void *owner, void *sysCallMgr, const char *component) __asm__("FUN_081600b4");
int sTTYdev_RespMsgCallback(struct TTYdev *t, void *msg) __asm__("FUN_0815f15c");
int sTTYdev_EvntMsgCallback(struct TTYdev *t, void *msg) __asm__("FUN_0815f19c");
int TTYdev_Init(struct TTYdev **pp, void *owner, void *cfg, struct TTYdevInfo *info) __asm__("FUN_0815f1f0");

extern const char str_dispatcherThread[] __asm__("s_08351458");
extern char d_083a0907[] __asm__("d_083a0907");

int TTYdev_Init(struct TTYdev **pp, void *owner, void *cfg, struct TTYdevInfo *info)
{
    struct TTYdev *t;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        return 1;
    t = internStarRec_PAL_calloc(1, sizeof(struct TTYdev));
    if (t == 0)
        return 1;
    t->owner = owner;
    t->info = info;
    t->f14 = 0;
    if (StarRec_PAL_ThreadInit(&t->thread, str_dispatcherThread, 3) != 0)
        return 1;
    if (CDispatcher_AddMsgSource(owner, t->info->service, t->info->component) != 0)
        return 1;
    if (CDispatcher_AddRespMsgListenerSrc(owner, t->info->service, t->info->component, sTTYdev_RespMsgCallback, t) != 0)
        return 1;
    if (CDispatcher_AddEvntMsgListener(owner, t->info->service, t->info->component, sTTYdev_EvntMsgCallback, t) != 0)
        return 1;
    if (StarRec_StrCodecMgrInit(&t->codecMgr, d_083a0907 + 0x11195) != 0)
        return 1;
    if (SysCallMgr_Init(&t->sysCallMgr, owner, 10, 1000, 1) != 0)
        return 1;
    if (TTYdev_PhoneCtrlInit(&t->phoneCtrl, t->owner, t->sysCallMgr, t->info->component) == 0)
        return 1;
    *pp = t;
    return 0;
}
