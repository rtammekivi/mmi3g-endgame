/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp15 {
    char pad0[0xa34];
    char dtmf[4];
};

void FUN_081a56c0(void *t, struct GPhoneReq *req) __asm__("FUN_081a56c0");

void Hfp15_SendDtmf(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818c3f0");

void Hfp15_SendDtmf(struct Hfp15 *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
