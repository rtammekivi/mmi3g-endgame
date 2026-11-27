/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    unsigned int flags;
    struct GPhoneSrv *srv;
    char pad8[0x77c - 0x8];
    char colp[4];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void Mds_UrcColp(struct Mds *d, char **line, int *status) __asm__("FUN_0817b114");

void Mds_UrcColp(struct Mds *d, char **line, int *status)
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
