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

struct GsmSiaCfg {
    int f0;
    int count;
    int f8;
};

struct GsmSia {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int f8;
    char padc[0x94 - 0xc];
    unsigned char flags[0x9c - 0x94];
    struct GPhoneTaskList task;
    struct GPhoneTask tasks[20];
    char job[0x2d8 - 0x248];
    char job2[0x338 - 0x2d8];
    char job3[0x358 - 0x338];
    char f358[0x390 - 0x358];
    char f390[0x408 - 0x390];
    char ind[0x52c - 0x408];
    char ring[0x578 - 0x52c];
    char f578[0x6d4 - 0x578];
    char f6d4[0x830 - 0x6d4];
    char f830[0x850 - 0x830];
    char cops[0x88c - 0x850];
    char at[0x8c8 - 0x88c];
    char cpin[0x944 - 0x8c8];
    char f944[0x97c - 0x944];
    char csq[0x9b4 - 0x97c];
    char slc[0xa18 - 0x9b4];
    char info[0xa68 - 0xa18];
    char pb[0xbcc - 0xa68];
    char fbcc[0xc04 - 0xbcc];
    char fc04[0xc2c - 0xc04];
    char fc2c[0xc38 - 0xc2c];
    char at2[0xc74 - 0xc38];
    int fc74;
    char fc78[20];
    int fc8c;
    int fc90;
    int fc94;
    char fc98[40];
    int fcc0;
    int fcc4;
    char padcc8[0xcd0 - 0xcc8];
};

extern char s_model[] __asm__("s_08357690");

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
int FUN_081a234c(void *p, void *list, int (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081a234c");
int GsmSia_Poll() __asm__("FUN_0817d9dc");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a281c(void *p) __asm__("FUN_081a281c");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2bbc");
int GPhoneAtReq_Init(void *at, void *list, int (*cb)(), void *ctx) __asm__("FUN_08167ba4");
int GsmSia_PollCalls() __asm__("FUN_0817dca8");
int FUN_081a2f9c(void *p, void *list, int a, int b, struct GPhoneSrv *srv, int c) __asm__("FUN_081a2f9c");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a36f8");
int GsmSia_AtReqTimeout() __asm__("FUN_0817dd8c");
int FUN_081a6044(void *p, struct GPhoneSrv *srv, void *job) __asm__("FUN_081a6044");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, int b, int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void GsmSia_IndCall() __asm__("FUN_0817d3e0");
void GsmSia_IndCallSetup() __asm__("FUN_0817d3fc");
void GsmSia_IndCallHeld() __asm__("FUN_0817d418");
void GsmSia_IndRoam() __asm__("FUN_0817d434");
void GsmSia_IndService() __asm__("FUN_0817d4b8");
void GsmSia_IndSignal() __asm__("FUN_0817d544");
void GsmSia_IndBattChg() __asm__("FUN_0817d5cc");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
struct GPhoneRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx,
                    unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void GsmSia_SlcDone() __asm__("FUN_0817d924");

int GsmSia_Create(struct GsmSia *d, struct GPhoneSrv *srv, struct GsmSiaCfg *cfg) __asm__("FUN_0817fca4");

int GsmSia_Create(struct GsmSia *d, struct GPhoneSrv *srv, struct GsmSiaCfg *cfg)
{
    struct GsmSia *h = d;
    int ret = 0;
    int feat;
    int hf;
    int n;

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
        FUN_081a6854(h->f358, h->flags, &h->task, 30000, 10, 3000);
        if (FUN_081a1c74(h->f390, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, &h->task, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->ring, &h->task, GsmSia_Poll, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->f578) != 0)
            ret = -520;
        if (FUN_081a281c(h->f6d4) != 0)
            ret = -520;
        if (FUN_081a2bbc(h->cops, h->flags, &h->task, 60000, 101, 3000) != 0)
            ret = -521;
        if (GPhoneAtReq_Init(h->at, &h->task, GsmSia_PollCalls, h) != 0)
            ret = -521;
        if (FUN_081a2f9c(h->cpin, &h->task, 0, 0, h->srv, 1) != 0)
            ret = -521;
        if (FUN_081a3430(h->f944, h->flags, &h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->csq, h->flags, &h->task, 30000, 10, 3000) != 0)
            ret = -523;
        if (GPhoneAtReq_Init(h->at2, &h->task, GsmSia_AtReqTimeout, h) != 0)
            ret = -521;
        if (FUN_081a6044(h->f830, h->srv, h->job) != 0)
            ret = -520;
        if (GPhoneSlc_Init(h->slc, &h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, &h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, &h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->fbcc, &h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->fc04, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->fc2c, h->flags, h->srv) != 0)
            ret = -526;
        n = 12;
        GPhoneInd_SetCallback(h->ind, 0, GsmSia_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, GsmSia_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 2, GsmSia_IndCallHeld);
        GPhoneInd_SetCallback(h->ind, 8, GsmSia_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, GsmSia_IndService);
        GPhoneInd_SetCallback(h->ind, 3, GsmSia_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, GsmSia_IndBattChg);
        if (GPhoneSrv_SetNumber(h->srv, s_model, 2, 3, n) != 0)
            ret = -525;
        h->fc74 = 0;
        StarRec_PAL_memset(h->fc78, 0, sizeof h->fc78);
        h->fc8c = 0;
        h->fc90 = 0;
        h->fc94 = n;
        h->fcc4 = 0;
        StarRec_PAL_memset(h->fc98, 0, sizeof h->fc98);
        h->fcc0 = -1;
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->features, GsmSia_SlcDone, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
