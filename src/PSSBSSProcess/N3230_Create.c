/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N3230Cfg {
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

struct N3230 {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    char padc[0x94 - 0xc];
    unsigned char flags[4];
    char task[0xb4 - 0x98];
    char tasks[0x244 - 0xb4];
    char job[0x2d8 - 0x244];
    char job2[0x318 - 0x2d8];
    char f318[0x390 - 0x318];
    char ind[0x4b4 - 0x390];
    char clcc[0x500 - 0x4b4];
    char clip[0x65c - 0x500];
    char f65c[0x7b8 - 0x65c];
    char f7b8[0x7f4 - 0x7b8];
    char cpas[0x830 - 0x7f4];
    char creg[0x868 - 0x830];
    char f868[0x8a0 - 0x868];
    char slc[0x904 - 0x8a0];
    char info[0x954 - 0x904];
    char pb[0xab8 - 0x954];
    char fab8[0xaf0 - 0xab8];
    char faf0[0xb18 - 0xaf0];
    char fb18[0xb24 - 0xb18];
};

extern char s_n3230[] __asm__("s_0835683c");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState() __asm__("FUN_08167426");
int GPhoneJob_QueryState() __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081a234c");
void FUN_08174380() __asm__("FUN_08174380");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a281c(void *p) __asm__("FUN_081a281c");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2b50");
int GPhoneAtReq_Init(void *p, void *list, void (*cb)(), void *ctx) __asm__("FUN_08167ba4");
void FUN_08174564() __asm__("FUN_08174564");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a36f8");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void N3230_IndCall() __asm__("FUN_081740a4");
void N3230_IndCallSetup() __asm__("FUN_081740c0");
void N3230_IndService() __asm__("FUN_081740dc");
void N3230_IndBattChg() __asm__("FUN_081740f8");
int GPhoneSrv_SetNumber(struct GPhoneSrv *d, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void N3230_SlcDone() __asm__("FUN_081742b8");

int N3230_Create(struct N3230 *h, struct GPhoneSrv *srv, struct N3230Cfg *cfg) __asm__("FUN_08175b58");

int N3230_Create(struct N3230 *d, struct GPhoneSrv *srv, struct N3230Cfg *cfg)
{
    struct N3230 *h = d;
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
        if (FUN_081a1c74(h->f318, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, h->task, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->clcc, h->task, FUN_08174380, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if (FUN_081a281c(h->f65c) != 0)
            ret = -520;
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104) {
            if (FUN_081a2bbc(h->f7b8, h->flags, h->task, 60000, 101, 3000) != 0)
                ret = -521;
        } else {
            if (FUN_081a2b50(h->f7b8, h->flags, h->task, 60000, 101, 3000) != 0)
                ret = -521;
        }
        if (GPhoneAtReq_Init(h->cpas, h->task, FUN_08174564, h) != 0)
            ret = -521;
        if (FUN_081a3430(h->creg, h->flags, h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->f868, h->flags, h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (GPhoneSlc_Init(h->slc, h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->fab8, h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->faf0, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->fb18, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, N3230_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, N3230_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 7, N3230_IndService);
        GPhoneInd_SetCallback(h->ind, 10, N3230_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_n3230, 2, 3, 12) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->agFeatures, N3230_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
