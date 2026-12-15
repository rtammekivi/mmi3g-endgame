/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

typedef int (*GdmArgFn)(struct GdmChan *c, void *arg);

int GcfGdm_GetSendFn(void *ctx, GdmArgFn *fn) __asm__("FUN_0804e280");

int GcfGdm_ChanSend(struct GdmChan *c, void *arg) __asm__("FUN_0804bac8");

int GcfGdm_ChanSend(struct GdmChan *c, void *arg)
{
    int ret = 1;
    GdmArgFn fn = 0;

    if (c != 0) {
        GcfGdm_GetSendFn(c->ctx, &fn);
        ret = fn(c, arg);
    }
    return ret;
}
