/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    unsigned int flags;
    char pad4[0x18 - 4];
    struct GPhoneSrv *srv;
    char pad1c[0xebc - 0x1c];
    char colp[4];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void AC75_UrcCOLP(struct AC75 *d, char **line, int *status) __asm__("FUN_0816bfd0");

void AC75_UrcCOLP(struct AC75 *d, char **line, int *status)
{
    unsigned int n;
    unsigned int mode;
    unsigned int v;

    if (**line == '(') {
        *status = 2;
        return;
    }
    if (**line == '"') {
        FUN_081a240c(d->colp);
        return;
    }
    GPhoneParse_UInt(line, status, &n, ',');
    GPhoneParse_UInt(line, status, &mode, 0);
    if (mode > 2)
        *status = 2;
    if (*status == 1) {
        v = mode;
        GPhoneSrv_SendData(d->srv, 7, &v, 0);
    }
    d->flags &= ~4;
}
