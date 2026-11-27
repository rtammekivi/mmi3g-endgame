/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b8 - 0x8];
    unsigned char flags[4];
    char pad1bc[0x684 - 0x1bc];
    unsigned int line;
    char pad688[0x864 - 0x688];
    char slcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Ecall_ResetLines(void *h, int a, int b, int one) __asm__("FUN_0819f1ec");

void Ecall_ResetLines(void *h, int a, int b, int one)
{
    struct Ecall *d = h;
    int i;

    FUN_081a240c(d->slcc);
    if (GPhoneFlags_TestBit(d->flags, 19) == 0) {
        if (one == 0) {
            for (i = 1; i <= 7; i++)
                GPhoneSrv_SetLineState(d->srv, i, 0);
        } else {
            GPhoneSrv_SetLineState(d->srv, d->line, 5);
        }
    }
}
