/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    unsigned int f0 : 2;
    unsigned int urcPending : 1;
    unsigned int : 29;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
};

struct AC75Clir {
    unsigned int status;
    unsigned int mode;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void AC75_UrcClir(struct AC75 *d, char **p, int *status) __asm__("FUN_0816be74");

void AC75_UrcClir(struct AC75 *d, char **p, int *status)
{
    unsigned int mode;
    unsigned int st;
    struct AC75Clir clir;
    void *ptr;

    if (**p == '(') {
        *status = 2;
        return;
    }
    GPhoneParse_UInt(p, status, &mode, ',');
    if (mode > 2)
        *status = 2;
    GPhoneParse_UInt(p, status, &st, 0);
    if (st > 4)
        *status = 2;
    if (*status == 1) {
        clir.mode = mode;
        clir.status = st;
        ptr = &clir;
        GPhoneSrv_SendData(d->srv, 5, &ptr, sizeof clir);
    }
    d->urcPending = 0;
}
