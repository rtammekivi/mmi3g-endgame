/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a83dc(void *s, struct GPhoneReq *req) __asm__("FUN_081a83dc");

void AC75_SmsDeleteIndex(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ad98");

void AC75_SmsDeleteIndex(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a83dc(d->sms, req);
}
