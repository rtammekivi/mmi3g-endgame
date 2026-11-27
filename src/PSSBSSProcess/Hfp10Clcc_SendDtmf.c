/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10Clcc {
    char pad0[0xbc4];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void Hfp10Clcc_SendDtmf(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_081979ec");

void Hfp10Clcc_SendDtmf(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
