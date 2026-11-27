/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x390 - 0x8];
    char ind[0x4b4 - 0x390];
    char clcc[0x7b8 - 0x4b4];
    char f7b8[0x7f4 - 0x7b8];
    char cpas[0x830 - 0x7f4];
    char creg[0x868 - 0x830];
    char f868[0xab8 - 0x868];
    char atseq[4];
};

extern char s_cpas[] __asm__("s_083565f0");
extern char *N3230_InfoCmds[] __asm__("d_083b2c05+0x503");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int FUN_081a23e0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct N3230 *h), struct N3230 *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void N3230_InfoSeqDone(struct N3230 *h) __asm__("FUN_08174110");

void N3230_InitSeqDone(struct N3230 *h) __asm__("FUN_08174194");

void N3230_InitSeqDone(struct N3230 *h)
{
    struct N3230 *g = h;

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        GPhoneInd_QueryCIND(h->ind, 1, 400, 3000);
        FUN_081a23e0(h->clcc, 1, 300, 3000, 0);
        FUN_081a2c18(h->f7b8, 1);
        GPhoneAtReq_Set(h->cpas, 1, 300, 3000, s_cpas);
        FUN_081a3538(h->creg, 1);
        FUN_081a3800(h->f868, 1);
    }
    if (GPhoneSrv_GetState(g->srv) == 2)
        FUN_081a588c(g->atseq, N3230_InfoCmds, N3230_InfoSeqDone, g, 1000, 3000);
}
