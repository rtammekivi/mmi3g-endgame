/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPSrc_CallOp24_2Ops {
    char pad0[24];
    int (*fn)(void *);
};

struct SAIPSrc_CallOp24_2Obj {
    void *obj;
    char pad4[8];
    struct SAIPSrc_CallOp24_2Ops *ops;
};

int FUN_0809eb2c();

int SAIPSrc_CallOp24_2(void *a, void *b) __asm__("FUN_0809ee64");

int SAIPSrc_CallOp24_2(void *a, void *b)
{
    int r = 0;
    struct SAIPSrc_CallOp24_2Obj *h = 0;

    if (a == 0 || b == 0)
        r = 1;
    else {
        r = FUN_0809eb2c(a, b, &h);
        if (r == 0)
            r = h->ops->fn(h->obj);
    }
    return r;
}
