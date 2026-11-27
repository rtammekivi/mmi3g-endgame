/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;

struct GPhoneSrvType {
    int f0[4];
    int b0;
    int b1;
    int b2;
    int b3;
    int b4;
    int b5;
    int b6;
};

struct GPhoneSrvRev {
    unsigned int rev;
    int agFeatures;
};

struct GPhoneTaskList {
    int w[7];
};

struct SieHfpCfg {
    int f0;
    int n;
    int f8;
};

struct SieHfp {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int f8;
    char padc[0x11c - 0xc];
    unsigned char flags[4];
    int f120;
    struct GPhoneTaskList tasks;
    char task[0x2d0 - 0x140];
    char job3[0x354 - 0x2d0];
    char job4[0x3e8 - 0x354];
    char job2[0x428 - 0x3e8];
    char call[0x4a0 - 0x428];
    char ind[0x5c4 - 0x4a0];
    char ring[0x610 - 0x5c4];
    char poll[0x64c - 0x610];
    char at[0x688 - 0x64c];
    char pin[0x704 - 0x688];
    char op[0x73c - 0x704];
    char csq[0x774 - 0x73c];
    char slc[0x7d8 - 0x774];
    char info[0x828 - 0x7d8];
    char pb[0x98c - 0x828];
    char clcc[0x9c4 - 0x98c];
    char dtmf[0x9ec - 0x9c4];
    char sdbr[0x9f8 - 0x9ec];
    char sms[0xcc4 - 0x9f8];
};

