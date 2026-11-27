/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a7a18(void *s, struct GPhoneReq *req) __asm__("FUN_081a7a18");

void SieHfp_SmsSendStored(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_081896fc");

void SieHfp_SmsSendStored(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a7a18(d->sms, req);
}
