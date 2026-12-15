/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

typedef int (*GdmFn)(struct GdmChan *c);

int GcfGdm_GetTimerFn(void *ctx, GdmFn *fn) __asm__("FUN_0804e2e0");

int GcfGdm_ChanTimer(struct GdmChan *c) __asm__("FUN_0804ba84");

int GcfGdm_ChanTimer(struct GdmChan *c)
{
    int ret = 1;
    GdmFn fn = 0;

    if (c != 0) {
        GcfGdm_GetTimerFn(c->ctx, &fn);
        ret = fn(c);
    }
    return ret;
}
