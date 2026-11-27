/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a6d44(void *s, struct GPhoneReq *req) __asm__("FUN_081a6d44");

void SieHfp_SmsGetStorageProp(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189750");

void SieHfp_SmsGetStorageProp(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a6d44(d->sms, req);
}
