/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneAtReq {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
    int (*check)(void *arg, int res);
    void *checkArg;
    void *list;
    char chan[0x30 - 0x10];
    int timeout;
    int retry;
    const char *cmd;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Init(void *j, void *list) __asm__("FUN_081672c0");

int GPhoneAtReq_Init(struct GPhoneAtReq *r, void *list, int (*check)(void *arg, int res), void *arg) __asm__("FUN_08167ba4");

int GPhoneAtReq_Init(struct GPhoneAtReq *r, void *list, int (*check)(void *arg, int res), void *arg)
{
    int ret = -100;

    if (!r->open) {
        StarRec_PAL_memset(r, 0, sizeof *r);
        r->list = list;
        r->check = check;
        r->checkArg = arg;
        ret = GPhoneJob_Init(r->chan, list);
        r->open = 1;
    }
    return ret;
}
