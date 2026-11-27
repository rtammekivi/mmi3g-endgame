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

struct Hfp10ClccCfg {
    int f0;
    int count;
    int f8;
};

struct Hfp10Clcc {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int f8;
    char padc[0x94 - 0xc];
    unsigned char flags[0xa0 - 0x94];
    struct GPhoneTaskList task;
    struct GPhoneTask tasks[20];
    char job[0x2d0 - 0x24c];
    char job2[0x324 - 0x2d0];
    char job3[0x370 - 0x324];
    char job4[0x3b4 - 0x370];
    char cbc[0x3ec - 0x3b4];
    char f3ec[0x464 - 0x3ec];
    char ind[0x588 - 0x464];
    char ring[0x5d4 - 0x588];
    char clip[0x730 - 0x5d4];
    char ccwa[0x88c - 0x730];
    char cops[0x8c8 - 0x88c];
    char at[0x904 - 0x8c8];
    char reg[0x93c - 0x904];
    char csq[0x974 - 0x93c];
    char slc[0x9d8 - 0x974];
    char info[0xa28 - 0x9d8];
    char pb[0xb8c - 0xa28];
    char fb8c[0xbc4 - 0xb8c];
    char dtmf[0xbec - 0xbc4];
    char fbec[0xbf8 - 0xbec];
};

extern char s_model[] __asm__("s_08359708");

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
void Hfp10Clcc_Poll() __asm__("FUN_08196ac0");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a281c(void *p) __asm__("FUN_081a281c");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2b50");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2bbc");
int GPhoneAtReq_Init(void *at, void *list, void (*cb)(), void *ctx) __asm__("FUN_08167ba4");
void Hfp10Clcc_GetPollDelay() __asm__("FUN_08196fe0");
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
void Hfp10Clcc_IndCall() __asm__("FUN_081964d4");
void Hfp10Clcc_IndCallSetup() __asm__("FUN_081964f0");
void Hfp10Clcc_IndCallHeld() __asm__("FUN_0819650c");
void Hfp10Clcc_IndRoam() __asm__("FUN_08196528");
void Hfp10Clcc_IndService() __asm__("FUN_081965ac");
void Hfp10Clcc_IndSignal() __asm__("FUN_08196638");
void Hfp10Clcc_IndBattChg() __asm__("FUN_081966c0");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx,
                    unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void Hfp10Clcc_SlcDone() __asm__("FUN_081969e0");

int Hfp10Clcc_Create(struct Hfp10Clcc *d, struct GPhoneSrv *srv, struct Hfp10ClccCfg *cfg) __asm__("FUN_08198d1c");

int Hfp10Clcc_Create(struct Hfp10Clcc *d, struct GPhoneSrv *srv, struct Hfp10ClccCfg *cfg)
{
    struct Hfp10Clcc *h = d;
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
        GPhoneJob_Init(h->job4, &h->task);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        if (FUN_081a6854(h->cbc, h->flags, &h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (FUN_081a1c74(h->f3ec, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, &h->task, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->ring, &h->task, Hfp10Clcc_Poll, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->clip) != 0)
            ret = -520;
        if (FUN_081a281c(h->ccwa) != 0)
            ret = -520;
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104) {
            if (FUN_081a2bbc(h->cops, h->flags, &h->task, 60000, 101, 3000) != 0)
                ret = -521;
        } else {
            if (FUN_081a2b50(h->cops, h->flags, &h->task, 60000, 101, 3000) != 0)
                ret = -521;
        }
        if (GPhoneAtReq_Init(h->at, &h->task, Hfp10Clcc_GetPollDelay, h) != 0)
            ret = -521;
        if (FUN_081a3430(h->reg, h->flags, &h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->csq, h->flags, &h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (GPhoneSlc_Init(h->slc, &h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, &h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, &h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->fb8c, &h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->dtmf, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->fbec, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, Hfp10Clcc_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, Hfp10Clcc_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 2, Hfp10Clcc_IndCallHeld);
        GPhoneInd_SetCallback(h->ind, 8, Hfp10Clcc_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, Hfp10Clcc_IndService);
        GPhoneInd_SetCallback(h->ind, 3, Hfp10Clcc_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, Hfp10Clcc_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_model, 2, 4, 14) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->features, Hfp10Clcc_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
