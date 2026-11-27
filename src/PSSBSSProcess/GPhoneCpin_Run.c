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
    char *cfg;
    void *job;
    int *req;
    char pad58[0x78 - 0x58];
    unsigned int state;
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCpin *c, unsigned int res), struct GPhoneCpin *c) __asm__("FUN_081672e4");
int GPhoneSrv_Complete(void *d, int *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(void *d, int *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneCpin_AtStart(struct GPhoneCpin *c) __asm__("FUN_081a3070");

void GPhoneCpin_Run(struct GPhoneCpin *c, unsigned int res) __asm__("FUN_081a3338");

void GPhoneCpin_Run(struct GPhoneCpin *c, unsigned int res)
{
    int *req = c->req;
    if (GPhoneJob_GetId(c->job) == 0) {
        if (c->pend) {
            c->pend = 0;
            GPhoneCpin_AtStart(c);
        }
        switch (c->state) {
        case 0:
            GPhoneSrv_Complete(c->feat, req, 0);
            break;
        case 1:
            GPhoneSrv_Dispatch(c->feat, req, 3, 0);
            break;
        case 2:
            GPhoneSrv_Dispatch(c->feat, req, 5, 0);
            break;
        default:
            GPhoneSrv_Dispatch(c->feat, req, 5, 0);
            break;
        }
    } else if (GPhoneCpin_AtStart(c) != 0) {
        switch (res) {
        case 0:
            GPhoneSrv_Complete(c->feat, req, 0);
            break;
        case 1:
            GPhoneSrv_Dispatch(c->feat, req, 3, 0);
            break;
        case 2:
            GPhoneSrv_Dispatch(c->feat, req, 5, 0);
            break;
        default:
            GPhoneSrv_Dispatch(c->feat, req, 5, 0);
            break;
        }
    } else {
        c->state = res;
        if (GPhoneJob_Start(c->job, 0, 500, (unsigned int)(c->cfg + 100), 1000, GPhoneCpin_Run, c) != 0) {
            switch (c->state) {
            case 0:
                GPhoneSrv_Complete(c->feat, req, 0);
                break;
            case 1:
                GPhoneSrv_Dispatch(c->feat, req, 3, 0);
                break;
            case 2:
                GPhoneSrv_Dispatch(c->feat, req, 5, 0);
                break;
            default:
                GPhoneSrv_Dispatch(c->feat, req, 5, 0);
                break;
            }
        } else
            c->pend = 1;
    }
    if (*req == 0)
        c->busy = 0;
}
