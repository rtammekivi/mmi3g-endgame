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

struct AC75Cfg {
    int f0;
    int chanCount;
    int f8;
    int fc;
    char pad10[0x18 - 0x10];
    int haveF28;
    int f1c;
};

struct AC75 {
    unsigned int open : 1;
    unsigned int : 31;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    int f1c;
    int f20;
    int f24;
    char pad28[0x24c - 0x28];
    int noF24;
    unsigned char flags[0x284 - 0x250];
    struct GPhoneTaskList tl284;
    struct GPhoneTaskList tl2a0;
    struct GPhoneTask tasks2bc[20];
    struct GPhoneTask tasks44c[20];
    char job5dc[0x5fc - 0x5dc];
    char job5fc[0x61c - 0x5fc];
    char **initCmd;
    char **smsCmd;
    char job624[0x648 - 0x624];
    char job648[0x66c - 0x648];
    char job66c[0x68c - 0x66c];
    char job68c[0xaf8 - 0x68c];
    struct GPhoneTaskList tlaf8;
    struct GPhoneTask tasksb14[5];
    char jobb78[0xb9c - 0xb78];
    char jobb9c[0xbbc - 0xb9c];
    char jobbbc[0xc30 - 0xbbc];
    char jobc30[0xc6c - 0xc30];
    char jobc6c[0xcc0 - 0xc6c];
    char jobcc0[0xce0 - 0xcc0];
    char jobce0[0xd20 - 0xce0];
    char fd20[0xd98 - 0xd20];
    char ind[0xebc - 0xd98];
    char febc[0xf08 - 0xebc];
    char ff08[0x1064 - 0xf08];
    char at1064[0x10a0 - 0x1064];
    char f10a0[0x111c - 0x10a0];
    char f111c[0x1154 - 0x111c];
    char f1154[0x118c - 0x1154];
    char f118c[0x12f0 - 0x118c];
    char f12f0[0x1318 - 0x12f0];
    char f1318[0x1324 - 0x1318];
    char f1324[0x1370 - 0x1324];
    char f1370[0x1678 - 0x1370];
    char job1678[0x18c0 - 0x1678];
    char job18c0[0x1b08 - 0x18c0];
    char at1b08[0x1b44 - 0x1b08];
    char at1b44[0x1bb4 - 0x1b44];
};

extern char *ac75_init_list[] __asm__("d_083a0907+74333");
extern char *ac75_sms_list[] __asm__("d_083a0907+74305");
extern char s_P001_AC75[] __asm__("s_08355d34");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneTask_Init(struct GPhoneTaskList *l, struct GPhoneTask *tasks, int count,
                    int (*getState)(int id, int *state), int (*notify)(int id, int event)) __asm__("FUN_0816337c");
