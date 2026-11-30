/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto {
    struct dproto *self;
};

int dproto_Close(struct dproto *h) __asm__("FUN_080ae552");

int dproto_Close(struct dproto *h)
{
    if (!h)
        return 3;
    if (h != h->self)
        return 2;
    h->self = 0;
    return 0;
}
