/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x368 - 0x8];
    char f368[0x418 - 0x368];
    char ind[0x698 - 0x418];
    char f698[0x6d4 - 0x698];
    char f6d4[0x70c - 0x6d4];
    char f70c[0x7f8 - 0x70c];
    char f7f8[4];
};

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int FUN_081a695c(void *p, int v) __asm__("FUN_081a695c");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
char *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Hfp10_InitSeqDone(struct Hfp10 *h) __asm__("FUN_081719d4");

void Hfp10_InitSeqDone(struct Hfp10 *h)
{
    struct Hfp10 *g = h;

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        GPhoneInd_QueryCIND(h->ind, 0, 400, 3000);
        FUN_081a695c(h->f368, 0);
        FUN_081a2c18(h->f698, 0);
        FUN_081a3538(h->f6d4, 0);
        if (*(int *)GPhoneSrv_GetModel(h->srv) != 6)
            FUN_081a3800(h->f70c, 0);
        FUN_081a414c(g->f7f8);
    }
}
