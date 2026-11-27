/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp {
    char pad0[0x88c];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void Hfp_SendDtmf(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_081704b4");

void Hfp_SendDtmf(struct Hfp *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
