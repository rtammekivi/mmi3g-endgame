/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneTask {
    int id;
    unsigned int arg;
    unsigned int arg2;
    unsigned int timeout;
    unsigned int deadline;
};

struct GPhoneTaskList {
    struct GPhoneTask *tasks;
    int count;
    int current;
    int (*getState)(int id, int *state);
    int (*notify)(int id, int event);
    unsigned int deadline;
    int pending;
};

struct GPhoneSrvType {
    char pad0[0x10];
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
};

struct GPhoneRev {
    unsigned int version;
    int features;
};

struct Hfp15Cfg {
    int f0;
    int count;
    int f8;
};

struct Hfp15 {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int f8;
    char padc[0x94 - 0xc];
    unsigned char flags[0x9c - 0x94];
    struct GPhoneTaskList task;
    struct GPhoneTask tasks[20];
    char job[0x4d0 - 0x248];
    char job2[0x514 - 0x4d0];
    char f514[0x58c - 0x514];
    char ind[0x6b0 - 0x58c];
    char ring[0x6fc - 0x6b0];
    char cops[0x738 - 0x6fc];
    char at[0x774 - 0x738];
    char f774[0x7ac - 0x774];
    char csq[0x7e4 - 0x7ac];
    char slc[0x848 - 0x7e4];
    char info[0x898 - 0x848];
    char pb[0x9fc - 0x898];
    char f9fc[0xa34 - 0x9fc];
    char fa34[0xa5c - 0xa34];
    char fa5c[0xa68 - 0xa5c];
    char sms[0xd34 - 0xa68];
};

typedef void (*GPhoneIndCb)(void);

extern char s_model[] __asm__("s_083586a8");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
int GPhoneJob_QueryState(void *j, int *state) __asm__("FUN_0816740c");
int GPhoneJob_SetState(void *j, int state) __asm__("FUN_08167426");
int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int a, void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081a234c");
void FUN_0818b848() __asm__("FUN_0818b848");
struct GPhoneRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2b50");
int GPhoneAtReq_Init(void *at, void *list, void (*cb)(), void *ctx) __asm__("FUN_08167ba4");
void FUN_0818ba5c() __asm__("FUN_0818ba5c");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a36f8");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, int b, int c, int d) __asm__("FUN_081a3944");
int FUN_081a6a84(void *p, struct GPhoneSrv *srv, void *job, int a, struct GPhoneTaskList l, int b, int c) __asm__("FUN_081a6a84");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void FUN_0818b430() __asm__("FUN_0818b430");
void FUN_0818b44c() __asm__("FUN_0818b44c");
void FUN_0818b468() __asm__("FUN_0818b468");
void FUN_0818b484() __asm__("FUN_0818b484");
void FUN_0818b4a0() __asm__("FUN_0818b4a0");
void FUN_0818b528() __asm__("FUN_0818b528");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx,
                    unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void FUN_0818b780() __asm__("FUN_0818b780");

int Hfp15_Create(struct Hfp15 *d, struct GPhoneSrv *srv, struct Hfp15Cfg *cfg) __asm__("FUN_0818d580");

int Hfp15_Create(struct Hfp15 *d, struct GPhoneSrv *srv, struct Hfp15Cfg *cfg)
{
    struct Hfp15 *h = d;
    int ret = 0;
    int feat;
    int hf;
    int r;

    if (h == 0)
        return -9999;
    if (h->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(h, 0, sizeof(*h));
        h->srv = srv;
        if (cfg->count > 0)
            h->f8 = cfg->f8;
        else
            ret = -500;
        if (GPhoneTask_Init(&h->task, h->tasks, 20, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(h->job, &h->task);
        GPhoneJob_Init(h->job2, &h->task);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -502;
        if (FUN_081a1c74(h->f514, h->srv, h->job, h->flags) != 0)
            ret = -503;
        if (GPhoneInd_Init(h->ind, &h->task, 0, h, h->flags) != 0)
            ret = -504;
        if (FUN_081a234c(h->ring, &h->task, FUN_0818b848, h, h->flags) != 0)
            ret = -505;
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104)
            r = FUN_081a2bbc(h->cops, h->flags, &h->task, 60000, 101, 3000);
        else
            r = FUN_081a2b50(h->cops, h->flags, &h->task, 60000, 101, 3000);
        if (r != 0)
            ret = -506;
        if (GPhoneAtReq_Init(h->at, &h->task, FUN_0818ba5c, h) != 0)
            ret = -507;
        if (FUN_081a3430(h->f774, h->flags, &h->task, 60000, 100, 3000) != 0)
            ret = -508;
        if (FUN_081a36f8(h->csq, h->flags, &h->task, 30000, 10, 3000) != 0)
            ret = -509;
        if (GPhoneSlc_Init(h->slc, &h->task, h->flags, h->ind) != 0)
            ret = -510;
        if (FUN_081a5968(h->info, &h->task, h->srv, h->flags) != 0)
            ret = -511;
        if (FUN_081a3944(h->pb, &h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -512;
        if (FUN_081a6a84(h->sms, h->srv, h->job, 0, h->task, h->f8, 2) != 0)
            ret = -513;
        if (FUN_081a5818(h->f9fc, &h->task) != 0)
            ret = -514;
        if (FUN_081a5674(h->fa34, h->srv, h->job, 50, 3000) != 0)
            ret = -515;
        if (FUN_081a6708(h->fa5c, h->flags, h->srv) != 0)
            ret = -516;
        GPhoneInd_SetCallback(h->ind, 0, FUN_0818b430);
        GPhoneInd_SetCallback(h->ind, 8, FUN_0818b468);
        GPhoneInd_SetCallback(h->ind, 7, FUN_0818b484);
        GPhoneInd_SetCallback(h->ind, 3, FUN_0818b4a0);
        GPhoneInd_SetCallback(h->ind, 10, FUN_0818b528);
        GPhoneInd_SetCallback(h->ind, 1, FUN_0818b44c);
        if (GPhoneSrv_SetNumber(h->srv, s_model, 3, 3, 14) != 0)
            ret = -517;
        h->open = 1;
        feat = GPhoneSrv_GetType(h->srv)->f10
             + (GPhoneSrv_GetType(h->srv)->f14 << 1)
             + (GPhoneSrv_GetType(h->srv)->f18 << 2)
             + (GPhoneSrv_GetType(h->srv)->f1c << 3)
             + (GPhoneSrv_GetType(h->srv)->f20 << 4)
             + (GPhoneSrv_GetType(h->srv)->f24 << 5)
             + (GPhoneSrv_GetType(h->srv)->f28 << 6);
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104)
            hf = ~feat & 0x67;
        else
            hf = ~feat & 7;
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->features, FUN_0818b780, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -518;
    }
    return ret;
}
