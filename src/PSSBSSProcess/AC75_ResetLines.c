/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x250 - 0x1c];
    unsigned char flags[4];
    char pad254[0xb98 - 0x254];
    unsigned int line;
    char padb9c[0xebc - 0xb9c];
    char slcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void AC75_ResetLines(void *h, int a, int b, int one) __asm__("FUN_08168314");

void AC75_ResetLines(void *h, int a, int b, int one)
{
    struct AC75 *d = h;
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
