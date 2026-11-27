/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneAtReq {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    char pad04[0x10 - 0x04];
    char chan[0x30 - 0x10];
    int timeout;
    int retry;
    const char *cmd;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, const char *cmd, int timeout, int a, int retry, int (*cb)(struct GPhoneAtReq *, int), struct GPhoneAtReq *r) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneAtReq_RespCB(struct GPhoneAtReq *r, int res) __asm__("FUN_08167dac");

int GPhoneAtReq_Start(struct GPhoneAtReq *r) __asm__("FUN_08167c2c");

int GPhoneAtReq_Start(struct GPhoneAtReq *r)
{
    int ret = 0;

    if (r->armed) {
        r->done = 0;
        if (GPhoneJob_GetState(r->chan) == 0)
            ret = GPhoneJob_Start(r->chan, r->cmd, r->timeout, 0, r->retry, GPhoneAtReq_RespCB, r);
        else
            ret = GPhoneJob_Trigger(r->chan);
    }
    return ret;
}
