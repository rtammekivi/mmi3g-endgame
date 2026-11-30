/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct IphoneCfg {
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

struct Iphone {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x94 - 0xc];
    unsigned char flags[0x9c - 0x94];
    char task[0xb8 - 0x9c];
    char tasks[0x248 - 0xb8];
    char job[0x320 - 0x248];
    char job1[0x35c - 0x320];
    char f35c[0x3d4 - 0x35c];
    char ind[0x4f8 - 0x3d4];
    char clip[0x654 - 0x4f8];
    char f654[0x68c - 0x654];
    char f68c[0x6c8 - 0x68c];
    char f6c8[0x700 - 0x6c8];
    char f700[0x738 - 0x700];
    char slc[0x79c - 0x738];
    char info[0x7ec - 0x79c];
    char pb[0x950 - 0x7ec];
    char f950[0x988 - 0x950];
    char f988[0x9b0 - 0x988];
    char cnum[0x9d0 - 0x9b0];
    char f9d0[0x9dc - 0x9d0];
    char f9dc[0xb38 - 0x9dc];
};

extern char s_hfp10ccap[] __asm__("s_08359a7c");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int Iphone_PollCalls() __asm__("FUN_08199fd4");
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
void Iphone_IndCall() __asm__("FUN_081997a8");
void Iphone_IndCallSetup() __asm__("FUN_08199860");
void Iphone_IndRoam() __asm__("FUN_081999ec");
void Iphone_IndService() __asm__("FUN_08199a70");
void Iphone_IndSignal() __asm__("FUN_08199b50");
void Iphone_IndBattChg() __asm__("FUN_08199afc");
void Iphone_IndCallHeld() __asm__("FUN_08199c18");
void Iphone_IndLineId() __asm__("FUN_08199bd8");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void Iphone_SlcDone() __asm__("FUN_08199dd4");

int Iphone_Create(struct Iphone *h, struct GPhoneSrv *srv, struct IphoneCfg *cfg) __asm__("FUN_0819b87c");

int Iphone_Create(struct Iphone *d, struct GPhoneSrv *srv, struct IphoneCfg *cfg)
{
    struct Iphone *h = d;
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
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        GPhoneFlags_SetBit(h->flags, 23, 1);
        if (FUN_081a1c74(h->f35c, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, h->task, Iphone_PollCalls, h, h->flags) != 0)
            ret = -520;
        if (GPhoneCnum_Init(h->cnum, h->srv, h->job) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if (FUN_081a6854(h->f654, h->flags, h->task, 30000, 10, 3000) != 0)
            ret = -520;
        if (FUN_081a2b50(h->f68c, h->flags, h->task, 60000, 101, 3000) != 0)
            ret = -521;
        if (FUN_081a3430(h->f6c8, h->flags, h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->f700, h->flags, h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (GPhoneSlc_Init(h->slc, h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->f950, h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->f988, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->f9d0, h->flags, h->srv) != 0)
            ret = -526;
        if (FUN_081a281c(h->f9dc) != 0)
            ret = -527;
        GPhoneInd_SetCallback(h->ind, 0, Iphone_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, Iphone_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 8, Iphone_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, Iphone_IndService);
        GPhoneInd_SetCallback(h->ind, 3, Iphone_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, Iphone_IndBattChg);
        GPhoneInd_SetCallback(h->ind, 15, Iphone_IndCallHeld);
        GPhoneInd_SetCallback(h->ind, 14, Iphone_IndLineId);
        if (GPhoneSrv_SetNumber(h->srv, s_hfp10ccap, 2, 4, 4) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->agFeatures, Iphone_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
