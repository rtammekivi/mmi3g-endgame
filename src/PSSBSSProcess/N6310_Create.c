/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N6310Cfg {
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

struct N6310 {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x94 - 0xc];
    unsigned char flags[4];
    char pad98[0x9c - 0x98];
    char task[0xb8 - 0x9c];
    char tasks[0x248 - 0xb8];
    char job[0x2d8 - 0x248];
    char job2[0x30c - 0x2d8];
    char f30c[0x384 - 0x30c];
    char ind[0x4a8 - 0x384];
    char clip[0x604 - 0x4a8];
    char cops[0x640 - 0x604];
    char reg[0x678 - 0x640];
    char csq[0x6b0 - 0x678];
    char slc[0x714 - 0x6b0];
    char info[0x764 - 0x714];
    char pb[0x8c8 - 0x764];
    char f8c8[0x900 - 0x8c8];
    char f900[0x928 - 0x900];
    char f928[0x934 - 0x928];
};

extern char s_n6310[] __asm__("s_08356bc4");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int N6310_Poll() __asm__("FUN_08176994");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2b50");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a36f8");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void N6310_IndCall() __asm__("FUN_08176554");
void N6310_IndCallSetup() __asm__("FUN_08176590");
void N6310_IndService() __asm__("FUN_081766a4");
void N6310_IndBattChg() __asm__("FUN_081766c0");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void N6310_SlcDone() __asm__("FUN_0817679c");

int N6310_Create(struct N6310 *h, struct GPhoneSrv *srv, struct N6310Cfg *cfg) __asm__("FUN_08177e50");

int N6310_Create(struct N6310 *d, struct GPhoneSrv *srv, struct N6310Cfg *cfg)
{
    struct N6310 *h = d;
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
        if (FUN_081a1c74(h->f30c, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, h->task, N6310_Poll, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if ((GPhoneSrv_GetRevision(h->srv)->version > 0x104
                ? FUN_081a2bbc(h->cops, h->flags, h->task, 60000, 101, 3000)
                : FUN_081a2b50(h->cops, h->flags, h->task, 60000, 101, 3000)) != 0)
            ret = -521;
        if (FUN_081a3430(h->reg, h->flags, h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->csq, h->flags, h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (GPhoneSlc_Init(h->slc, h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->f8c8, h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->f900, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->f928, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, N6310_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, N6310_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 7, N6310_IndService);
        GPhoneInd_SetCallback(h->ind, 10, N6310_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_n6310, 2, 3, 10) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->agFeatures, N6310_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
