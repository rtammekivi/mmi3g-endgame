/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCpin {
    unsigned int open : 1;
    unsigned int busy : 1;
    unsigned int pend : 1;
    unsigned int retry : 1;
    unsigned int : 28;
    int (*check)(void *ctx, int res);
    void *ctx;
    char at[0x48 - 0x0c];
    void *feat;
    void *cfg;
    void *job;
};

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneSrv_SetParam17(void *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(void *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int GPhoneCpin_AtCheck(struct GPhoneCpin *c, unsigned int res) __asm__("FUN_081a3294");

int GPhoneCpin_AtCheck(struct GPhoneCpin *c, unsigned int res)
{
    int ret = 3000;
    switch (res) {
    case 1:
        if (c->retry && GPhoneSrv_GetSignal(c->feat) != 4)
            GPhoneSrv_SetParam17(c->feat, 1);
        break;
    case 0:
        break;
    case 2:
        GPhoneSrv_SetParam7(c->feat, 0);
        break;
    default:
        GPhoneSrv_SetParam7(c->feat, 0);
        break;
    }
    if (c->check)
        ret = c->check(c->ctx, res);
    if (c->busy && c->pend && GPhoneJob_Trigger(c->job) == 0)
        c->pend = 0;
    return ret;
}
