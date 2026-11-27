/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char features[0x2cc - 0x94];
    int line;
    char pad2d0[0x4b4 - 0x2d0];
    char clcc[4];
};

int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");

void Mot_UrcBusy(struct Mot *d, char **line, int *status) __asm__("FUN_081919a8");

void Mot_UrcBusy(struct Mot *d, char **line, int *status)
{
    GPhoneSrv_SelectLine(d->srv, 1);
    FUN_081a240c(d->clcc);
    if (GPhoneFlags_TestBit(d->features, 19) == 0)
        GPhoneSrv_SetLineState(d->srv, d->line, 0);
}
