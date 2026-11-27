/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x3d4 - 0x94];
    char ind[0x654 - 0x3d4];
    char cbc[0x68c - 0x654];
    char cops[0x6c8 - 0x68c];
    char reg[0x700 - 0x6c8];
    char csq[0x7ec - 0x700];
    char pb[4];
};

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a695c(void *p, int v) __asm__("FUN_081a695c");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
char *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int FUN_081a3800(void *t, int a) __asm__("FUN_081a3800");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Iphone_InitSeqDone(struct Iphone *h) __asm__("FUN_08199ce8");

void Iphone_InitSeqDone(struct Iphone *h)
{
    struct Iphone *g = h;

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        FUN_081a695c(h->cbc, 0);
        GPhoneInd_QueryCIND(h->ind, 0, 400, 3000);
        GPhoneFlags_SetBit(h->flags, 24, 1);
        FUN_081a2c18(h->cops, 0);
        FUN_081a3538(h->reg, 0);
        if (*(int *)GPhoneSrv_GetModel(h->srv) != 6)
            FUN_081a3800(h->csq, 0);
        FUN_081a414c(g->pb);
    }
}
