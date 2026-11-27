/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10 {
    char pad0[0x994];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void Hfp10_SendDtmf(struct Hfp10 *d, struct GPhoneReq *req) __asm__("FUN_08172254");

void Hfp10_SendDtmf(struct Hfp10 *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
