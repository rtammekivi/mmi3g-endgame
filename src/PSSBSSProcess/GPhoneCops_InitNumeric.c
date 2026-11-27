/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCops {
    char pad00[0x38];
    int numeric;
};

int GPhoneCops_Init(struct GPhoneCops *c, void *ctx, void *list, int delay, int timeout, int retry) __asm__("FUN_081a2b50");

int GPhoneCops_InitNumeric(struct GPhoneCops *c, void *ctx, void *list, int delay, int timeout, int retry) __asm__("FUN_081a2bbc");

int GPhoneCops_InitNumeric(struct GPhoneCops *c, void *ctx, void *list, int delay, int timeout, int retry)
{
    int ret = GPhoneCops_Init(c, ctx, list, delay, timeout, retry);

    if (ret == 0)
        c->numeric = 1;
    return ret;
}
