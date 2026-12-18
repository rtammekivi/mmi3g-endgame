/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrc_CallOp16Ops {
    char pad0[16];
    int (*fn)(void *, int);
};

struct SAIPSrc_CallOp16Obj {
    void *obj;
    char pad4[8];
    struct SAIPSrc_CallOp16Ops *ops;
};

int FUN_0809e5e4();

int SAIPSrc_CallOp16(void *a, void *b, int c) __asm__("FUN_0809e8d8");

int SAIPSrc_CallOp16(void *a, void *b, int c)
{
    int r = 0;
    struct SAIPSrc_CallOp16Obj *h = 0;

    if (a == 0 || b == 0)
        r = 1;
    else {
        r = FUN_0809e5e4(a, b, &h);
        if (r == 0)
            r = h->ops->fn(h->obj, c);
    }
    return r;
}
