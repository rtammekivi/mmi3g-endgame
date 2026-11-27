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

struct MotCfg {
    int f0;
    int count;
    int f8;
};

struct Mot {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int f8;
    char padc[0x94 - 0xc];
    unsigned char flags[0x9c - 0x94];
    struct GPhoneTaskList task;
    struct GPhoneTask tasks[20];
    char job[0x2d8 - 0x248];
    char job2[0x318 - 0x2d8];
    char f318[0x390 - 0x318];
    char ind[0x4b4 - 0x390];
    char ring[0x500 - 0x4b4];
    char f500[0x65c - 0x500];
    char cops[0x698 - 0x65c];
    char at[0x6d4 - 0x698];
    char pin[0x750 - 0x6d4];
    char reg[0x788 - 0x750];
    char slc[0x7ec - 0x788];
    char info[0x83c - 0x7ec];
    char pb[0x9a0 - 0x83c];
    char f9a0[0x9d8 - 0x9a0];
    char f9d8[0xa00 - 0x9d8];
    char fa00[0xa0c - 0xa00];
};

extern char s_model[] __asm__("s_08358e50");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_QueryState(void *j, int *state) __asm__("FUN_0816740c");
int GPhoneJob_SetState(void *j, int state) __asm__("FUN_08167426");
int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(), int (*notify)()) __asm__("FUN_0816337c");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *list, void (*cb)(), void *ctx, unsigned char *flags) __asm__("FUN_081a234c");
void FUN_08190c10() __asm__("FUN_08190c10");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
struct GPhoneRev *GPhoneSrv_GetRevision(struct GPhoneSrv *d) __asm__("FUN_0815b390");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a2b50");
int GPhoneAtReq_Init(void *at, void *list, void (*cb)(), void *ctx) __asm__("FUN_08167ba4");
void FUN_08190dc0() __asm__("FUN_08190dc0");
int FUN_081a2f9c(void *p, void *list, int a, int b, struct GPhoneSrv *srv, int c) __asm__("FUN_081a2f9c");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int t, int a, unsigned int b) __asm__("FUN_081a3430");
int GPhoneSlc_Init(void *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, int b, int c, int d) __asm__("FUN_081a3944");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneInd_SetCallback(void *ind, unsigned int n, void (*cb)()) __asm__("FUN_081677d8");
void FUN_08190778() __asm__("FUN_08190778");
void FUN_081907f4() __asm__("FUN_081907f4");
void FUN_08190914() __asm__("FUN_08190914");
void FUN_08190930() __asm__("FUN_08190930");
void FUN_0819094c() __asm__("FUN_0819094c");
void FUN_08190994() __asm__("FUN_08190994");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
void *GPhoneSrv_GetPhoneInfo(struct GPhoneSrv *d) __asm__("FUN_0815b314");
int GPhoneSlc_Start(void *s, int hfFeatures, int agFeatures, void (*cb)(), void *ctx,
                    unsigned int timeout, unsigned int retry, void *info) __asm__("FUN_08167ea4");
void FUN_08190b60() __asm__("FUN_08190b60");

int Mot_Create(struct Mot *d, struct GPhoneSrv *srv, struct MotCfg *cfg) __asm__("FUN_081925c4");

int Mot_Create(struct Mot *d, struct GPhoneSrv *srv, struct MotCfg *cfg)
{
    struct Mot *h = d;
    int ret = 0;
    int feat;
    int hf;
    int r;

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
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        if (FUN_081a1c74(h->f318, h->srv, h->job, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, &h->task, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->ring, &h->task, FUN_08190c10, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->f500) != 0)
            ret = -520;
        if (GPhoneAtReq_Init(h->at, &h->task, FUN_08190dc0, h) != 0)
            ret = -520;
        if (GPhoneSrv_GetRevision(h->srv)->version > 0x104)
            r = FUN_081a2bbc(h->cops, h->flags, &h->task, 60000, 101, 3000);
        else
            r = FUN_081a2b50(h->cops, h->flags, &h->task, 60000, 101, 3000);
        if (r != 0)
            ret = -521;
        if (FUN_081a2f9c(h->pin, &h->task, 0, 0, h->srv, 1) != 0)
            ret = -521;
        if (FUN_081a3430(h->reg, h->flags, &h->task, 60000, 100, 3000) != 0)
            ret = -522;
        if (GPhoneSlc_Init(h->slc, &h->task, h->flags, h->ind) != 0)
            ret = -520;
        if (FUN_081a5968(h->info, &h->task, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, &h->task, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a5818(h->f9a0, &h->task) != 0)
            ret = -520;
        if (FUN_081a5674(h->f9d8, h->srv, h->job, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->fa00, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, FUN_08190778);
        GPhoneInd_SetCallback(h->ind, 1, FUN_081907f4);
        GPhoneInd_SetCallback(h->ind, 8, FUN_08190914);
        GPhoneInd_SetCallback(h->ind, 7, FUN_08190930);
        GPhoneInd_SetCallback(h->ind, 3, FUN_0819094c);
        GPhoneInd_SetCallback(h->ind, 10, FUN_08190994);
        if (GPhoneSrv_SetNumber(h->srv, s_model, 2, 3, 11) != 0)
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
        if (GPhoneSlc_Start(h->slc, hf, GPhoneSrv_GetRevision(h->srv)->features, FUN_08190b60, h, 1000, 3000, GPhoneSrv_GetPhoneInfo(h->srv)) != 0)
            ret = -530;
    }
    return ret;
}
