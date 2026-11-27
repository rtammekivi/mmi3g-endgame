/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Iphone {
    char pad0[0x988];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void Iphone_SendDtmf(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819aab8");

void Iphone_SendDtmf(struct Iphone *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
