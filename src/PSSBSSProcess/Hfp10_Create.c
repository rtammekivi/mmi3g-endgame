/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10Cfg {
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

struct Hfp10 {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x9c - 0xc];
    unsigned char flags[4];
    char pada0[0xa4 - 0xa0];
    char task[0xc0 - 0xa4];
    char tasks[0x250 - 0xc0];
    char job[0x2d4 - 0x250];
    char job1[0x328 - 0x2d4];
    char job2[0x368 - 0x328];
    char f368[0x3a0 - 0x368];
    char f3a0[0x418 - 0x3a0];
    char ind[0x53c - 0x418];
    char clip[0x698 - 0x53c];
    char f698[0x6d4 - 0x698];
    char f6d4[0x70c - 0x6d4];
    char f70c[0x744 - 0x70c];
    char slc[0x7a8 - 0x744];
    char info[0x7f8 - 0x7a8];
    char pb[0x95c - 0x7f8];
    char f95c[0x994 - 0x95c];
    char f994[0x9bc - 0x994];
    char f9bc[0x9c8 - 0x9bc];
    char f9c8[0xb24 - 0x9c8];
};

extern char s_hfp10[] __asm__("s_08356498");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
void FUN_08171cc4() __asm__("FUN_08171cc4");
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
void Hfp10_IndCall() __asm__("FUN_081715a4");
void Hfp10_IndCallSetup() __asm__("FUN_0817165c");
void Hfp10_IndRoam() __asm__("FUN_081717e8");
void Hfp10_IndService() __asm__("FUN_0817186c");
void Hfp10_IndSignal() __asm__("FUN_0817194c");
void Hfp10_IndBattChg() __asm__("FUN_081718f8");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void Hfp10_SlcDone() __asm__("FUN_08171aac");

int Hfp10_Create(struct Hfp10 *h, struct GPhoneSrv *srv, struct Hfp10Cfg *cfg) __asm__("FUN_081736d4");

int Hfp10_Create(struct Hfp10 *d, struct GPhoneSrv *srv, struct Hfp10Cfg *cfg)
{
    struct Hfp10 *h = d;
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
        if (FUN_081a1c74(h->f3a0, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, h->task, FUN_08171cc4, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if (FUN_081a6854(h->f368, h->flags, h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (FUN_081a2b50(h->f698, h->flags, h->task, 60000, 101, 3000) != 0)
            ret = -521;
        if (FUN_081a3430(h->f6d4, h->flags, h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->f70c, h->flags, h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (GPhoneSlc_Init(h->slc, h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->f95c, h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->f994, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->f9bc, h->flags, h->srv) != 0)
            ret = -526;
        if (FUN_081a281c(h->f9c8) != 0)
            ret = -527;
        GPhoneInd_SetCallback(h->ind, 0, Hfp10_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, Hfp10_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 8, Hfp10_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, Hfp10_IndService);
        GPhoneInd_SetCallback(h->ind, 3, Hfp10_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, Hfp10_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_hfp10, 2, 4, 10) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->agFeatures, Hfp10_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
