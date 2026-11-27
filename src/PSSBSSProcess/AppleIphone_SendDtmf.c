/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AppleIphone {
    char pad0[0xbc0];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void AppleIphone_SendDtmf(struct AppleIphone *d, struct GPhoneReq *req) __asm__("FUN_0819d304");

void AppleIphone_SendDtmf(struct AppleIphone *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
