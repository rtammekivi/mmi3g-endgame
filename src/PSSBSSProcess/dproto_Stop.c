/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto {
    struct dproto *self;
    int state;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    char ctx[0x167c - 40];
    int f167c[5];
    int f1690;
    int (*cb1694)(void *);
    int f1698;
    int (*cb169c)(void *);
    int (*cb16a0)(void *, void *);
    char pad16a4[0x1690 + 0x24 - 0x16a4];
    int f16b0;
    int f16b4;
    char pad16b8[0x2068 - 0x16b8];
    int f2068[4];
};

int dproto_Stop(struct dproto *h) __asm__("FUN_080ae678");

int dproto_Stop(struct dproto *h)
{
    if (!h)
        return 3;
    if (h != h->self)
        return 2;
    if (h->cb169c && h->cb169c(h->ctx))
        return 2;
    if (h->cb1694 && h->cb1694(h->ctx))
        return 2;
    return 0;
}
