/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphoneCfg {
    int f0;
    int enabled;
    int len;
};

struct GPhoneSrvRev {
    unsigned int version;
    int agFeatures;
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

struct AppleIphone {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x94 - 0xc];
    unsigned char flags[0xa0 - 0x94];
    char task[0xbc - 0xa0];
    char tasks[0x24c - 0xbc];
    char job[0x2d0 - 0x24c];
    char job1[0x330 - 0x2d0];
    char job2[0x390 - 0x330];
    char f390[0x3c8 - 0x390];
    char f3c8[0x440 - 0x3c8];
    char ind[0x564 - 0x440];
    char ring[0x5b0 - 0x564];
    char clip[0x70c - 0x5b0];
    char f70c[0x868 - 0x70c];
    char cnum[0x888 - 0x868];
    char cops[0x8c4 - 0x888];
    char at[0x900 - 0x8c4];
    char f900[0x938 - 0x900];
    char f938[0x970 - 0x938];
    char slc[0x9d4 - 0x970];
    char info[0xa24 - 0x9d4];
    char pb[0xb88 - 0xa24];
    char fb88[0xbc0 - 0xb88];
    char fbc0[0xbe8 - 0xbc0];
    char fbe8[0xbf8 - 0xbe8];
};

extern char s_iphone[] __asm__("s_08359ed4");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int AppleIphone_Poll() __asm__("FUN_0819c6b8");
void AppleIphone_PollCalls() __asm__("FUN_0819c6cc");
int AppleIphone_GetPollDelay() __asm__("FUN_0819c924");
int FUN_081a234c(void *p, void *timer, void (*cb)(), void *d, unsigned char *flags) __asm__("FUN_081a234c");
int GPhoneCops_InitNumeric(void *c, unsigned char *flags, void *list, unsigned int delay, int timeout, unsigned int retry) __asm__("FUN_081a2bbc");
int GPhoneAtReq_Init(void *at, void *timer, int (*cb)(), void *ctx) __asm__("FUN_08167ba4");
int GPhoneCnum_Init(void *n, struct GPhoneSrv *srv, void *job) __asm__("FUN_081a6044");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a6854(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a6854");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2b50");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a36f8");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int FUN_081a281c(void *p) __asm__("FUN_081a281c");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void AppleIphone_IndCall() __asm__("FUN_0819c27c");
void AppleIphone_IndCallSetup() __asm__("FUN_0819c298");
void AppleIphone_IndCallHeld() __asm__("FUN_0819c2b4");
void AppleIphone_IndRoam() __asm__("FUN_0819c2d0");
void AppleIphone_IndService() __asm__("FUN_0819c354");
void AppleIphone_IndSignal() __asm__("FUN_0819c3e0");
void AppleIphone_IndBattChg() __asm__("FUN_0819c468");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void AppleIphone_SlcDone() __asm__("FUN_0819c5e8");

int AppleIphone_Create(struct AppleIphone *h, struct GPhoneSrv *srv, struct AppleIphoneCfg *cfg) __asm__("FUN_0819e78c");

int AppleIphone_Create(struct AppleIphone *d, struct GPhoneSrv *srv, struct AppleIphoneCfg *cfg)
{
    struct AppleIphone *h = d;
    int ret = 0;
    int mask;
    int hf;

    if (h == 0)
        return -9999;
    if (h->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(h, 0, sizeof *h);
        h->srv = srv;
        if (cfg->enabled > 0)
            h->len = cfg->len;
        else
            ret = -500;
        if (GPhoneTask_Init(h->task, h->tasks, 20, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(h->job, h->task);
        GPhoneJob_Init(h->job1, h->task);
        GPhoneJob_Init(h->job2, h->task);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        FUN_081a6854(h->f390, h->flags, h->task, 0x0fffffff, 10, 3000);
        if (FUN_081a1c74(h->f3c8, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, h->task, AppleIphone_Poll, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->ring, h->task, AppleIphone_PollCalls, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if (FUN_081a281c(h->f70c) != 0)
            ret = -520;
        if (GPhoneCops_InitNumeric(h->cops, h->flags, h->task, 0x0fffffff, 101, 3000) != 0)
            ret = -521;
        if (GPhoneAtReq_Init(h->at, h->task, AppleIphone_GetPollDelay, h) != 0)
            ret = -521;
        if (FUN_081a3430(h->f900, h->flags, h->task, 0x0fffffff, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->f938, h->flags, h->task, 0x0fffffff, 10, 3000) != 0)
            ret = -523;
        if (GPhoneCnum_Init(h->cnum, h->srv, h->job) != 0)
            ret = -520;
        if (GPhoneSlc_Init(h->slc, h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->fb88, h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->fbc0, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->fbe8, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, AppleIphone_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, AppleIphone_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 2, AppleIphone_IndCallHeld);
        GPhoneInd_SetCallback(h->ind, 8, AppleIphone_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, AppleIphone_IndService);
        GPhoneInd_SetCallback(h->ind, 3, AppleIphone_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, AppleIphone_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_iphone, 1, 3, 15) != 0)
            ret = -525;
        h->open = 1;
        mask = GPhoneSrv_GetType(h->srv)->f10
            + (GPhoneSrv_GetType(h->srv)->f14 << 1)
            + (GPhoneSrv_GetType(h->srv)->f18 << 2)
            + (GPhoneSrv_GetType(h->srv)->f1c << 3)
            + (GPhoneSrv_GetType(h->srv)->f20 << 4)
            + (GPhoneSrv_GetType(h->srv)->f24 << 5)
            + (GPhoneSrv_GetType(h->srv)->f28 << 6);
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104)
            hf = ~mask & 103;
        else
            hf = ~mask & 7;
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->agFeatures, AppleIphone_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