int GPhoneJob_QueryState(int id, int *state) __asm__("FUN_0816740c");
int GPhoneJob_SetState(int id, int state) __asm__("FUN_08167426");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");
int FUN_081a1c74(void *p, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");
int GPhoneInd_Init(void *ind, void *timer, int a, void *l, void *sem) __asm__("FUN_081676dc");
int FUN_081a234c(void *p, void *timer, void (*cb)(struct AC75 *d), struct AC75 *d, unsigned char *flags) __asm__("FUN_081a234c");
void FUN_08168d8c(struct AC75 *d) __asm__("FUN_08168d8c");
int FUN_081a24d4(void *p) __asm__("FUN_081a24d4");
int GPhoneAtReq_Init(void *at, void *timer, void *cb, void *ctx) __asm__("FUN_08167ba4");
int AC75_GetPollDelay(struct AC75 *d, int busy) __asm__("FUN_0816926c");
int FUN_081a2f9c(void *p, void *timer, int (*cb)(struct AC75 *d, int busy), struct AC75 *d, struct GPhoneSrv *srv, int a) __asm__("FUN_081a2f9c");
int AC75_GetCheckDelay(struct AC75 *d, int busy) __asm__("FUN_0816934c");
int FUN_081a3430(void *p, unsigned char *flags, void *timer, unsigned int a, unsigned int b, unsigned int c) __asm__("FUN_081a3430");
int FUN_081a36f8(void *p, unsigned char *flags, void *timer, unsigned int a, unsigned int b, unsigned int c) __asm__("FUN_081a36f8");
int FUN_081a6a84(void *p, struct GPhoneSrv *srv, void *job1, void *job2, struct GPhoneTaskList tl, int a, int b) __asm__("FUN_081a6a84");
int FUN_081a3944(void *p, struct GPhoneTaskList *tl, struct GPhoneSrv *srv, unsigned char *flags, unsigned int a, unsigned int b, unsigned int c, int d) __asm__("FUN_081a3944");
int FUN_081a5674(void *p, struct GPhoneSrv *srv, void *job, unsigned int a, unsigned int b) __asm__("FUN_081a5674");
int FUN_081a6708(void *p, unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int FUN_081a6254(void *p, struct GPhoneSrv *srv) __asm__("FUN_081a6254");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_InitStep(struct AC75 *d) __asm__("FUN_081685cc");
void AC75_SmsSetupStep(struct AC75 *d) __asm__("FUN_081687f8");
int AC75_RegDone(struct AC75 *d, int status) __asm__("FUN_08169060");
typedef void (*GPhoneIndCb)(void *ctx, unsigned int n, int a, int v);
int GPhoneInd_SetCallback(void *ind, unsigned int n, GPhoneIndCb cb) __asm__("FUN_081677d8");
void AC75_ResetLines() __asm__("FUN_08168314");
void AC75_Close() __asm__("FUN_08168394");
void AC75_Cancel() __asm__("FUN_081683c4");
void AC75_Stop() __asm__("FUN_081683e0");
void AC75_Abort() __asm__("FUN_08168410");
void AC75_Nop() __asm__("FUN_0816842c");
void AC75_SetActivity() __asm__("FUN_0816843c");
void AC75_SetParam18() __asm__("FUN_08168494");
void AC75_SetSimMode() __asm__("FUN_081684c0");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");

int AC75_Create(struct AC75 *d, struct GPhoneSrv *srv, struct AC75Cfg *cfg) __asm__("FUN_0816e364");

int AC75_Create(struct AC75 *h, struct GPhoneSrv *srv, struct AC75Cfg *cfg)
{
    struct AC75 *d = h;
    int ret = 0;

    if (d == 0)
        return -9999;
    if (d->open) {
        ret = -100;
    } else {
        StarRec_PAL_memset(d, 0, 0x1bb4);
        d->srv = srv;
        if (cfg->chanCount > 1) {
            d->f1c = cfg->f8;
            d->f20 = cfg->fc;
        } else
            ret = -500;
        if (cfg->haveF28 > 0) {
            d->f24 = cfg->f1c;
            d->noF24 = 0;
        } else
            d->noF24 = 1;
        if (GPhoneTask_Init(&d->tl284, d->tasks2bc, 20, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(d->job5dc, &d->tl284);
        GPhoneJob_Init(d->job624, &d->tl284);
        GPhoneJob_Init(d->job66c, &d->tl284);
        GPhoneJob_Init(d->jobb9c, &d->tl284);
        GPhoneJob_Init(d->jobc6c, &d->tl284);
        GPhoneJob_Init(d->jobce0, &d->tl284);
        GPhoneJob_Init(d->jobcc0, &d->tl284);
        GPhoneJob_Init(d->job1678, &d->tl284);
        if (GPhoneTask_Init(&d->tl2a0, d->tasks44c, 20, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -502;
        GPhoneJob_Init(d->job5fc, &d->tl2a0);
        GPhoneJob_Init(d->job648, &d->tl2a0);
        GPhoneJob_Init(d->job68c, &d->tl2a0);
        GPhoneJob_Init(d->jobc30, &d->tl2a0);
        GPhoneJob_Init(d->jobbbc, &d->tl2a0);
        GPhoneJob_Init(d->job18c0, &d->tl2a0);
        if (GPhoneTask_Init(&d->tlaf8, d->tasksb14, 5, GPhoneJob_QueryState, GPhoneJob_SetState) != 0)
            ret = -501;
        GPhoneJob_Init(d->jobb78, &d->tlaf8);
        if (GPhoneFlags_Init(d->flags) != 0)
            ret = -503;
        if (FUN_081a1c74(d->fd20, d->srv, d->job66c, d->flags) != 0)
            ret = -520;
        if (GPhoneInd_Init(d->ind, &d->tl284, 0, d, d->flags) != 0)
            ret = -520;
        if (FUN_081a234c(d->febc, &d->tl284, FUN_08168d8c, d, d->flags) != 0)
            ret = -520;
        if (FUN_081a24d4(d->ff08) != 0)
            ret = -520;
        if (GPhoneAtReq_Init(d->at1064, &d->tl284, AC75_GetPollDelay, d) != 0)
            ret = -520;
        if (FUN_081a2f9c(d->f10a0, &d->tl284, AC75_GetCheckDelay, d, d->srv, 0) != 0)
            ret = -521;
        if (FUN_081a3430(d->f111c, d->flags, &d->tl284, 60000, 100, 3000) != 0)
            ret = -522;
        if (FUN_081a36f8(d->f1154, d->flags, &d->tl284, 30000, 10, 3000) != 0)
            ret = -523;
        if (FUN_081a6a84(d->f1370, d->srv, d->job68c, d->jobc30, d->tl2a0, d->f20, 1) != 0)
            ret = -514;
        if (FUN_081a3944(d->f118c, &d->tl2a0, d->srv, d->flags, 250, 300000, 25000, 1) != 0)
            ret = -520;
        if (FUN_081a5674(d->f12f0, d->srv, d->job66c, 50, 3000) != 0)
            ret = -524;
        if (FUN_081a6708(d->f1318, d->flags, d->srv) != 0)
            ret = -525;
        if (FUN_081a6254(d->f1324, d->srv) != 0)
            ret = -599;
        d->initCmd = ac75_init_list;
        if (GPhoneJob_Start(d->job5dc, *d->initCmd, 1000, 0, 3000, AC75_InitStep, d) != 0)
            ret = -511;
        else
            d->initCmd++;
        d->smsCmd = ac75_sms_list;
        if (GPhoneJob_Start(d->job5fc, *d->smsCmd, 1000, 0, 3000, AC75_SmsSetupStep, d) != 0)
            ret = -511;
        else
            d->smsCmd++;
        if (GPhoneAtReq_Init(d->at1b08, &d->tl284, 0, 0) != 0)
            ret = -520;
        if (GPhoneAtReq_Init(d->at1b44, &d->tl284, AC75_RegDone, d) != 0)
            ret = -520;
        GPhoneInd_SetCallback(d->ind, 0, AC75_ResetLines);
        GPhoneInd_SetCallback(d->ind, 8, AC75_Close);
        GPhoneInd_SetCallback(d->ind, 4, AC75_Cancel);
        GPhoneInd_SetCallback(d->ind, 7, AC75_Stop);
        GPhoneInd_SetCallback(d->ind, 3, AC75_Abort);
        GPhoneInd_SetCallback(d->ind, 6, AC75_Nop);
        GPhoneInd_SetCallback(d->ind, 11, AC75_SetActivity);
        GPhoneInd_SetCallback(d->ind, 12, AC75_SetParam18);
        GPhoneInd_SetCallback(d->ind, 13, AC75_SetSimMode);
        if (GPhoneSrv_SetNumber(d->srv, s_P001_AC75, 3, 3, 48) != 0)
            ret = -513;
        d->open = 1;
    }
    return ret;
}
