/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCreg {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    char pad04[0x0c - 0x04];
    char chan[0x2c - 0x0c];
    int timeout;
    int retry;
};

extern const char s_ATCREG[] __asm__("s_0835a77c");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, const char *cmd, int timeout, int a, int retry, int (*cb)(struct GPhoneCreg *, int), struct GPhoneCreg *r) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int GPhoneCreg_RespCB(struct GPhoneCreg *r, int res) __asm__("FUN_081a3638");

int GPhoneCreg_Query(struct GPhoneCreg *r) __asm__("FUN_081a34c0");

int GPhoneCreg_Query(struct GPhoneCreg *r)
{
    int ret = 0;

    if (r->armed) {
        r->done = 0;
        if (GPhoneJob_GetState(r->chan) == 0)
            ret = GPhoneJob_Start(r->chan, s_ATCREG, r->timeout, 0, r->retry, GPhoneCreg_RespCB, r);
        else
            ret = GPhoneJob_Trigger(r->chan);
    }
    return ret;
}
