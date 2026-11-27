/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x390 - 0x8];
    char cbc[0x440 - 0x390];
    char ind[0x564 - 0x440];
    char clcc[0x888 - 0x564];
    char cops[0x8c4 - 0x888];
    char at[0x900 - 0x8c4];
    char reg[0x938 - 0x900];
    char csq[0xa24 - 0x938];
    char pb[0xbe8 - 0xa24];
    char fbe8[4];
};

extern char s_cpas[] __asm__("s_08359c20");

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
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
int FUN_081a414c(void *p) __asm__("FUN_081a414c");

int AppleIphone_InitSeqDone(struct AppleIphone *h) __asm__("FUN_0819c4bc");

int AppleIphone_InitSeqDone(struct AppleIphone *h)
{
    struct AppleIphone *g = h;

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        FUN_081a677c(h->fbe8);
        FUN_081a695c(h->cbc, 0);
        GPhoneInd_QueryCIND(h->ind, 0, 400, 3000);
        FUN_081a23e0(h->clcc, 0, 300, 3000, 0);
        FUN_081a2c18(h->cops, 0);
        GPhoneAtReq_Set(h->at, 1, 300, 3000, s_cpas);
        FUN_081a3538(h->reg, 0);
        if (*GPhoneSrv_GetModel(h->srv) != 6)
            FUN_081a3800(h->csq, 0);
        FUN_081a414c(g->pb);
    }
}
