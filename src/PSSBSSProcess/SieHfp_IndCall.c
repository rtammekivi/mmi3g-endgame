/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x11c - 0x8];
    unsigned char flags[0x3d8 - 0x11c];
    unsigned int line;
    char pad3dc[0x5c4 - 0x3dc];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void SieHfp_IndCall(struct SieHfp *h, unsigned int n, int a, int v) __asm__("FUN_08188238");

void SieHfp_IndCall(struct SieHfp *h, unsigned int n, int a, int v)
{
    struct SieHfp *g = h;
    int i;

    FUN_081a240c(h->clcc);
    if (GPhoneFlags_TestBit(h->flags, 19) == 0) {
        if (v == 0) {
            for (i = 1; i <= 7; i++)
                GPhoneSrv_SetLineState(g->srv, i, 0);
        } else
            GPhoneSrv_SetLineState(h->srv, h->line, 5);
    }
}
