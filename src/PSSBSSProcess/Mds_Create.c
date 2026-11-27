/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct Mds;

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

struct MdsCfg {
    int f0;
    int enabled;
    int len;
    char padc[0x18 - 0xc];
    int haveFc;
    int fc;
};

struct Mds {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int len;
    int fc;
    char pad10[0x1b0 - 0x10];
    int noFc;
    unsigned char flags[0x208 - 0x1b4];
    struct GPhoneTaskList tl;
    struct GPhoneTask tasks[20];
    char job3b4[0x3d8 - 0x3b4];
    char job3d8[0x45c - 0x3d8];
    char job45c[0x4e8 - 0x45c];
    struct GPhoneTaskList tl2;
    struct GPhoneTask tasks2[5];
    char job568[0x5e0 - 0x568];
    char f5e0[0x658 - 0x5e0];
    char ind[0x77c - 0x658];
    char f77c[0x7c8 - 0x77c];
    char f7c8[0x924 - 0x7c8];
    char f924[0xa80 - 0x924];
    char cops[0xabc - 0xa80];
    char at[0xaf8 - 0xabc];
    char reg[0xb30 - 0xaf8];
    char csq[0xb68 - 0xb30];
    char info[0xbb8 - 0xb68];
    char pb[0xd1c - 0xbb8];
    char fd1c[0xfe8 - 0xd1c];
    char seq[0x1020 - 0xfe8];
    char f1020[0x1058 - 0x1020];
    char f1058[0x1090 - 0x1058];
    char f1090[0x10b8 - 0x1090];
    char f10b8[0x1110 - 0x10b8];
};

extern char *mds_init_cmds[] __asm__("d_083b2c05+2571");
extern char s_mds[] __asm__("s_083571f0");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(int id, int *state), int (*notify)(int id, int event)) __asm__("FUN_0816337c");
int GPhoneJob_QueryState(int id, int *state) __asm__("FUN_0816740c");
int GPhoneJob_SetState(int id, int state) __asm__("FUN_08167426");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int GPhoneFlags_SetBit(unsigned char *f, int n, int v) __asm__("FUN_081674ac");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int a, void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *list, int (*cb)(struct Mds *h, int force), struct Mds *h, unsigned char *flags) __asm__("FUN_081a234c");
int Mds_Poll(struct Mds *h, int force) __asm__("FUN_08178ec0");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int FUN_081a281c(void *p) __asm__("FUN_081a281c");
int GPhoneAtReq_Init(void *at, void *list, int (*cb)(struct Mds *h, int skip), struct Mds *h) __asm__("FUN_08167ba4");
int Mds_PollCalls(struct Mds *h, int skip) __asm__("FUN_08179110");
int FUN_081a2b50(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2b50");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a36f8");
int FUN_081a5968(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags) __asm__("FUN_081a5968");
int FUN_081a3944(void *p, void *list, struct GPhoneSrv *srv, unsigned char *flags, int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a6a84(void *p, struct GPhoneSrv *srv, void *job1, void *job2, struct GPhoneTaskList tl, int a, int b) __asm__("FUN_081a6a84");
int FUN_081a5818(void *p, void *list) __asm__("FUN_081a5818");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
typedef void (*GPhoneIndCb)(struct Mds *h, unsigned int n, int a, int v);
int GPhoneInd_SetCallback(void *ind, unsigned int n, GPhoneIndCb cb) __asm__("FUN_081677d8");
void Mds_IndCall(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_0817884c");
void Mds_IndCallSetup(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178868");
void Mds_IndRoam(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178884");
void Mds_IndService(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178908");
void Mds_IndSignal(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178994");
void Mds_IndBattChg(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178a1c");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mds *h), struct Mds *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Mds_InitSeqDone(struct Mds *h) __asm__("FUN_08178bd8");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");

int Mds_Create(struct Mds *h, struct GPhoneSrv *srv, struct MdsCfg *cfg) __asm__("FUN_0817c368");

int Mds_Create(struct Mds *d, struct GPhoneSrv *srv, struct MdsCfg *cfg)
{
    struct Mds *h = d;
    int ret = 0;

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
        if (cfg->haveFc > 0) {
            h->fc = cfg->fc;
            h->noFc = 0;
        } else {
            h->noFc = 1;
            ret = -500;
        }
        if (GPhoneTask_Init(&h->tl, h->tasks, 20, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(h->job3d8, &h->tl);
        GPhoneJob_Init(h->job3b4, &h->tl);
        GPhoneJob_Init(h->job45c, &h->tl);
        if (GPhoneTask_Init(&h->tl2, h->tasks2, 5, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(h->job568, &h->tl2);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        GPhoneFlags_SetBit(h->flags, 24, 1);
        if (FUN_081a1c74(h->f5e0, h->srv, h->job3d8, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, &h->tl, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->f77c, &h->tl, Mds_Poll, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(h->f7c8) != 0)
            ret = -520;
        if (FUN_081a281c(h->f924) != 0)
            ret = -520;
        if (GPhoneAtReq_Init(h->at, &h->tl, Mds_PollCalls, h) != 0)
            ret = -521;
        if (FUN_081a2b50(h->cops, h->flags, &h->tl, 60000, 101, 3000) != 0)
            ret = -521;
        if (FUN_081a3430(h->reg, h->flags, &h->tl, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(h->csq, h->flags, &h->tl, 30000, 10, 3000) != 0)
            ret = -523;
        if (FUN_081a5968(h->info, &h->tl, h->srv, h->flags) != 0)
            ret = -520;
        if (FUN_081a3944(h->pb, &h->tl, h->srv, h->flags, 250, 5000, 5000, 1) != 0)
            ret = -520;
        if (FUN_081a6a84(h->fd1c, h->srv, h->job3d8, 0, h->tl, h->len, 3) != 0)
            ret = -514;
        if (FUN_081a5818(h->seq, &h->tl) != 0)
            ret = -520;
        if (FUN_081a5818(h->f1020, &h->tl) != 0)
            ret = -520;
        if (FUN_081a5818(h->f1058, &h->tl) != 0)
            ret = -520;
        if (FUN_081a5674(h->f1090, h->srv, h->job3d8, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(h->f10b8, h->flags, h->srv) != 0)
            ret = -526;
        GPhoneInd_SetCallback(h->ind, 0, Mds_IndCall);
        GPhoneInd_SetCallback(h->ind, 1, Mds_IndCallSetup);
        GPhoneInd_SetCallback(h->ind, 8, Mds_IndRoam);
        GPhoneInd_SetCallback(h->ind, 7, Mds_IndService);
        GPhoneInd_SetCallback(h->ind, 3, Mds_IndSignal);
        GPhoneInd_SetCallback(h->ind, 10, Mds_IndBattChg);
        GPhoneSrv_SetParam6(h->srv, 1);
        FUN_081a588c(h->seq, mds_init_cmds, Mds_InitSeqDone, h, 1000, 3000);
        GPhoneSrv_SyncLines(h->srv);
        if (GPhoneSrv_SetNumber(h->srv, s_mds, 3, 4, 16) != 0)
            ret = -525;
        h->open = 1;
    }
    return ret;
}
