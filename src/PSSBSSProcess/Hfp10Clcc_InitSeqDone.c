/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3b4 - 0x8];
    char cbc[0x464 - 0x3b4];
    char ind[0x588 - 0x464];
    char clcc[0x88c - 0x588];
    char f88c[0x8c8 - 0x88c];
    char cpas[0x904 - 0x8c8];
    char creg[0x93c - 0x904];
    char csq[0xb8c - 0x93c];
    char atseq[4];
};

extern char s_08359444[];
extern char *Hfp10Clcc_InfoCmds[] __asm__("d_083b2c05+0x258b");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int FUN_081a695c(void *p, int v) __asm__("FUN_081a695c");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int FUN_081a23e0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Hfp10Clcc *h, int err), struct Hfp10Clcc *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Hfp10Clcc_NrecStart(struct Hfp10Clcc *h, int err) __asm__("FUN_08196820");

void Hfp10Clcc_InitSeqDone(struct Hfp10Clcc *h, int err) __asm__("FUN_081968a0");

void Hfp10Clcc_InitSeqDone(struct Hfp10Clcc *h, int err)
{
    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        FUN_081a695c(h->cbc, 1);
        GPhoneInd_QueryCIND(h->ind, 1, 400, 3000);
        FUN_081a23e0(h->clcc, 1, 300, 3000, 0);
        FUN_081a2c18(h->f88c, 1);
        GPhoneAtReq_Set(h->cpas, 1, 300, 3000, s_08359444);
        FUN_081a3538(h->creg, 1);
        if (*GPhoneSrv_GetModel(h->srv) != 6)
            FUN_081a3800(h->csq, 1);
    }
    if (GPhoneSrv_GetState(h->srv) == 2)
        FUN_081a588c(h->atseq, Hfp10Clcc_InfoCmds, Hfp10Clcc_NrecStart, h, 1000, 3000);
}
