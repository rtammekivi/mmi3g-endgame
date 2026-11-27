/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a7e08(void *s, struct GPhoneReq *req, int arg) __asm__("FUN_081a7e08");

void SieHfp_SmsPeek(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_081896a4");

void SieHfp_SmsPeek(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a7e08(d->sms, req, 0);
}
