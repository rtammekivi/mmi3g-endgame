/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp_ev {
    int type;
    int f4;
    int f8;
    const void *data;
    int len;
};

struct smlp {
    char pad[84];
    char buf[0x152c - 84];
    int len;
    char pad1530[0x154c - 0x1530];
    char queue[4];
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int MsgQ_Put(void *q, const void *msg) __asm__("FUN_08159514");

int smlp_ReadCb(struct smlp_ev *ev, void *ctx) __asm__("FUN_080b2018");

int smlp_ReadCb(struct smlp_ev *ev, void *ctx)
{
    if (ev == 0 || ctx == 0)
        return 1;
    struct smlp *h = ctx;

    if (ev->type == 4) {
        char *d = (char *)h->len;

        if ((int)d > 0)
            d += (int)h;
        else
            d = (char *)h;

        StarRec_PAL_memcpy(((struct smlp *)d)->buf, ev->data, ev->len);
        { register int n __asm__ ("r2") = h->len + ev->len; h->len = n; }
    } else
        MsgQ_Put(((struct smlp *)ctx)->queue, ev);
    return 0;
}
