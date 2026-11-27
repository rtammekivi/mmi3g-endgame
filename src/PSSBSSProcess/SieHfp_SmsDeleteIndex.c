/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a83dc(void *s, struct GPhoneReq *req) __asm__("FUN_081a83dc");

void SieHfp_SmsDeleteIndex(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_0818966c");

void SieHfp_SmsDeleteIndex(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a83dc(d->sms, req);
}
