/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSlc {
    unsigned int open : 1;
    unsigned int : 31;
    int agFeatures;
    unsigned char *feat;
    void *ind;
    char job[0x30 - 0x10];
    unsigned int timeout;
    unsigned int retry;
    char cmd[0x58 - 0x38];
    int state;
    void (*cb)(void *ctx, int err);
    void *ctx;
};

struct GPhoneSlcInfo {
    unsigned char feat[4];
    char ind[1];
};

extern char s_08355240[] __asm__("s_08355240");
extern char s_0835524c[] __asm__("s_0835524c");
extern char s_08355258[] __asm__("s_08355258");
extern char s_08355264[] __asm__("s_08355264");
extern char s_08355278[] __asm__("s_08355278");

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(void *ctx, int result), void *ctx) __asm__("FUN_081672e4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void GPhoneFlags_Get(unsigned char *f, void *out) __asm__("FUN_08167478");
void GPhoneFlags_Set(unsigned char *f, const void *in) __asm__("FUN_08167494");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneFlags_SetMask(unsigned char *f, unsigned int mask) __asm__("FUN_081674f0");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
void FUN_081677a8(void *ind, void *out) __asm__("FUN_081677a8");
void FUN_081677c0(void *ind, const void *in) __asm__("FUN_081677c0");

int GPhoneSlc_Init(struct GPhoneSlc *s, void *list, unsigned char *feat, void *ind) __asm__("FUN_08167df0");
int GPhoneSlc_DeInit(struct GPhoneSlc *s) __asm__("FUN_08167e48");
void GPhoneSlc_GetInfo(struct GPhoneSlc *s, struct GPhoneSlcInfo *info) __asm__("FUN_08167e74");
int GPhoneSlc_Start(struct GPhoneSlc *s, int hfFeatures, int agFeatures, void (*cb)(void *ctx, int err), void *ctx, unsigned int timeout, unsigned int retry, struct GPhoneSlcInfo *info) __asm__("FUN_08167ea4");
void GPhoneSlc_StepCB(void *ctx, int result) __asm__("FUN_08167f7c");

int GPhoneSlc_Init(struct GPhoneSlc *s, void *list, unsigned char *feat, void *ind)
{
    int ret = -100;

    if (!s->open) {
        StarRec_PAL_memset(s, 0, sizeof *s);
        s->feat = feat;
        s->ind = ind;
        ret = GPhoneJob_Init(s->job, list);
        s->open = 1;
    }
    return ret;
}

int GPhoneSlc_DeInit(struct GPhoneSlc *s)
{
    int (*f)(void *) = GPhoneJob_DeInit;
    if (s->open) {
        s->open = 0;
        return f(s->job);
    }
    return -100;
}

void GPhoneSlc_GetInfo(struct GPhoneSlc *s, struct GPhoneSlcInfo *info)
{
    GPhoneFlags_Get(s->feat, info);
    FUN_081677a8(s->ind, info->ind);
}

int GPhoneSlc_Start(struct GPhoneSlc *s, int hfFeatures, int agFeatures, void (*cb)(void *ctx, int err), void *ctx, unsigned int timeout, unsigned int retry, struct GPhoneSlcInfo *info)
{
    int ret = 0;

    if (GPhoneJob_GetState(s->job) == 0) {
        s->ctx = ctx;
        s->cb = cb;
        s->timeout = timeout;
        s->agFeatures = agFeatures;
        s->retry = retry;
        if (info != 0) {
            GPhoneFlags_Set(s->feat, info);
            FUN_081677c0(s->ind, info->ind);
            if (s->cb != 0)
                s->cb(s->ctx, 0);
        } else {
            StarRec_PAL_sprintf(s->cmd, s_08355240, hfFeatures);
            s->state = 0;
            if (GPhoneJob_Start(s->job, s->cmd, s->timeout, 1000, s->retry, GPhoneSlc_StepCB, s) != 0)
                ret = -100;
        }
    } else {
        ret = -101;
    }
    return ret;
}

void GPhoneSlc_StepCB(void *ctx, int result)
{
    struct GPhoneSlc *s = ctx;
    char *cmd = 0;
    int err = 0;

    switch (s->state) {
    case 0:
        if (result == 0)
            GPhoneFlags_SetBit(s->feat, 9, 1);
        else
            GPhoneFlags_SetMask(s->feat, s->agFeatures);
        cmd = s_0835524c;
        break;
    case 1:
        cmd = s_08355258;
        err = result;
        break;
    case 2:
        cmd = s_08355264;
        err = result;
        break;
    case 3:
        err = result;
        if (GPhoneFlags_TestBit(s->feat, 0) != 0 || GPhoneFlags_TestBit(s->feat, 9) == 0)
            cmd = s_08355278;
        else
            s->state++;
        break;
    }
    if (cmd != 0 && err == 0) {
        if (GPhoneJob_Start(s->job, cmd, s->timeout, 0, s->retry, GPhoneSlc_StepCB, s) == 0)
            s->state++;
    } else if (s->cb != 0) {
        s->cb(s->ctx, err);
    }
}
