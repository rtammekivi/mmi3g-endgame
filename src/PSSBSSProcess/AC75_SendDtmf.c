/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x12f0];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void AC75_SendDtmf(struct AC75 *d, void *req) __asm__("FUN_0816996c");

void AC75_SendDtmf(struct AC75 *d, void *req)
{
    FUN_081a56c0(d->dtmf, req);
}
