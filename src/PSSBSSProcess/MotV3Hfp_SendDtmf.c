/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x97c];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void MotV3Hfp_SendDtmf(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f168");

void MotV3Hfp_SendDtmf(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
