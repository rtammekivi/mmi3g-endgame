/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct HfpCfg {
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

struct Hfp {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x94 - 0xc];
    unsigned char flags[4];
    char task[0xb4 - 0x98];
    char tasks[0x244 - 0xb4];
    char job[0x2cc - 0x244];
    char job2[0x308 - 0x2cc];
    char f308[0x380 - 0x308];
    char ind[0x4a4 - 0x380];
    char clip[0x600 - 0x4a4];
    char cops[0x63c - 0x600];
    char slc[0x6a0 - 0x63c];
    char info[0x6f0 - 0x6a0];
    char pb[0x854 - 0x6f0];
    char f854[0x88c - 0x854];
    char f88c[0x8b4 - 0x88c];
    char f8b4[0x8c0 - 0x8b4];
};

extern char s_0835609c[] __asm__("s_0835609c");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
void FUN_0816f9e8() __asm__("FUN_0816f9e8");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2b50");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void Hfp_IndCall() __asm__("FUN_0816f3fc");
void Hfp_IndCallSetup() __asm__("FUN_0816f4b4");
void Hfp_IndRoam() __asm__("FUN_0816f640");
void Hfp_IndService() __asm__("FUN_0816f694");
void Hfp_IndSignal() __asm__("FUN_0816f6e8");
void Hfp_IndBattChg() __asm__("FUN_0816f730");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void Hfp_SlcDone() __asm__("FUN_0816f7e8");

int Hfp_Create(struct Hfp *h, struct GPhoneSrv *srv, struct HfpCfg *cfg) __asm__("FUN_08170c74");

int Hfp_Create(struct Hfp *d, struct GPhoneSrv *srv, struct HfpCfg *cfg)
{
    struct Hfp *h = d;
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
        GPhoneJob_Init(h->job2, h->task);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        if (FUN_081a1c74(h->f308, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, h->task, FUN_0816f9e8, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104) {
            if (FUN_081a2bbc(h->cops, h->flags, h->task, 60000, 101, 3000) != 0)
                ret = -521;
        } else {
            if (FUN_081a2b50(h->cops, h->flags, h->task, 60000, 101, 3000) != 0)
                ret = -521;
        }
        if (GPhoneSlc_Init(h->slc, h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, h->task, h->srv, h->flags, 250, 100000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->f854, h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->f88c, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->f8b4, h->flags, h->srv) != 0)
            ret = -520;
        GPhoneInd_SetCallback(h->ind, 0, Hfp_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, Hfp_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 8, Hfp_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, Hfp_IndService);
        GPhoneInd_SetCallback(h->ind, 3, Hfp_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, Hfp_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_0835609c, 2, 3, 11) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->agFeatures, Hfp_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
