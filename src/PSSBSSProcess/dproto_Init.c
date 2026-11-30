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
    char ctx[0x1690 - 40];
    int f1690;
    int (*cb1694)(void *);
    int f1698;
    int (*cb169c)(void *);
    int (*cb16a0)(void *, void *);
    int f16a4;
    int f16a8;
    int f16ac;
    int f16b0;
    int f16b4;
    char pad16b8[0x2068 - 0x16b8];
    int f2068[4];
};

int dproto_Init(struct dproto *h) __asm__("FUN_080ae4f8");

int dproto_Init(struct dproto *h)
{
    int i;

    if (!h)
        return 3;
    h->self = h;
    h->state = -1;
    h->f1690 = 0;
    h->f16b0 = 1;
    h->cb1694 = 0;
    h->f1698 = 0;
    h->cb169c = 0;
    h->cb16a0 = 0;
    h->f16a4 = 0;
    h->f16a8 = 0;
    h->f16ac = 0;
    h->f16b4 = 0;
    h->f8 = 0;
    h->f12 = 0;
    h->f20 = 0;
    h->f24 = 0;
    h->f28 = 0;
    h->f32 = 0;
    h->f36 = 0;
    for (i = 0; i < 4; i++)
        h->f2068[i] = 0;
    return 0;
}
