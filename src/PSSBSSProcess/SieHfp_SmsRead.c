/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a7f6c(void *s, struct GPhoneReq *req) __asm__("FUN_081a7f6c");

void SieHfp_SmsRead(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189688");

void SieHfp_SmsRead(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a7f6c(d->sms, req);
}