extern char s_08358254[] __asm__("s_08358254");

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_SetState(struct GPhoneJob *j, int state) __asm__("FUN_08167426");
int GPhoneJob_QueryState(struct GPhoneJob *j, int *state) __asm__("FUN_0816740c");
int GPhoneTask_Init(void *l, void *tasks, int count, int (*getState)(struct GPhoneJob *, int *), int (*notify)(struct GPhoneJob *, int)) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *timer, int a, void *l, void *sem) __asm__("FUN_081676dc");
void FUN_08188634(struct SieHfp *d) __asm__("FUN_08188634");
int FUN_081a234c(void *p, void *list, void (*cb)(struct SieHfp *), struct SieHfp *d, unsigned char *flags) __asm__("FUN_081a234c");
struct GPhoneSrvRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int timeout, unsigned int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int timeout, unsigned int a, unsigned int b) __asm__("FUN_081a2b50");
int SieHfp_GetPollDelay(struct SieHfp *d, int busy) __asm__("FUN_08188838");
int GPhoneAtReq_Init(void *at, void *timer, int (*cb)(struct SieHfp *, int), void *ctx) __asm__("FUN_08167ba4");
int FUN_081a2f9c(void *p, void *list, int a, int b, struct GPhoneSrv *srv, int c) __asm__("FUN_081a2f9c");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int timeout, unsigned int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int timeout, unsigned int a, unsigned int b) __asm__("FUN_081a36f8");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, unsigned int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a6a84(void *p, struct GPhoneSrv *srv, void *job, int a, struct GPhoneTaskList l, int n, int b) __asm__("FUN_081a6a84");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)(struct SieHfp *, unsigned int, int, int)) __asm__("FUN_081677d8");
void SieHfp_IndCall(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_08188238");
void SieHfp_IndCallSetup(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_081882b8");
void SieHfp_IndRoam(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_081882d4");
void SieHfp_IndService(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_081882f0");
void SieHfp_IndSignal(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_0818830c");
void SieHfp_IndBattChg(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_08188328");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
void SieHfp_SlcDone(struct SieHfp *h, int err) __asm__("FUN_0818856c");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(struct SieHfp *, int), void *ctx, unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");

int SieHfp_Create(struct SieHfp *d, struct GPhoneSrv *srv, struct SieHfpCfg *cfg) __asm__("FUN_0818a868");

int SieHfp_Create(struct SieHfp *h, struct GPhoneSrv *srv, struct SieHfpCfg *cfg)
{
    struct SieHfp *d = h;
    int ret = 0;
    int feat;
    int hf;
    int r;

    if (d == 0)
        return -9999;
    if (d->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(d, 0, sizeof *d);
        d->srv = srv;
        if (cfg->n > 0)
            d->f8 = cfg->f8;
        else
            ret = -500;
        if (GPhoneTask_Init(&d->tasks, d->task, 20, GPhoneJob_QueryState, GPhoneJob_SetState))
            ret = -501;
        GPhoneJob_Init(d->job3, &d->tasks);
        GPhoneJob_Init(d->job4, &d->tasks);
        GPhoneJob_Init(d->job2, &d->tasks);
        if (GPhoneFlags_Init(d->flags))
            ret = -502;
        if (FUN_081a1c74(d->call, d->srv, d->job3, d->flags))
            ret = -503;
        if (GPhoneInd_Init(d->ind, &d->tasks, 0, d, d->flags))
            ret = -504;
        if (FUN_081a234c(d->ring, &d->tasks, FUN_08188634, d, d->flags))
            ret = -505;
        if (GPhoneSrv_GetRevision(d->srv)->rev > 260)
            r = FUN_081a2bbc(d->poll, d->flags, &d->tasks, 60000, 100, 5000);
        else
            r = FUN_081a2b50(d->poll, d->flags, &d->tasks, 60000, 100, 5000);
        if (r)
            ret = -506;
        if (GPhoneAtReq_Init(d->at, &d->tasks, SieHfp_GetPollDelay, d))
            ret = -507;
        if (FUN_081a2f9c(d->pin, &d->tasks, 0, 0, d->srv, 1))
            ret = -508;
        if (FUN_081a3430(d->op, d->flags, &d->tasks, 60000, 100, 5000))
            ret = -509;
        if (FUN_081a36f8(d->csq, d->flags, &d->tasks, 30000, 10, 5000))
            ret = -510;
        if (GPhoneSlc_Init(d->slc, &d->tasks, d->flags, d->ind))
            ret = -511;
        if (FUN_081a5968(d->info, &d->tasks, d->srv, d->flags))
            ret = -512;
        if (FUN_081a3944(d->pb, &d->tasks, d->srv, d->flags, 250, 5000, 5000, 1))
            ret = -513;
        if (FUN_081a6a84(d->sms, d->srv, d->job3, 0, d->tasks, d->f8, 1))
            ret = -514;
        if (FUN_081a5818(d->clcc, &d->tasks))
            ret = -515;
        if (FUN_081a5674(d->dtmf, d->srv, d->job3, 50, 3000))
            ret = -516;
        if (FUN_081a6708(d->sdbr, d->flags, d->srv))
            ret = -517;
        GPhoneInd_SetCallback(d->ind, 0, SieHfp_IndCall);
        GPhoneInd_SetCallback(d->ind, 1, SieHfp_IndCallSetup);
        GPhoneInd_SetCallback(d->ind, 8, SieHfp_IndRoam);
        GPhoneInd_SetCallback(d->ind, 7, SieHfp_IndService);
        GPhoneInd_SetCallback(d->ind, 3, SieHfp_IndSignal);
        GPhoneInd_SetCallback(d->ind, 10, SieHfp_IndBattChg);
        if (GPhoneSrv_SetNumber(d->srv, s_08358254, 3, 3, 12))
            ret = -518;
        d->open = 1;
        feat = GPhoneSrv_GetType(d->srv)->b0
             + (GPhoneSrv_GetType(d->srv)->b1 << 1)
             + (GPhoneSrv_GetType(d->srv)->b2 << 2)
             + (GPhoneSrv_GetType(d->srv)->b3 << 3)
             + (GPhoneSrv_GetType(d->srv)->b4 << 4)
             + (GPhoneSrv_GetType(d->srv)->b5 << 5)
             + (GPhoneSrv_GetType(d->srv)->b6 << 6);
        if (GPhoneSrv_GetRevision(d->srv)->rev > 260)
            hf = ~feat & 0x67;
        else
            hf = ~feat & 7;
        if (GPhoneSlc_Start(d->slc, hf, GPhoneSrv_GetRevision(d->srv)->agFeatures, SieHfp_SlcDone, d, 1000, 3000, GPhoneSrv_GetPhoneInfo(d->srv)))
            ret = -519;
    }
    return ret;
}
