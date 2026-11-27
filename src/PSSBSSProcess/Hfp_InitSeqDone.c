/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x380 - 0x94];
    char ind[0x600 - 0x380];
    char f600[0x6f0 - 0x600];
    char f6f0[4];
};

int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Hfp_InitSeqDone(struct Hfp *h) __asm__("FUN_0816f748");

void Hfp_InitSeqDone(struct Hfp *h)
{
    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneSrv_SetParam7(h->srv, 2);
        GPhoneSrv_SetParam17(h->srv, 2);
        GPhoneInd_QueryCIND(h->ind, 0, 400, 3000);
        GPhoneFlags_SetBit(h->flags, 24, 1);
        FUN_081a2c18(h->f600, 0);
        FUN_081a414c(h->f6f0);
    }
}
