/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x1154];
    char ring[4];
};

void FUN_081a3788(void *r) __asm__("FUN_081a3788");

void AC75_Cancel(struct AC75 *d) __asm__("FUN_081683c4");

void AC75_Cancel(struct AC75 *d)
{
    FUN_081a3788(d->ring);
}
