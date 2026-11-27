/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneAtReq {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    int (*check)(void *arg);
    void *checkArg;
    char pad0c[0x10 - 0x0c];
    char chan[0x30 - 0x10];
    int timeout;
    int retry;
    const char *cmd;
};

int FUN_08167c2c(struct GPhoneAtReq *r) __asm__("FUN_08167c2c");
int FUN_081673f6(void *chan) __asm__("FUN_081673f6");
int FUN_081672e4(void *chan, const char *cmd, int timeout, int a, int retry, int (*cb)(struct GPhoneAtReq *, int), struct GPhoneAtReq *r) __asm__("FUN_081672e4");
int FUN_081673a4(void *chan, int a) __asm__("FUN_081673a4");
int FUN_08167388(void *chan) __asm__("FUN_08167388");
int FUN_081673c4(void *chan) __asm__("FUN_081673c4");
int FUN_08167318(void *chan, int ok) __asm__("FUN_08167318");

int GPhoneAtReq_Set(struct GPhoneAtReq *r, int now, int timeout, int retry, const char *cmd) __asm__("FUN_08167ca0");
int GPhoneAtReq_Send(struct GPhoneAtReq *r, int a) __asm__("FUN_08167cd8");
int GPhoneAtReq_Cancel(struct GPhoneAtReq *r) __asm__("FUN_08167d50");
int GPhoneAtReq_Abort(struct GPhoneAtReq *r) __asm__("FUN_08167d94");
int GPhoneAtReq_RespCB(struct GPhoneAtReq *r, int res) __asm__("FUN_08167dac");

int GPhoneAtReq_Set(struct GPhoneAtReq *r, int now, int timeout, int retry, const char *cmd)
{
    r->timeout = timeout;
    r->cmd = cmd;
    r->retry = retry;
    r->armed = 1;
    if (now == 0)
        FUN_08167c2c(r);
    else
        r->done = 1;
    return 0;
}

int GPhoneAtReq_Send(struct GPhoneAtReq *r, int a)
{
    int ret = 0;

    if (r->armed) {
        r->done = 0;
        if (FUN_081673f6(r->chan) == 0)
            ret = FUN_081672e4(r->chan, r->cmd, r->timeout, a, r->retry, GPhoneAtReq_RespCB, r);
        else
            ret = FUN_081673a4(r->chan, a);
    }
    return ret;
}

int GPhoneAtReq_Cancel(struct GPhoneAtReq *r)
{
    int ret = 0;

    r->done = 1;
    if ((unsigned int)(FUN_081673f6(r->chan) - 1) <= 1)
        ret = FUN_08167388(r->chan);
    return ret;
}

int GPhoneAtReq_Abort(struct GPhoneAtReq *r)
{
    int (*f)(void *) = FUN_081673c4;
    return f(r->chan);
}

int GPhoneAtReq_RespCB(struct GPhoneAtReq *r, int res)
{
    int ok = 0;

    if (r->check != 0)
        ok = r->check(r->checkArg);
    if (ok == 0)
        r->done = 1;
    if (r->armed && !r->done)
        FUN_08167318(r->chan, ok);
}
