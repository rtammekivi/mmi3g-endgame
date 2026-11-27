/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b8 - 0x8];
    unsigned char flags[0x378 - 0x1b8];
    char job[0x398 - 0x378];
    char **cmds;
    char pad39c[0x740 - 0x39c];
    char ind[0x864 - 0x740];
    char clcc[0x8b0 - 0x864];
    char creg[0x8e8 - 0x8b0];
    char csq[0x95c - 0x8e8];
    char f95c[4];
};

int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Ecall *h), struct Ecall *h) __asm__("FUN_081672e4");
int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int GPhoneClcc_Query(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
int GPhoneCreg_Start(void *t, int a) __asm__("FUN_081a3538");
int GPhoneCsq_Start(void *t, int a) __asm__("FUN_081a3800");

void Ecall_InitStep(struct Ecall *h) __asm__("FUN_0819f2e8");

void Ecall_InitStep(struct Ecall *h)
{
    char *cmd = *h->cmds;

    if (cmd != 0) {
        if (GPhoneJob_Start(h->job, cmd, 1000, 0, 3000, Ecall_InitStep, h) == 0)
            h->cmds++;
    } else if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        GPhoneFlags_SetBit(h->flags, 19, 1);
        GPhoneFlags_SetBit(h->flags, 24, 1);
        FUN_081a677c(h->f95c);
        GPhoneSrv_SyncLines(h->srv);
        GPhoneInd_QueryCIND(h->ind, 0, 400, 3000);
        GPhoneClcc_Query(h->clcc, 1, 300, 3000, cmd);
        GPhoneCreg_Start(h->creg, 0);
        GPhoneCsq_Start(h->csq, 0);
    }
}
