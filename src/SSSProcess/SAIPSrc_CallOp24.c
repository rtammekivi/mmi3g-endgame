/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrc_CallOp24Ops {
    char pad0[24];
    int (*fn)(void *);
};

struct SAIPSrc_CallOp24Obj {
    void *obj;
    char pad4[8];
    struct SAIPSrc_CallOp24Ops *ops;
};

int FUN_0809e5e4();

int SAIPSrc_CallOp24(void *a, void *b) __asm__("FUN_0809e960");

int SAIPSrc_CallOp24(void *a, void *b)
{
    int r = 0;
    struct SAIPSrc_CallOp24Obj *h = 0;

    if (a == 0 || b == 0)
        r = 1;
    else {
        r = FUN_0809e5e4(a, b, &h);
        if (r == 0)
            r = h->ops->fn(h->obj);
    }
    return r;
}
