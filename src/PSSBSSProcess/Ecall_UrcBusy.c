/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b8 - 0x8];
    unsigned char features[0x684 - 0x1b8];
    int line;
    char pad688[0x864 - 0x688];
    char clcc[4];
};

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Ecall_UrcBusy(struct Ecall *d, char **line, int *status) __asm__("FUN_081a0500");

void Ecall_UrcBusy(struct Ecall *d, char **line, int *status)
{
    GPhoneSrv_SelectLine(d->srv, 1);
    FUN_081a240c(d->clcc);
    if (GPhoneFlags_TestBit(d->features, 19) == 0)
        GPhoneSrv_SetLineState(d->srv, d->line, 0);
}
