/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3a0 - 0x8];
    char f3a0[0x450 - 0x3a0];
    char ind[0x574 - 0x450];
    char clcc[0x898 - 0x574];
    char cops[0x8d4 - 0x898];
    char cpas[0x910 - 0x8d4];
    char creg[0x948 - 0x910];
    char f948[0xa34 - 0x948];
    char pb[0xbf8 - 0xa34];
    char fbf8[4];
};

extern char s_cpas[] __asm__("s_08358ffc");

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

void MotHfp15_InitSeqDone(struct MotHfp15 *h) __asm__("FUN_08193204");

void MotHfp15_InitSeqDone(struct MotHfp15 *h)
{
    struct MotHfp15 *g = h;

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        FUN_081a677c(h->fbf8);
        FUN_081a695c(h->f3a0, 0);
        GPhoneInd_QueryCIND(h->ind, 0, 400, 3000);
        FUN_081a23e0(h->clcc, 0, 300, 3000, 0);
        FUN_081a2c18(h->cops, 0);
        GPhoneAtReq_Set(h->cpas, 1, 300, 3000, s_cpas);
        FUN_081a3538(h->creg, 0);
        if (*GPhoneSrv_GetModel(h->srv) != 6)
            FUN_081a3800(h->f948, 0);
        FUN_081a414c(g->pb);
        asm volatile ("");
    }
}
