/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    unsigned int flags;
    struct GPhoneSrv *srv;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");

void Mds_UrcColr(struct Mds *d, char **line, int *status) __asm__("FUN_0817b244");

void Mds_UrcColr(struct Mds *d, char **line, int *status)
{
    unsigned int n;
    unsigned int mode;
    unsigned int v;

    GPhoneParse_UInt(line, status, &n, ',');
    GPhoneParse_UInt(line, status, &mode, 0);
    if (mode > 1)
        *status = 2;
    if (*status == 1) {
        v = mode;
        GPhoneSrv_SendData(d->srv, 8, &v, 0);
    }
    d->flags &= ~4;
}
