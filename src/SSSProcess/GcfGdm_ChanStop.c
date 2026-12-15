/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

int GcfGdm_Reset(void *ctx) __asm__("FUN_0804e850");

int GcfGdm_ChanStop(struct GdmChan *c) __asm__("FUN_0804b820");

int GcfGdm_ChanStop(struct GdmChan *c)
{
    if (c == 0)
        return 1;
    GcfGdm_Reset(c->ctx);
    return 0;
}
