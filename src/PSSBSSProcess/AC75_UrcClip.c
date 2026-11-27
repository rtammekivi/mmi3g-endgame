/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Clip {
    int f0;
    unsigned int validity;
};

struct AC75 {
    unsigned int f0 : 2;
    unsigned int urcPending : 1;
    unsigned int : 29;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0xebc - 0x1c];
    char slcc[0xf08 - 0xebc];
    char clip[4];
};

void FUN_081a2578(void *c, char **p, int *status, int a, int *busy, struct AC75Clip **clip, int b) __asm__("FUN_081a2578");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");

void AC75_UrcClip(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bde0");

void AC75_UrcClip(struct AC75 *d, char **p, int *status)
{
    int busy = 0;
    struct AC75Clip *clip = 0;
    unsigned int v;

    FUN_081a2578(d->clip, p, status, 0, &busy, &clip, 0);
    if (busy != 0) {
        FUN_081a240c(d->slcc);
    } else if (clip != 0) {
        if (clip->validity > 2) {
            *status = 2;
        } else {
            v = clip->validity;
            GPhoneSrv_SendData(d->srv, 4, &v, 0);
        }
        d->urcPending = 0;
    } else {
        *status = 2;
    }
}
