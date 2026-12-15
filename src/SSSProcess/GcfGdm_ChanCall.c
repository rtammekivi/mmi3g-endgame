/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

typedef int (*GdmCallFn)(struct GdmChan *c, void *arg);

int GcfGdm_GetCallFn(void *ctx, GdmCallFn *fn) __asm__("FUN_0804e1c0");

int GcfGdm_ChanCall(struct GdmChan *c, void *arg) __asm__("FUN_0804b7b0");

int GcfGdm_ChanCall(struct GdmChan *c, void *arg)
{
    int ret = 1;
    GdmCallFn fn = 0;

    if (c != 0) {
        GcfGdm_GetCallFn(c->ctx, &fn);
        ret = fn(c, arg);
    }
    return ret;
}
