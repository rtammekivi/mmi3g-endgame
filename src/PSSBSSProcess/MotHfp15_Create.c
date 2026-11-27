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

struct MotHfp15Cfg {
    int f0;
    int count;
    int f8;
};

struct MotHfp15 {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int f8;
    char padc[0x94 - 0xc];
    unsigned char flags[0xa0 - 0x94];
    struct GPhoneTaskList task;
    struct GPhoneTask tasks[20];
    char job[0x2d0 - 0x24c];
    char job2[0x33c - 0x2d0];
    char job3[0x3a0 - 0x33c];
    char f3a0[0x3d8 - 0x3a0];
    char f3d8[0x450 - 0x3d8];
    char ind[0x574 - 0x450];
    char ring[0x5c0 - 0x574];
    char f5c0[0x71c - 0x5c0];
    char f71c[0x878 - 0x71c];
    char f878[0x898 - 0x878];
    char cops[0x8d4 - 0x898];
    char at[0x910 - 0x8d4];
    char f910[0x948 - 0x910];
    char csq[0x980 - 0x948];
    char slc[0x9e4 - 0x980];
    char info[0xa34 - 0x9e4];
    char pb[0xb98 - 0xa34];
    char fb98[0xbd0 - 0xb98];
    char fbd0[0xbf8 - 0xbd0];
    char fbf8[0xc08 - 0xbf8];
};

extern char s_model[] __asm__("s_083592c8");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_QueryState(void *j, int *state) __asm__("FUN_0816740c");
int GPhoneJob_SetState(void *j, int state) __asm__("FUN_08167426");
int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a6854(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a6854");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int a, void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081a234c");
void FUN_08193400() __asm__("FUN_08193400");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a281c(void *p) __asm__("FUN_081a281c");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2bbc");
int GPhoneAtReq_Init(void *at, void *list, void (*cb)(), void *ctx) __asm__("FUN_08167ba4");
void MotHfp15_GetPollDelay() __asm__("FUN_081939cc");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a36f8");
int FUN_081a6044(void *p, struct GPhoneSrv *srv, void *job) __asm__("FUN_081a6044");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, int b, int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void MotHfp15_IndCall() __asm__("FUN_08192fc4");
void MotHfp15_IndCallSetup() __asm__("FUN_08192fe0");
void MotHfp15_IndCallHeld() __asm__("FUN_08192ffc");
void MotHfp15_IndRoam() __asm__("FUN_08193018");
void MotHfp15_IndService() __asm__("FUN_0819309c");
void MotHfp15_IndSignal() __asm__("FUN_08193128");
void MotHfp15_IndBattChg() __asm__("FUN_081931b0");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx,
                    unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void MotHfp15_SlcDone() __asm__("FUN_08193330");

int MotHfp15_Create(struct MotHfp15 *d, struct GPhoneSrv *srv, struct MotHfp15Cfg *cfg) __asm__("FUN_08195a7c");

int MotHfp15_Create(struct MotHfp15 *d, struct GPhoneSrv *srv, struct MotHfp15Cfg *cfg)
{
    struct MotHfp15 *h = d;
    int ret = 0;
    int feat;
    int hf;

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
        GPhoneJob_Init(h->job3, &h->task);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        FUN_081a6854(h->f3a0, h->flags, &h->task, 30000, 10, 3000);
        if (FUN_081a1c74(h->f3d8, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, &h->task, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->ring, &h->task, FUN_08193400, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->f5c0) != 0)
            ret = -520;
        if (FUN_081a281c(h->f71c) != 0)
            ret = -520;
        if (FUN_081a2bbc(h->cops, h->flags, &h->task, 60000, 101, 3000) != 0)
            ret = -521;
        if (GPhoneAtReq_Init(h->at, &h->task, MotHfp15_GetPollDelay, h) != 0)
            ret = -521;
        if (FUN_081a3430(h->f910, h->flags, &h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->csq, h->flags, &h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (FUN_081a6044(h->f878, h->srv, h->job) != 0)
            ret = -520;
        if (GPhoneSlc_Init(h->slc, &h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, &h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, &h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->fb98, &h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->fbd0, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->fbf8, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, MotHfp15_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, MotHfp15_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 2, MotHfp15_IndCallHeld);
        GPhoneInd_SetCallback(h->ind, 8, MotHfp15_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, MotHfp15_IndService);
        GPhoneInd_SetCallback(h->ind, 3, MotHfp15_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, MotHfp15_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_model, 2, 4, 18) != 0)
            ret = -525;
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->features, MotHfp15_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
