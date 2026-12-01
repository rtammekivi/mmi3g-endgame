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

struct EcallCfg {
    int f0;
    int enabled;
    int ch;
    int ch2;
    int ch3;
    int f14;
    int haveCh3;
    int ch4;
};

struct Ecall {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    int ch;
    int ch2;
    int ch4;
    char pad14[0x1b0 - 0x14];
    int dataMode;
    char pad1b4[0x1b8 - 0x1b4];
    unsigned char flags[0x1cc - 0x1b8];
    struct GPhoneTaskList tl;
    struct GPhoneTask tasks[20];
    char job[0x398 - 0x378];
    char **cmds;
    char job2[0x5e4 - 0x39c];
    struct GPhoneTaskList tl2;
    struct GPhoneTask tasks2[5];
    char job3[0x688 - 0x664];
    char job4[0x6c8 - 0x688];
    char f6c8[0x740 - 0x6c8];
    char ind[0x864 - 0x740];
    char clcc[0x8b0 - 0x864];
    char creg[0x920 - 0x8b0];
    char cops[0x95c - 0x920];
    char f95c[0x968 - 0x95c];
};

extern char *Ecall_InitCmds[] __asm__("d_083b2c05+0x2ae7");
extern char s_model[] __asm__("s_0835a1e0");

typedef void (*GPhoneIndCb)(struct Ecall *h, unsigned int n, int a, int v);

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(int id, int *state), int (*notify)(int id, int event)) __asm__("FUN_0816337c");
int GPhoneJob_QueryState(int id, int *state) __asm__("FUN_0816740c");
int GPhoneJob_SetState(int id, int state) __asm__("FUN_08167426");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *list, int a, void *ctx, unsigned char *flags) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *list, int (*cb)(struct Ecall *h, int force), struct Ecall *h, unsigned char *flags) __asm__("FUN_081a234c");
int Ecall_Poll(struct Ecall *h, int force) __asm__("FUN_0819f6bc");
int FUN_081a3430(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a3430");
int FUN_081a2bbc(void *p, unsigned char *flags, void *list, unsigned int timeout, int a, unsigned int b) __asm__("FUN_081a2bbc");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Ecall *h), struct Ecall *h) __asm__("FUN_081672e4");
void Ecall_InitStep(struct Ecall *h) __asm__("FUN_0819f2e8");
int GPhoneInd_SetCallback(void *ind, unsigned int n, GPhoneIndCb cb) __asm__("FUN_081677d8");
void Ecall_ResetLines(struct Ecall *h, unsigned int n, int a, int v) __asm__("FUN_0819f1ec");
void Ecall_Close(struct Ecall *h, unsigned int n, int a, int v) __asm__("FUN_0819f26c");
void Ecall_Stop(struct Ecall *h, unsigned int n, int a, int v) __asm__("FUN_0819f29c");
void Ecall_CsqQuery(struct Ecall *h, unsigned int n, int a, int v) __asm__("FUN_0819f2cc");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");

int Ecall_Create(struct Ecall *h, struct GPhoneSrv *srv, struct EcallCfg *cfg) __asm__("FUN_081a0d58");

int Ecall_Create(struct Ecall *d, struct GPhoneSrv *srv, struct EcallCfg *cfg)
{
    struct Ecall *h = d;
    int ret = 0;
    int mode;

    if (h == 0)
        return -9999;
    if (h->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(h, 0, sizeof *h);
        h->srv = srv;
        if (cfg->enabled > 0)
            h->ch = cfg->ch;
        else
            ret = -500;
        if (cfg->enabled > 1 && cfg->haveCh3 > 0) {
                h->ch2 = cfg->ch2;
                h->ch4 = cfg->ch4;
                mode = 2;
        } else
            mode = 1;
        h->dataMode = mode;
        if (GPhoneTask_Init(&h->tl, h->tasks, 20, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(h->job, &h->tl);
        GPhoneJob_Init(h->job2, &h->tl);
        GPhoneJob_Init(h->job4, &h->tl);
        if (GPhoneTask_Init(&h->tl2, h->tasks2, 5, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(h->job3, &h->tl2);
        if (GPhoneFlags_Init(h->flags) != 0)
            ret = -503;
        if (FUN_081a1c74(h->f6c8, h->srv, h->job2, h->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(h->ind, &h->tl, 0, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a234c(h->clcc, &h->tl, Ecall_Poll, h, h->flags) != 0)
            ret = -520;
        if (FUN_081a3430(h->creg, h->flags, &h->tl, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a2bbc(h->cops, h->flags, &h->tl, 60000, 101, 3000) != 0)
            ret = -521;
        if (FUN_081a6708(h->f95c, h->flags, h->srv) != 0)
            ret = -525;
        h->cmds = Ecall_InitCmds;
        if (({ register void *f __asm__ ("r2") = Ecall_InitStep; GPhoneJob_Start(h->job, *h->cmds, 1000, 0, 3000, f, h); }) != 0)

            ret = -511;
        else
            h->cmds++;
        GPhoneInd_SetCallback(h->ind, 0, Ecall_ResetLines);
        GPhoneInd_SetCallback(h->ind, 8, Ecall_Close);
        GPhoneInd_SetCallback(h->ind, 7, Ecall_Stop);
        GPhoneInd_SetCallback(h->ind, 3, Ecall_CsqQuery);
        if (GPhoneSrv_SetNumber(h->srv, s_model, 1, 0, 12) != 0)
            ret = -513;
        h->open = 1;
    }
    return ret;
}
