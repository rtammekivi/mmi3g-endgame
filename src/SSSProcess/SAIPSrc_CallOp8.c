/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrc_CallOp8Ops {
    char pad0[8];
    int (*fn)(void *, int);
};

struct SAIPSrc_CallOp8Obj {
    void *obj;
    char pad4[8];
    struct SAIPSrc_CallOp8Ops *ops;
};

int FUN_0809e5e4();

int SAIPSrc_CallOp8(void *a, void *b, int c) __asm__("FUN_0809e850");

int SAIPSrc_CallOp8(void *a, void *b, int c)
{
    int r = 0;
    struct SAIPSrc_CallOp8Obj *h = 0;

    if (a == 0 || b == 0)
        r = 1;
    else {
        r = FUN_0809e5e4(a, b, &h);
        if (r == 0)
            r = h->ops->fn(h->obj, c);
    }
    return r;
}
