/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int init : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x338 - 0x94];
    char job[0x358 - 0x338];
    char cbc[0x408 - 0x358];
    char ind[0x52c - 0x408];
    char clcc[0x850 - 0x52c];
    char cops[0x88c - 0x850];
    char cpas[0x8c8 - 0x88c];
    char f8c8[0x944 - 0x8c8];
    char creg[0x97c - 0x944];
    char csq[0xbcc - 0x97c];
    char infoseq[0xc2c - 0xbcc];
    char fc2c[0xc38 - 0xc2c];
    char hmut[4];
};

extern char s_cpas[] __asm__("s_083573f4");
extern char s_hmut[] __asm__("s_083573d0");
extern char s_cscs_ucs2[] __asm__("s_08357400");
extern char s_cscs_utf8[] __asm__("s_08357410");
extern char s_cscs_gsm[] __asm__("s_08357424");
extern char *GsmSia_InfoCmds[] __asm__("d_083b2c05+0xc6b");

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int FUN_081a677c(void *t) __asm__("FUN_081a677c");
int FUN_081a695c(void *p, int v) __asm__("FUN_081a695c");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int FUN_081a23e0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3048(void *t, int a, int b, int c) __asm__("FUN_081a3048");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct GsmSia *h), struct GsmSia *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void GsmSia_InfoSeqDone(struct GsmSia *h) __asm__("FUN_0817d6a0");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GsmSia *h), struct GsmSia *h) __asm__("FUN_081672e4");
void GsmSia_Refresh(struct GsmSia *h) __asm__("FUN_0817d620");

void GsmSia_InitSeqDone(struct GsmSia *h) __asm__("FUN_0817d714");

void GsmSia_InitSeqDone(struct GsmSia *h)
{
    struct GsmSia *g = h;

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        FUN_081a677c(h->fc2c);
        FUN_081a695c(h->cbc, 1);
        GPhoneInd_QueryCIND(h->ind, 1, 400, 3000);
        FUN_081a23e0(h->clcc, 1, 300, 3000, 0);
        FUN_081a2c18(h->cops, 1);
        GPhoneAtReq_Set(h->cpas, 1, 300, 3000, s_cpas);
        FUN_081a3048(h->f8c8, 0, 150, 3000);
        FUN_081a3538(h->creg, 1);
        GPhoneAtReq_Set(h->hmut, 1, 200, 3000, s_hmut);
        h->init = 1;
        if (*GPhoneSrv_GetModel(h->srv) != 6)
            FUN_081a3800(h->csq, 1);
        if (GPhoneSrv_GetState(h->srv) == 2)
            FUN_081a588c(h->infoseq, GsmSia_InfoCmds, GsmSia_InfoSeqDone, h, 1000, 3000);
        if (GPhoneFlags_TestBit(h->flags, 25) != 0)
            GPhoneJob_Start(h->job, s_cscs_ucs2, 1000, 0, 3000, GsmSia_Refresh, h);
        else if (GPhoneFlags_TestBit(h->flags, 26) != 0)
            GPhoneJob_Start(h->job, s_cscs_utf8, 1000, 0, 3000, GsmSia_Refresh, h);
        else
            GPhoneJob_Start(g->job, s_cscs_gsm, 1000, 0, 3000, GsmSia_Refresh, g);
    }
}
