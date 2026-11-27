/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSeq {
    unsigned int open : 1;
    unsigned int : 31;
    char job[0x24 - 0x04];
    unsigned int delay;
    unsigned int timeout;
    char **cmds;
    void (*cb)(void *ctx, unsigned int res);
    void *ctx;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneSeq *s, unsigned int res), struct GPhoneSeq *s) __asm__("FUN_081672e4");

int GPhoneSeq_Init(struct GPhoneSeq *s, void *list) __asm__("FUN_081a5818");
int GPhoneSeq_DeInit(struct GPhoneSeq *s) __asm__("FUN_081a5860");
int GPhoneSeq_Start(struct GPhoneSeq *s, char **cmds, void (*cb)(void *ctx, unsigned int res), void *ctx, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void GPhoneSeq_Step(struct GPhoneSeq *s, unsigned int res) __asm__("FUN_081a5910");

int GPhoneSeq_Init(struct GPhoneSeq *s, void *list)
{
    int ret = -100;
    if (!s->open) {
        StarRec_PAL_memset(s, 0, sizeof *s);
        ret = GPhoneJob_Init(s->job, list);
        s->open = 1;
    }
    return ret;
}

int GPhoneSeq_DeInit(struct GPhoneSeq *s)
{
    int ret;
    if (s->open) {
        s->open = 0;
        ret = GPhoneJob_DeInit(s->job);
    } else
        ret = -100;
    return ret;
}

int GPhoneSeq_Start(struct GPhoneSeq *s, char **cmds, void (*cb)(void *ctx, unsigned int res), void *ctx, unsigned int delay, unsigned int timeout)
{
    int ret = 0;
    if (GPhoneJob_GetState(s->job) == 0) {
        s->delay = delay;
        s->timeout = timeout;
        s->cmds = cmds;
        s->cb = cb;
        s->ctx = ctx;
        if (GPhoneJob_Start(s->job, *cmds, delay, 0, timeout, GPhoneSeq_Step, s) != 0)
            ret = -100;
        else
            s->cmds++;
    } else
        ret = -101;
    return ret;
}

void GPhoneSeq_Step(struct GPhoneSeq *s, unsigned int res)
{
    if (*s->cmds != 0) {
        if (GPhoneJob_Start(s->job, *s->cmds, s->delay, 0, s->timeout, GPhoneSeq_Step, s) == 0)
            s->cmds++;
    } else if (s->cb != 0)
        s->cb(s->ctx, res);
}
