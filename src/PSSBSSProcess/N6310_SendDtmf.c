/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x900];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void N6310_SendDtmf(struct N6310 *d, struct GPhoneReq *req) __asm__("FUN_08177448");

void N6310_SendDtmf(struct N6310 *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
