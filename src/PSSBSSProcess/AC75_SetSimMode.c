/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Csim {
    int busy;
    int f4;
    int f8;
    int fc;
    char f10;
    char pad11[0x34 - 0x11];
    char f34;
    char pad35[0x38 - 0x35];
    int f38;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x254 - 0x1c];
    unsigned int f254_0 : 10;
    unsigned int noCsim : 1;
    unsigned int : 21;
    char pad258[0x118c - 0x258];
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int : 24;
    char pad1190[0x11d0 - 0x1190];
    int f11d0;
    char pad11d4[0x1294 - 0x11d4];
    int f1294;
    char pad1298[0x163c - 0x1298];
    struct AC75Csim csim;
    char at[4];
};

extern char s_0835573c[] __asm__("s_0835573c");

int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
void FUN_0816828c(struct AC75 *d) __asm__("FUN_0816828c");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_ReadSim(struct AC75 *d) __asm__("FUN_08169018");

void AC75_SetSimMode(struct AC75 *d, int a, int b, int mode) __asm__("FUN_081684c0");

void AC75_SetSimMode(struct AC75 *d, int a, int b, int mode)
{
    int start = 0;

    switch (mode) {
    default:
        d->csim.f10 = 0;
        d->csim.f34 = 0;
        d->csim.busy = 0;
        d->csim.f4 = 0;
        d->csim.fc = 0;
        d->csim.f38 = 0;
        d->f1294 = 12;
        d->f11d0 = 0;
        d->b5 = 0;
        d->b7 = 0;
        d->b3 = 0;
        d->b4 = 0;
        GPhoneSrv_SetParam17(d->srv, 1);
        break;
    case 1:
        GPhoneSrv_SetParam17(d->srv, 2);
        break;
    case 2:
        GPhoneSrv_SetParam17(d->srv, 2);
        if (!d->noCsim)
            start = 1;
        break;
    case 3:
    case 4:
        GPhoneSrv_SetParam17(d->srv, 2);
        start = 1;
        break;
    case 5:
        if (GPhoneSrv_GetSignal(d->srv) != 3)
            FUN_0816828c(d);
        start = 1;
        break;
    }
    if (start && d->csim.busy == 0) {
        d->csim.busy = 1;
        FUN_081672e4(d->at, s_0835573c, 500, 500, 30000, AC75_ReadSim, d);
    }
}
