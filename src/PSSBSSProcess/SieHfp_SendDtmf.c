/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9c4];
    char dtmf[4];
};

void FUN_081a56c0(void *t, struct GPhoneReq *req) __asm__("FUN_081a56c0");

void SieHfp_SendDtmf(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189344");

void SieHfp_SendDtmf(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
