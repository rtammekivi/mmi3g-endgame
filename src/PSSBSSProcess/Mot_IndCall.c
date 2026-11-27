/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x4b4 - 0x94];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Mot_IndCall(struct Mot *h, unsigned int n, int a, int v) __asm__("FUN_08190778");

void Mot_IndCall(struct Mot *h, unsigned int n, int a, int v)
{
    struct Mot *g = h;
    int i;

    FUN_081a240c(h->clcc);
    if (GPhoneFlags_TestBit(h->flags, 19) == 0) {
        if (v == 0) {
            for (i = 1; i <= 7; i++)
                GPhoneSrv_SetLineState(g->srv, i, 0);
        } else
            GPhoneSrv_SetLineState(h->srv, 1, 5);
    }
}
