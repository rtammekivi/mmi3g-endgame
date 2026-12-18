/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrc_CallOp8_2Ops {
    char pad0[8];
    int (*fn)(void *, int);
};

struct SAIPSrc_CallOp8_2Obj {
    void *obj;
    char pad4[8];
    struct SAIPSrc_CallOp8_2Ops *ops;
};

int FUN_0809eb2c();

int SAIPSrc_CallOp8_2(void *a, void *b, int c) __asm__("FUN_0809ed9c");

int SAIPSrc_CallOp8_2(void *a, void *b, int c)
{
    int r = 0;
    struct SAIPSrc_CallOp8_2Obj *h = 0;

    if (a == 0 || b == 0)
        r = 1;
    else {
        r = FUN_0809eb2c(a, b, &h);
        if (r == 0)
            r = h->ops->fn(h->obj, c);
    }
    return r;
}
