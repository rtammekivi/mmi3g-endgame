/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

int FUN_081a8720(void *s, struct GPhoneReq *req, void *cb, void *arg) __asm__("FUN_081a8720");

void SieHfp_SmsSend(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_081896dc");

void SieHfp_SmsSend(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a8720(d->sms, req, 0, 0);
}
