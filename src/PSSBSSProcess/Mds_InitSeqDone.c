/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b4 - 0x8];
    unsigned char flags[0x658 - 0x1b4];
    char ind[0x77c - 0x658];
    char clcc[0xa80 - 0x77c];
    char cops[0xabc - 0xa80];
    char cpas[0xaf8 - 0xabc];
    char creg[0xb30 - 0xaf8];
    char fb30[0x1020 - 0xb30];
    char wsimseq[0x10b8 - 0x1020];
    char f10b8[4];
};

extern char s_cpas[] __asm__("s_08356e60");
extern char *Mds_WsimCmds[] __asm__("d_083b2c05+0xa2b");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int FUN_081a23e0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mds *h, int ok), struct Mds *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Mds_WsimSeqDone(struct Mds *h, int ok) __asm__("FUN_08178b50");

void Mds_InitSeqDone(struct Mds *h) __asm__("FUN_08178bd8");

void Mds_InitSeqDone(struct Mds *h)
{
    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneInd_QueryCIND(h->ind, 1, 400, 3000);
        FUN_081a23e0(h->clcc, 1, 300, 3000, 0);
        FUN_081a2c18(h->cops, 1);
        GPhoneAtReq_Set(h->cpas, 1, 300, 3000, s_cpas);
        FUN_081a3538(h->creg, 1);
        FUN_081a3800(h->fb30, 1);
        GPhoneFlags_SetBit(h->flags, 19, 1);
        FUN_081a677c(h->f10b8);
        FUN_081a588c(h->wsimseq, Mds_WsimCmds, Mds_WsimSeqDone, h, 1000, 3000);
    }
}
